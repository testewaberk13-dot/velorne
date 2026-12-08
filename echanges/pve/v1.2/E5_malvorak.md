# 006 — MALVORAK

**Base :** fiche v0.2 (14 patterns, quatre mouvements, système « Lecture du souverain ») et addendum v0.3 (directeur tactique, sélection bornée, garde-fous). C'est la fiche la plus approfondie du dossier. La v1.2 la **complète** sans la réécrire.

**Phrase conservée, exactement :** « Je n'étais… que le premier… à dire oui… ». La v1.2 **ne décide pas** :
- qui lui a proposé ce choix ;
- ce qu'il a accepté.

Le nom du pattern MAL-14 « Le Premier Oui » reste une désignation PvE, sans révélation (v0.2).

**Exclusivité confirmée :** la **mémoire longue d'habitudes** (distance dominante, côté d'esquive, réponse défensive, rythme d'engagement) n'appartient qu'à Malvorak. Les boss régionaux et centraux qui frôlaient cette idée ont été limités ou recentrés : Hrafn au lot C, Kragh au lot A, Oracle ORA-11 au lot E.

## E5.1 Module `LectureSouverain` (traduction UE5 de la section 4 v0.2 et de l'addendum v0.3)

- **Observations :** uniquement des données observables, sur une fenêtre glissante. Les paramètres v0.2 sont repris tels quels : `observation_window`, `minimum_observations`, `dominant_behavior_ratio`, `adaptation_cooldown`, `memory_decay`, `max_adaptations_per_phase`.
- **Sortie :** une habitude dominante au plus à la fois, transmise au directeur. Le directeur choisit une contre-mesure dans une **liste bornée** (addendum v0.3, B.2).
- **Retour au joueur (v0.2, 4.5) :** avant chaque contre-mesure, un geste de lecture visible. Il regarde le côté d'esquive habituel du joueur, ou désigne la distance. Le joueur sait qu'il a été lu, et sur quoi.
- **Tests du noyau :**
  - aucune adaptation sans le minimum d'observations ;
  - au plus le maximum d'adaptations par phase ;
  - pas deux patterns adaptatifs à la suite (v0.2, 7.1) ;
  - la mémoire décroît ;
  - **déterminisme :** les mêmes observations donnent la même contre-mesure avec la même graine.

## E5.2 Complément des rubriques pour les 14 patterns

La v0.2 décrit déjà, pour chaque pattern : fonction, télégraphe, exécution, zone, réponses, récupération et garde-fous. La v1.2 ajoute ce qui manquait : **déclenchement observable**, **variante** et **implémentation UE5**.

| Pattern | Déclenchement observable | Variante (PROPOSITION v1.2) | Implémentation UE5 |
|---|---|---|---|
| MAL-01 Pas du Régent | Joueur à la limite de sa portée | Mouvement III : il suit un pas de plus | `arc` + `avance` bornée |
| MAL-02 Ligne de Sentence | Joueur dans un couloir depuis un moment | Couloir choisi selon la distance dominante | `ligne` au sol, figée |
| MAL-03 Verdict Croisé | Joueur qui esquive tôt | Intervalle entre les frappes lisible, jamais aléatoire | Deux sous-temps actifs |
| MAL-04 Décret de Repli | Joueur collé longtemps | Il précède MAL-10 si le joueur fuit loin | `cercle` court + poussée |
| MAL-05 Prise de Flanc | Joueur qui tourne autour de lui | Côté choisi selon l'esquive dominante (adaptatif) | Pivot borné + `arc` |
| MAL-06 Rupture de Cadence | Joueur qui attaque toujours au même temps | Arrêt très visible (v0.2), une fois par mouvement | Sous-temps `arret` |
| MAL-07 Point de Ralliement | Milieu de cycle | Zone placée hors de la position favorite du joueur | `cercle` différé |
| MAL-08 Contre-Ordre | Garde frontale répétée | Haut annoncé, puis bas : le contraire de Hrafn P04, où le haut est toujours faux | Deux sous-temps |
| MAL-09 Lecture de l'Esquive | Esquive dominante détectée | **Signature :** le geste de lecture précède toujours | Branche sur la sortie de `LectureSouverain` |
| MAL-10 Fermeture des Distances | Distance dominante « loin » | Trajectoire droite au sol (v0.2), figée | Charge figée |
| MAL-11 Ordre de Dispersion | Groupe empilé (si multijoueur) | Inactif en solo | Deux zones séparées |
| MAL-12 Marche des Trois Axes | Mouvement II et après | Un seul axe actif à la fois (v0.2) | Trois axes en données |
| MAL-13 Plan de Bataille | Mouvement III | Ligne et point affichés ensemble (v0.2) | Séquence composée |
| MAL-14 Le Premier Oui | Mouvement IV, une fois | Aucune : trois temps fixes (v0.2) | Séquence de trois volumes fixes |

**Note anti-doublon :** MAL-08 (haut, puis bas) et la Feinte du roi de Hrafn (haut faux, bas vrai) se ressemblent. La différence proposée : chez Malvorak, MAL-08 n'apparaît **qu'en réponse à une garde frontale répétée** (déclenchement adaptatif). Chez Hrafn, c'est une feinte fixe, apprise une fois. **À ARBITRER.**

## E5.3 Structure (v0.2 conservée)

Quatre mouvements :
1. **Le Souverain mesure son adversaire.**
2. **La Stratégie se referme.**
3. **L'Ordre se fracture.**
4. **Le Premier Oui.**

**Proposition v1.2 pour la respiration :** Malvorak se repositionne au centre de la Chambre du pouvoir central et **observe** visiblement : la tête suit le joueur, aucune attaque. Ce temps d'observation est aussi celui où `LectureSouverain` met à jour son analyse. La respiration montre donc la mécanique.

**Fin :** sa phrase exacte, et rien de plus.
