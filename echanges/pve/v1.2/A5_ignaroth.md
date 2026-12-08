# LOT A — BOSS 005 : IGNAROTH, GARDIEN DE BRAISE — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.1. Les neuf patterns IGN-01 à IGN-09 et le système « matière en trois états » sont conservés.

**Langage de combat :** la forge, la chaleur et la pression thermique. Ignaroth est un **artisan** : il travaille une matière **extérieure à lui**, sur un atelier. Le joueur le lit à l'**outil** qu'il tient (marteau, pinces, lame) et à l'**état** des pièces (brute, chauffée, trempée).

**Frontière avec Gorvak (012) :** la fiche v0.2 de Gorvak contient trois mécaniques très proches de celles d'Ignaroth :
- une presse sur rail (IGN-05) ;
- un moule qui produit un ouvrier (IGN-07) ;
- trois pulsations du cœur (IGN-09).

Ignaroth, plus ancien et plus détaillé, garde ces mécaniques. La refonte de Gorvak est proposée au lot C, avec une règle simple : Ignaroth forge **des objets dans l'atelier**, Gorvak **est** la forge. Il se construit lui-même, et c'est sa propre surchauffe qui le trahit. **À ARBITRER.**

## A5.1 Introduction et mise en scène (PROPOSITION v1.2)

L'Atelier du Cratère résonne de coups de marteau réguliers. Ignaroth travaille une lame sur l'enclume, de dos, et ne s'arrête pas quand le joueur entre. Il finit son geste, plonge la pièce dans le bassin de trempe (vapeur) et la pose sur une table. Puis il se retourne avec le marteau. Le joueur a vu en silence les trois états de la matière et les trois postes de l'atelier : enclume, bassin, tables. Le sceau fondu dans la lave autour du cœur n'est pas visible avant la phase 2.

## A5.2 Mécanique transverse : la pression de l'atelier (PROPOSITION v1.2, À ARBITRER)

La « pression thermique » devient une **ressource lisible de l'arène**, que le joueur peut manipuler.

- **Jauge diégétique :** la couleur des trois évents et le grondement de la forge. Il n'y a pas de barre à l'écran ; une option d'accessibilité ajoute un indicateur discret.
- **Ce qui fait monter la pression :** chaque pièce **chauffée** présente dans l'arène, et chaque pattern de chaleur d'Ignaroth.
- **Ce qui la fait baisser :** chaque pièce **trempée**, par IGN-04 ou parce que le joueur a poussé une pièce chauffée dans un évent ou dans le bassin.
- **Pression haute :** ses patterns gagnent leur variante chaude (zones de chaleur un peu plus longues). Les évents passent au rouge. En phase 2, une pression au maximum déclenche IGN-09.
- **Pression basse :** il doit **réchauffer** sa forge au soufflet. C'est une longue animation sans attaque, la plus grande fenêtre de punition volontaire.

Le joueur qui refroidit l'atelier fabrique donc ses propres ouvertures. Le joueur qui l'ignore subit une pression croissante. Aucune obligation : les évents et la trempe donnent un avantage, jamais une condition pour infliger des dégâts (v0.1, règles d'équité).

Implémentation : une variable d'arène `pression` bornée, avec une montée et une descente déclarées par pattern et par pièce. Des seuils `chaud` et `max`. Un pattern de réchauffe `IGN-R` (ajout v1.2, sans attaque) est déclenché quand la pression est sous le seuil bas.

## A5.3 Patterns approfondis

### IGN-01 — Le Coup d'essai

1. **Identité :** le forgeron qui teste son métal. Le marteau posé sur la pièce, puis un seul coup.
2. **Déclenchement :** début de combat, puis joueur à portée moyenne devant une pièce brute ou chauffée.
3. **Comportement :** le marteau effleure la pièce, puis un impact unique. Une onde courte part en ligne droite (v0.1).
4. **Télégraphie :** le marteau posé, qui « mesure ». Un tintement clair, puis un coup grave.
5. **Zone :** ligne droite courte au sol depuis la pièce. Pas de cercle.
6. **Conséquences :** dégâts moyens. Une pièce chauffée frappée projette des étincelles le long de la ligne (variante chaude).
7. **Contre-jeu :** esquive latérale, ou saut si le relief le permet. La longue récupération est la première fenêtre de punition (v0.1).
8. **Variantes :** à pression haute, la ligne laisse une traînée de chaleur brève.
9. **Enchaînements :** peut précéder IGN-02 (il reprend la pièce aux pinces).
10. **Implémentation UE5 :** volume `ligne` au sol depuis l'acteur `Piece` ciblé. Variante liée à l'état de la pièce. Récupération longue.

### IGN-02 — La Prise aux pinces

1. **Identité :** les pinces qui saisissent une pièce chauffée et la font rouler sur l'atelier.
2. **Déclenchement :** une pièce chauffée existe, et le joueur est dans l'alignement possible d'une table.
3. **Comportement :** saisie, levée, dépôt sur l'une des deux tables. La pièce roule sur une trajectoire annoncée par l'orientation des pinces, puis s'arrête avant de traverser toute l'arène (v0.1).
4. **Télégraphie :** l'orientation des pinces donne la direction. Un sillon de suie se dessine sur la table et le sol.
5. **Zone :** capsule roulante sur une ligne de longueur bornée.
6. **Conséquences :** brûlure de contact. La pièce reste chauffée là où elle s'arrête, et la pression monte.
7. **Contre-jeu :** sortir de la trajectoire. Ensuite, pousser la pièce arrêtée vers un évent ou le bassin pour la tremper (pression qui baisse, obstacle créé).
8. **Variantes :** en phase 2, la pièce peut rebondir **une fois** sur le bord d'une table, et l'angle de rebond est dessiné par le sillon.
9. **Enchaînements :** peut suivre IGN-01, ou précéder IGN-04 (il récupère la pièce pour la tremper).
10. **Implémentation UE5 :** acteur `Piece` (états `brute`, `chauffee`, `trempee`) avec une trajectoire calculée au `Commit`. Rebond prédéfini par la géométrie de la table. Une pièce peut être poussée par l'attaque lourde du joueur.

### IGN-03 — Le Fil de braise

1. **Identité :** la barre incandescente étirée et balayée horizontalement, comme on coupe un lingot.
2. **Déclenchement :** joueur à portée moyenne, sur le côté de la dalle centrale.
3. **Comportement :** la barre est étirée entre la lame et les pinces, puis balayée à hauteur de taille (v0.1).
4. **Télégraphie :** la barre s'allonge et rougit. Elle est tirée en arrière avant le balayage, avec un chuintement continu.
5. **Zone :** arc long à hauteur de taille.
6. **Conséquences :** dégâts moyens et brûlure brève.
7. **Contre-jeu :** sauter ou passer dessous selon l'arme (v0.1), sortir de l'arc, ou bloquer avec une garde adaptée.
8. **Variantes :** à pression haute, la barre est plus longue, mais l'arc garde son angle.
9. **Enchaînements :** peut suivre IGN-06 si le joueur a respecté la garde. Jamais suivi de IGN-08.
10. **Implémentation UE5 :** volume `arc` sur une capsule étirée entre `Tool_L` et `Tool_R`. Longueur liée au seuil de pression.

### IGN-04 — La Trempe brutale

1. **Identité :** la pièce plongée dans le bassin de trempe et la gerbe de vapeur.
2. **Déclenchement :** une pièce chauffée est près du bassin, ou bien la pression est haute (il refroidit lui-même).
3. **Comportement :** il plonge la pièce. La vapeur jaillit en cône, puis la pièce devient un obstacle trempé (v0.1).
4. **Télégraphie :** pinces soulevées, sifflement du bassin qui monte.
5. **Zone :** cône de vapeur depuis le bassin.
6. **Conséquences :** dégâts moyens de vapeur et voile blanc bref autour du joueur (visuel seulement). La pression baisse.
7. **Contre-jeu :** sortir du cône, puis utiliser l'obstacle trempé comme couvert contre IGN-08.
8. **Variantes :** si le joueur pousse lui-même une pièce dans le bassin, il déclenche la vapeur **sans** Ignaroth. Elle touche aussi le boss s'il est dans le cône.
9. **Enchaînements :** peut précéder IGN-08 (le couvert devient utile).
10. **Implémentation UE5 :** volume `cone` depuis le bassin. Changement d'état de la pièce. Événement de baisse de pression. Déclenchement possible par le joueur (événement `piece_dans_bassin`).

### IGN-05 — Le Rail de forge

1. **Identité :** le rail qui transporte une pièce lourde d'une table à l'autre.
2. **Déclenchement :** joueur entre les deux tables, ou qui reste longtemps sur un côté.
3. **Comportement :** il actionne un levier. Le rail s'allume sur toute sa longueur, puis la pièce passe (v0.1).
4. **Télégraphie :** levier abaissé, rail qui s'allume de bout en bout, cliquetis de chaîne.
5. **Zone :** ligne du rail pendant le passage.
6. **Conséquences :** impact lourd et projection.
7. **Contre-jeu :** quitter la ligne. Après le passage, le rail sert d'écran. Jamais piégé entre deux rails actifs (v0.1).
8. **Variantes :** en phase 2, la pièce transportée est chauffée et laisse une traînée brève, mais un seul rail est actif à la fois.
9. **Enchaînements :** peut précéder IGN-03 du côté libre. Jamais en même temps qu'une Ébauche sur le rail.
10. **Implémentation UE5 :** rail décrit par une spline de l'arène. Volume `capsule` qui se déplace sur la spline. Plafond d'un rail actif.

### IGN-06 — La Parade de l'artisan

1. **Identité :** l'artisan qui attend en garde et dévie le coup maladroit.
2. **Déclenchement :** joueur qui attaque de face en mêlée de façon répétée.
3. **Comportement :** garde marteau ou lame, attente courte. Un coup frontal pendant la garde est dévié, puis il répond par une frappe unique (v0.1).
4. **Télégraphie :** la posture de garde est figée et très lisible. Le métal de l'outil tinte quand il se met en garde.
5. **Zone :** frappe unique de réponse : arc court frontal.
6. **Conséquences :** dégâts moyens si le joueur tombe dans la garde.
7. **Contre-jeu :** attendre la fin de la garde (courte), attaquer de flanc ou de dos, attaquer à distance (v0.1). Feinter : une attaque légère attire la réponse, puis on esquive et on punit.
8. **Variantes :** en phase 2, la garde est plus rare (il délaisse ses outils, v0.1).
9. **Enchaînements :** après une garde « vide » (personne n'a frappé), il enchaîne IGN-03. Après une déviation, il revient en garde normale.
10. **Implémentation UE5 :** état de garde avec un arc de déviation frontal. Événement `coup_devie` vers une branche de réponse. Durée courte dans le JSON. Les projectiles ne sont pas déviés, sauf de face et si le système le permet.

**Note anti-doublon :** Grakhul a une **garde persistante** avec un compteur. Ignaroth a une **parade ponctuelle** de courte durée. Les deux ne se lisent pas de la même façon.

### IGN-07 — Les Ébauches animées

1. **Identité :** deux pièces inachevées, lourdes et maladroites, qui avancent vers le joueur.
2. **Déclenchement :** pression moyenne ou haute, aucune Ébauche active, joueur loin.
3. **Comportement :** il termine deux ébauches sur l'enclume, qui avancent lentement. Une seule attaque chacune. Elles se détruisent en un coup ciblé, ou disparaissent après un délai. Deux au maximum (v0.1).
4. **Télégraphie :** finition sur l'enclume, deux coups rapides. Les Ébauches sont rouges (chauffées) au départ.
5. **Zone :** chaque Ébauche fait un coup lourd frontal court, très télégraphié.
6. **Conséquences :** elles comptent comme deux pièces chauffées pour la pression.
7. **Contre-jeu :** les détruire (un coup), ou les attirer dans le bassin et les évents pour les tremper (pression qui baisse).
8. **Variantes :** une Ébauche trempée devient un obstacle cassable, comme une pièce.
9. **Enchaînements :** pas en même temps qu'IGN-05 et IGN-09.
10. **Implémentation UE5 :** acteur `Ebauche` avec une IA très simple (avance, puis frappe si à portée), des points de vie minimes, une durée de vie et une contribution à la pression. Plafond de deux.

### IGN-08 — La Pression du soufflet

1. **Identité :** le grand soufflet de forge qui pousse le joueur vers le marteau qui l'attend.
2. **Déclenchement :** joueur à portée moyenne, avec un mur ou un bord derrière lui dans l'axe du soufflet.
3. **Comportement :** ouverture du soufflet. L'air chaud pousse dans une direction annoncée, puis le marteau tombe sur la zone où le joueur risque d'être repoussé (v0.1).
4. **Télégraphie :** rubans de cendre et étincelles dans le sens du souffle, puis le marteau levé sur la zone d'arrivée.
5. **Zone :**
   - souffle : couloir large, poussée seulement ;
   - marteau : cercle à la zone d'arrivée.
6. **Conséquences :** la poussée ne bloque pas les commandes (v0.1). Le marteau fait des dégâts élevés.
7. **Contre-jeu :** se mettre à couvert derrière une pièce trempée, se déplacer en diagonale contre le souffle, sortir de la zone du marteau.
8. **Variantes :** à pression basse, le soufflet sert à **réchauffer** : c'est le pattern `IGN-R`, sans attaque, longue fenêtre (A5.2).
9. **Enchaînements :** peut suivre IGN-04, dont l'obstacle sert de couvert.
10. **Implémentation UE5 :** volume de force `couloir`, qui ajoute une poussée au déplacement sans prendre les commandes. Volume `cercle` posé à la zone d'arrivée calculée au `Commit`. Les acteurs `Piece` trempés bloquent la poussée.

### IGN-09 — Le Cœur en fusion

1. **Identité :** le noyau exposé de la forge et trois points de pression qui s'allument l'un après l'autre.
2. **Déclenchement :** phase 2 uniquement, quand la pression atteint son maximum (A5.2), ou en signature au plus une fois par cycle.
3. **Comportement :** il expose le noyau. Trois points de l'arène s'allument et pulsent l'un après l'autre. Un évent peut servir à **dévier une pulsation** et créer une ouverture (v0.1).
4. **Télégraphie :**
   - ordre des points annoncé par leur allumage successif ;
   - battement sourd en rythme ;
   - sceau noir visible dans la lave autour du cœur, comme détail narratif seulement.
5. **Zone :** trois cercles de pression successifs, et la zone finale. Une route de sortie est toujours vérifiée.
6. **Conséquences :** dégâts élevés par pulsation. Après IGN-09, la pression retombe au plus bas.
7. **Contre-jeu :**
   - sortir des points dans l'ordre ;
   - ou pousser une pièce dans l'évent adjacent au point actif : la pulsation est déviée, Ignaroth recule, exposé ;
   - pas d'inversion de commandes (v0.1).
8. **Variantes :** si le joueur a gardé la pression basse pendant toute la phase, IGN-09 ne sort qu'en signature, moins souvent. C'est la récompense de la gestion de l'atelier.
9. **Enchaînements :** suivi obligatoirement de la réchauffe `IGN-R`, car la pression est vide. C'est la plus longue fenêtre de punition du combat.
10. **Implémentation UE5 :**
    - séquence de trois volumes `point_differe` ;
    - un événement `deviation` déclenché par une pièce poussée dans l'évent du point actif ;
    - remise à zéro de la pression ;
    - test du noyau : un délai minimal entre les pulsations, et la route de sortie vérifiée.

## A5.4 Structure du combat

### Phase 1 — Le Maître de l'atelier (environ 100 à 65 %)

- **Pool :** IGN-01 à IGN-08 (v0.1), et la réchauffe `IGN-R`.
- **Rythme :** deux actions au maximum avant une récupération (v0.1).
- **Pression :** elle monte doucement. La première réchauffe arrive naturellement si le joueur trempe une ou deux pièces.
- **Leçon :** l'outil tenu annonce l'attaque, l'état de la pièce annonce le danger, et la pression s'apprend en la voyant.

### Transition — La forge déborde (v0.1 conservée)

Il se tourne vers son cœur. Le son de l'atelier s'arrête, puis reprend en battement sourd. **PROPOSITION v1.2 :** la pression est remise au niveau moyen à la transition, pour que la phase 2 ne commence ni gratuite ni écrasante.

### Phase 2 — Le Cœur de braise (environ 65 à 0 %)

- **Outils :** il délaisse progressivement ses outils (v0.1).
- **IGN-09 :** devient la signature, déclenchée par la pression maximale.
- **Ébauches :** limitées (v0.1).
- **Rythme :** plus irrégulier, mais les télégraphes restent stables (v0.1).

### Combinaisons proposées

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| L'essai | IGN-01 → IGN-02 | Lire le marteau, puis les pinces | Après le coup d'essai |
| La trempe | IGN-02 → IGN-04 → IGN-08 | Utiliser la pièce trempée comme couvert | Après le marteau |
| La garde | IGN-06 → IGN-03 | Ne pas frapper la garde | Après le balayage |
| L'atelier | IGN-07 + gestion | Tremper au lieu de seulement détruire | Réchauffe |
| Le cœur | IGN-09 → `IGN-R` | Dévier une pulsation | Très longue |

**Interdits :**
- IGN-07 en même temps qu'IGN-05 ou IGN-09 ;
- trois attaques lourdes sans récupération ;
- deux rails actifs ;
- un IGN-09 au moment où le joueur se relève.

### Pression et respiration

La réchauffe `IGN-R` est la respiration de ce boss. Le joueur peut **la provoquer** en refroidissant l'atelier : la respiration se mérite.

### Conclusion (PROPOSITION v1.2)

Ignaroth tombe à genoux devant l'enclume, et son marteau glisse. La forge se tait pour la première fois. Le sceau noir reste fondu dans la lave autour du cœur. Il n'est pas expliqué, et rien n'affirme qu'il le contrôlait (v0.1, mystères).

## A5.5 Contrôle qualité

- La pression de l'atelier rend lisible et jouable la « pression thermique » demandée par l'identité.
- Les mécaniques proches de Gorvak sont gardées ici ; Gorvak sera différencié au lot C.
- **À ARBITRER :**
  - la pression de l'atelier et la réchauffe `IGN-R` ajoutent un système et un pattern sans attaque ;
  - le joueur peut déclencher la vapeur et dévier une pulsation ;
  - ce sont des règles nouvelles à valider.
