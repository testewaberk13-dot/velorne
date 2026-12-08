# PARTIE IV — CONCEPTION APPROFONDIE DES PATTERNS (v1.2)

**Version :** 1.2, 8 décembre 2026.

**Statut :** conception sur papier. Rien n'est implémenté ni testé dans Unreal Engine 5. Les fiches v0.x des parties I à III sont conservées sans modification. Cette partie les complète.

**Moteur :** Unreal Engine 5, par directive permanente du créateur (3 décembre 2026). Les mentions de Godot 4 dans les parties I à III sont des références obsolètes. La conception reste la même, seule la technique passe à UE5.

## IV.0 Règles de cette partie

- **Ne rien remplacer.** Chaque pattern existant garde son code, son nom, son rôle et son télégraphe. La v1.2 ajoute les rubriques qui manquaient : déclenchement, variantes, enchaînements, implémentation.
- **Grakhul :** la sélection des neuf patterns a été validée par le créateur le 2 décembre 2026 (« Pour l'instant ces patterns sont bons »). Elle est conservée telle quelle et seulement approfondie.
- **Nouveautés :** tout ajout est marqué **PROPOSITION v1.2**. Les propositions qui touchent au canon, à une mécanique validée ou à l'équilibrage global sont marquées **À ARBITRER**.
- **Chiffres :** aucune valeur définitive. Les fourchettes des fiches d'origine restent des cibles de prototype. La v1.2 parle en durées relatives (court, moyen, long) et en paramètres nommés, à régler en jeu.
- **Mystères :** aucune réponse n'est donnée aux questions laissées ouvertes : donneur des sceaux, homme sans visage, cercle brisé, contenu des fioles et des remèdes.

### Les dix rubriques d'un pattern

| N° | Rubrique | Ce qu'elle fixe |
|---|---|---|
| 1 | Identité | Ce qui rend l'attaque reconnaissable, en une image. |
| 2 | Déclenchement | Les conditions observables (distance, angle, phase, mémoire) qui font choisir ce pattern. |
| 3 | Comportement | Le déroulé temps par temps. |
| 4 | Télégraphie | Animation d'abord, son ensuite, effet visuel en renfort. Ce dernier n'est jamais seul. |
| 5 | Zone de danger | Forme, portée relative, trajectoire, suivi autorisé. |
| 6 | Conséquences | Effet sur le joueur et sur l'arène, sans chiffre définitif. |
| 7 | Contre-jeu | Esquive, parade, garde, saut, placement, interruption, couvert. |
| 8 | Variantes | Selon la phase ou la réaction du joueur. |
| 9 | Enchaînements | Ce qui peut suivre ou précéder, et ce qui est interdit. |
| 10 | Implémentation UE5 | États, événements, détection, animation, fin. |

### Outils du joueur pris en compte

Le contre-jeu n'utilise que les outils qui existent déjà dans le noyau de combat porté (`VelorneCombat`, `VelorneWeapons`, `VelorneSkills`) :

- déplacement ;
- course ;
- saut ;
- esquive avec élan ;
- garde et parade (bouclier et armes compatibles) ;
- coup léger et coup lourd des sept styles d'armes ;
- ruée du katana ;
- sorts des familles, avec leurs statuts ;
- Magic Spin.

Aucun pattern n'exige un outil qui n'existe pas. Si un contre-jeu dépend d'une règle encore à définir, par exemple la parade d'un projectile, il est marqué *si le système le permet*.

## IV.1 Cadre d'implémentation UE5 commun

Ce cadre est partagé par tous les boss. Il suit l'architecture déjà adoptée pour la migration : les règles sont écrites en C++ indépendant d'Unreal (`Source/Velorne/Core`) et testables hors moteur. Le module Unreal ne fait que les relier à l'image, au son et à l'animation. Les données sont en JSON, sans `.uasset` dans git.

### IV.1.1 Données d'un pattern (`Content/Data/boss/<id_boss>.json`)

| Champ | Rôle |
|---|---|
| `id`, `nom` | Code du pattern (ex. `GRK-04`) et nom affiché en debug. |
| `phases` | Phases où il est autorisé. |
| `poids`, `cooldown` | Probabilité relative et temps minimal avant réutilisation. |
| `conditions` | Distance min/max, angle relatif, position du joueur (devant, flanc, dos), état du joueur (au sol, en l'air, en récupération), mémoire (ex. « a frappé la garde N fois »). |
| `temps` | `anticipation`, `actif`, `recuperation`, éventuellement découpés en sous-temps pour les séquences. |
| `suivi` | Rotation maximale par seconde pendant l'anticipation. La valeur est forcée à 0 pendant l'actif, sauf `suivi_actif_declare` (voir IV.1.4). |
| `volumes` | Liste de formes : `arc`, `cone`, `ligne`, `capsule`, `cercle`, `anneau`, `point_differe`. Avec os d'attache ou position monde, dimensions et temps d'activation. |
| `reponses` | Étiquettes : `esquive`, `parade`, `garde`, `saut`, `interruption`, `couvert`, `distance`. Elles servent aux tests et à l'aide à la lecture. |
| `interruption` | Seuil d'interruption (dégâts reçus pendant une fenêtre donnée) et état d'arrivée (`chancelle`, `abandon`). |
| `suites` | Enchaînements possibles, avec condition et délai minimal. |
| `danger_zone` | Coût dans le plafond de dangers simultanés : zones, invocations, projectiles persistants. |
| `pression` | Coût dans le budget de pression (IV.1.3). |

### IV.1.2 Machine d'états d'un pattern

`Choix → Anticipation → Engagement → Actif → Récupération → Retour`, avec trois états transverses : `Interrompu`, `Chancelle` et `Transition de phase`.

- **Anticipation :** le télégraphe est joué. Le boss peut encore s'orienter, dans la limite de `suivi`. C'est le seul moment où il « vise ».
- **Engagement :** trajectoire et zone sont figées. Pour une charge ou un bond, la destination est fixée ici.
- **Actif :** les volumes de dégâts sont ouverts. Chaque cible n'est touchée qu'une fois par volume et par activation.
- **Récupération :** la fenêtre de punition. Le boss ne peut pas lancer un autre pattern avant `recuperation_min`. Seule une suite déclarée peut raccourcir ce délai, et jamais en dessous du minimum de lecture.
- **Interrompu / Chancelle :** fin propre de l'attaque. Les volumes ferment immédiatement, les zones déjà posées suivent leur propre durée.

Chaque transition émet un événement nommé (`Telegraph_Start`, `Commit`, `Hit_Open`, `Hit_Close`, `Recovery_Start`, `Pattern_End`). L'animation, le son, les effets visuels et le debug s'y abonnent.

### IV.1.3 Directeur de combat (sélection des patterns)

Les patterns ne sont pas tirés au hasard. Le directeur donne un score à chaque pattern disponible, d'après ses conditions, puis applique cinq garde-fous :

1. **Anti-répétition :** jamais deux fois de suite le même pattern. Une mémoire des trois derniers patterns réduit leur poids.
2. **Budget de pression :** chaque pattern consomme de la pression. Quand le budget est vide, le boss joue un **temps de respiration** : repositionnement, observation, provocation sans attaque. C'est ce qui garantit les moments de répit.
3. **Plafond de dangers simultanés :** zones, invocations et projectiles persistants ont un plafond par phase, inscrit dans chaque fiche.
4. **Délais de grâce :** aucune attaque à impact immédiat après une cinématique, une transition, ou un joueur qui se relève. Le délai est un paramètre global.
5. **Introduction progressive :** une feinte ou une variante avancée ne sort pas avant que sa version simple ait été vue au moins une fois dans la tentative. Ce compteur est remis à zéro à chaque nouvel essai.

### IV.1.4 Équité inscrite dans le code

Ces règles sont des vérifications automatiques. En développement, une erreur est levée quand l'une d'elles est enfreinte :

- anticipation toujours supérieure ou égale au minimum global de lecture ;
- suivi forcé à 0 pendant l'actif, sauf `suivi_actif_declare` avec un plafond de rotation (pour un pattern qui l'annonce, par exemple un balayage qui poursuit visiblement) ;
- **route de sortie :** avant de poser des zones, le directeur vérifie qu'il reste au moins un couloir praticable de la largeur réglée entre le joueur et une zone sûre ; sinon, la zone suivante est décalée ou annulée ;
- la même attaque donne les mêmes dégâts et les mêmes fenêtres à 30, 60 et 120 images par seconde : le noyau avance par pas fixes ;
- pour lire le joueur, le boss n'utilise que des données observables (position, vitesse, orientation, état d'animation, historique de ces données), jamais les touches pressées.

### IV.1.5 Détection

Les formes (arc, cône, ligne, capsule, cercle, anneau) sont testées par le noyau C++. Un même code sert à la détection, aux tests automatiques et au dessin de debug. Dans Unreal, les volumes suivent les os du squelette pendant l'actif, et le noyau garantit qu'ils ne changent ni de forme ni de direction une fois ouverts.

### IV.1.6 Animation

Tant que les animations définitives n'existent pas, un pattern se joue **au temps** : les durées du JSON pilotent les événements. Une fois les montages créés, des notifies d'animation (`VelorneTelegraph`, `VelorneHitWindow`, `VelorneTrackingLock`, `VelorneRecovery`) émettent les mêmes événements. Le noyau vérifie que les durées réelles respectent les minimums de lecture. Le passage d'un mode à l'autre ne change rien au reste du code.

### IV.1.7 Perception : deux mémoires distinctes, deux boss distincts

Pour éviter que deux boss aient la même mécanique sous deux noms :

- **mémoire courte de trajectoire :** dernière seconde de vitesse du joueur, pour anticiper une interception comme un prédateur. Elle est **réservée à Kragh**. Chez les autres boss, on se limite à la position au moment de l'engagement ;
- **mémoire longue d'habitudes :** statistiques sur toute la rencontre (côté d'esquive favori, distance préférée, répétition d'une même arme). Elle est **réservée à Malvorak**, dont c'est l'identité exclusive, avec les garde-fous de sa fiche ;
- les autres boss n'utilisent que des déclencheurs immédiats : distance, angle, état, et compteurs simples comme « coups dans la garde ».

### IV.1.8 Debug et tests

- une ligne d'interface en debug affiche l'état, le pattern, la raison du choix, le budget de pression, les dangers actifs et les cooldowns ;
- les volumes actifs sont dessinés ;
- **tests du noyau, hors Unreal :** respect des minimums de lecture, absence de suivi pendant l'actif, route de sortie, plafonds, déterminisme avec la même graine ;
- **tests d'automatisation Unreal :** chargement des JSON de boss et cohérence des suites (aucune suite vers un pattern absent de la phase).

**État :** cadre écrit sur papier. Le code n'est pas encore écrit. Il fera partie de la migration UE5, avec le même système de tests de référence que le reste du noyau.
