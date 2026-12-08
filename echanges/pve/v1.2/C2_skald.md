# LOT C — BOSS 013 : SKALD, GÉANT DES VENTS — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix codes 013-P01 à P10 sont conservés.

**Langage de combat :** le vent est une **géographie**. Skald sculpte des couloirs, des zones d'abri et des zones exposées. Le joueur gagne en lisant **d'où vient le vent** et en se plaçant à l'abri, du bon côté.

**Ce qui le distingue :**
- **Morne** modifie la vitesse du joueur par la pente du pont. **Skald** ne touche jamais à la vitesse de base. Il pousse pendant ses rafales, il **dévie les projectiles** et il crée des **ombres de vent** derrière les rochers ;
- la harpe (P05) est un outil de direction du vent, pas un chant. Elle reste distincte de Nérissa et de Lumenor.

**Garde-fous (v0.2) :** ne pas faire de Skald un Veilleur, ne pas confondre Veilleurs et Gardiens, préserver le sens du « dernier souffle d'Aether ». Le nom du pattern P09 « Dernier souffle » est un geste de combat : il n'explique pas cette expression.

## C2.1 Introduction (PROPOSITION v1.2)

Sur le plateau, les herbes se couchent toutes dans le même sens. Un grondement : Skald se lève derrière l'abri rocheux central, qu'on avait pris pour un rocher. Il tient la harpe du vent contre lui et effleure une corde. Toutes les herbes basculent dans l'autre sens. Le joueur voit en silence que **ce géant commande au vent**, et que les herbes le montrent.

## C2.2 Mécanique transverse : la rose des vents (PROPOSITION v1.2, À ARBITRER)

- **Signal :** un vent dominant souffle dans une direction lisible (herbes couchées, rubans de poussière, v0.2). Skald le change seulement avec un geste de harpe visible.
- **Ombre de vent :** derrière chacun des trois abris, côté opposé au vent, une zone abritée. Les rafales (P01, P04, P09) n'y poussent pas et n'y blessent pas.
- **Projectiles :** ceux du joueur et ceux de Skald (rocs) sont déviés par le vent. Ils portent plus loin dans le sens du vent et moins loin contre lui. La déviation est petite et constante, donc apprenable.
- **Ordre de rotation :** il est fixe, toujours dans le même sens. Un joueur attentif sait où sera la prochaine ombre de vent.

Implémentation : une variable d'arène `vent_dir`, avec rotation par paliers. Les zones d'ombre sont calculées dynamiquement derrière les abris. Une force latérale constante est appliquée aux projectiles.

## C2.3 Patterns approfondis

### 013-P01 — Frappe de bourrasque

1. **Identité :** un poing frappe le sol, et une rafale part droit devant.
2. **Déclenchement :** joueur aligné avec lui, à découvert.
3. **Comportement :** épaules verrouillées, puis frappe et rafale rectiligne (v0.2).
4. **Télégraphie :** les épaules qui se verrouillent (v0.2), et l'herbe qui se couche sur la ligne.
5. **Zone :** ligne.
6. **Conséquences :** dégâts moyens et forte poussée.
7. **Contre-jeu :** sortir de la ligne, ou se mettre derrière un rocher (v0.2).
8. **Variantes :** dans le sens du vent dominant, la ligne est plus longue.
9. **Enchaînements :** dernier élément de P10.
10. **Implémentation UE5 :** volume `ligne` avec poussée. Les ombres de vent annulent l'effet.

### 013-P02 — Balayage des hautes herbes

1. **Identité :** un revers de bras accompagné d'un vent latéral.
2. **Déclenchement :** joueur sur le flanc.
3. **Comportement :** balayage horizontal et vent latéral annoncé par les herbes (v0.2).
4. **Télégraphie :** les herbes se couchent du côté où va le bras.
5. **Zone :** arc, puis une bande de poussée.
6. **Conséquences :** dégâts moyens. La poussée éloigne le joueur.
7. **Contre-jeu :** passer sous le bras, ou esquiver dans le sens du flux (v0.2).
8. **Variantes :** en phase 2, la poussée peut renvoyer le joueur vers un loup.
9. **Enchaînements :** peut précéder P07, le joueur étant poussé à découvert.
10. **Implémentation UE5 :** volume `arc`, suivi d'un volume de force.

### 013-P03 — Pression atmosphérique

1. **Identité :** l'air se comprime autour du joueur en trois temps, puis éclate.
2. **Déclenchement :** joueur immobile à l'abri depuis longtemps. Cela empêche de se cacher indéfiniment.
3. **Comportement :** un cercle se resserre en trois temps, puis une onde circulaire part (v0.2).
4. **Télégraphie :** trois anneaux de poussière, et la pression sonore qui monte.
5. **Zone :** cercle autour de la position du joueur au début.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sortir avant la fermeture, ou traverser l'onde au relâchement (v0.2).
8. **Variantes :** c'est le seul pattern qui touche dans une ombre de vent. C'est l'anti-campement.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** volume `cercle` différé, posé au `Telegraph_Start`.

### 013-P04 — Couloir traversant

1. **Identité :** un couloir de vent violent qui traverse toute l'arène.
2. **Déclenchement :** milieu de cycle de pression.
3. **Comportement :** particules sur l'axe plusieurs secondes avant, puis le couloir (v0.2).
4. **Télégraphie :** l'axe se dessine longtemps à l'avance (v0.2).
5. **Zone :** bande large.
6. **Conséquences :** poussée forte et dégâts légers.
7. **Contre-jeu :** se placer dans un abri aligné, ou sortir du couloir (v0.2).
8. **Variantes :** son axe est toujours celui du vent dominant, ce qui le rend prévisible.
9. **Enchaînements :** premier élément de P10.
10. **Implémentation UE5 :** volume `ligne` large, avec force. Les ombres de vent sont calculées.

### 013-P05 — Harpe des rafales

1. **Identité :** trois cordes pincées, trois éventails de vent de gauche à droite.
2. **Déclenchement :** joueur à distance moyenne, devant lui.
3. **Comportement :** trois notes, puis trois éventails successifs (v0.2).
4. **Télégraphie :** la main sur la corde gauche, puis centrale, puis droite. Chaque note a sa hauteur.
5. **Zone :** trois secteurs successifs.
6. **Conséquences :** dégâts moyens par secteur.
7. **Contre-jeu :** lire la cadence et avancer entre les éventails, ou interrompre la préparation (v0.2).
8. **Variantes :** **PROPOSITION :** la dernière note fait tourner le vent dominant d'un palier (C2.2). C'est le seul geste qui le change.
9. **Enchaînements :** il change la donne pour les patterns suivants.
10. **Implémentation UE5 :** trois volumes de secteur. Événement `rotation_vent`.

### 013-P06 — Appel des Hurlevents

1. **Identité :** un hurlement qui fait venir un loup des Hurlevents.
2. **Déclenchement :** aucun loup actif.
3. **Comportement :** appel, puis un loup entre par une entrée marquée et tente de contourner (v0.2).
4. **Télégraphie :** Skald met ses mains en porte-voix.
5. **Zone :** celle du loup.
6. **Conséquences :** pression de flanc.
7. **Contre-jeu :** interrompre l'appel, ou garder le loup en vue. Renfort unique (v0.2).
8. **Variantes :** le loup **contourne par l'ombre de vent**, là où le joueur se cache. C'est le vrai danger des abris.
9. **Enchaînements :** combiné avec P02.
10. **Implémentation UE5 :** IA de loup qui cherche la zone d'ombre où se trouve le joueur.

### 013-P07 — Chute du roc

1. **Identité :** un géant des rocs lance un bloc depuis le bord du plateau.
2. **Déclenchement :** phase 2, joueur à découvert.
3. **Comportement :** lancer, ombre et grondement, puis chute (v0.2).
4. **Télégraphie :** l'ombre au sol (v0.2), et le géant visible sur le bord.
5. **Zone :** cercle.
6. **Conséquences :** dégâts élevés. Le bloc reste comme obstacle (v0.2) **et devient un nouvel abri**, avec sa propre ombre de vent.
7. **Contre-jeu :** quitter le cercle.
8. **Variantes :** le bloc est dévié par le vent, mais l'ombre au sol en tient compte.
9. **Enchaînements :** après P02.
10. **Implémentation UE5 :** projectile balistique avec force de vent, et ombre calculée **après** la déviation. Un nouvel acteur abri est créé.

### 013-P08 — Vortex de plateau

1. **Identité :** Skald tourne sur lui-même et lâche un vortex qui dérive.
2. **Déclenchement :** phase 2, joueur loin.
3. **Comportement :** rotation, puis le vortex dérive sur un axe fixe (v0.2).
4. **Télégraphie :** sa rotation, et la trajectoire du vortex dessinée dans l'herbe.
5. **Zone :** cercle mobile.
6. **Conséquences :** aspiration légère et dégâts au centre.
7. **Contre-jeu :** franchir par le bord, ou utiliser le flux pour accélérer l'approche (v0.2).
8. **Variantes :** il dérive dans le sens du vent dominant.
9. **Enchaînements :** pendant ce temps, Skald est en récupération : fenêtre de punition.
10. **Implémentation UE5 :** acteur qui se déplace sur une ligne, avec une force centripète faible.

### 013-P09 — Dernier souffle

1. **Identité :** le géant aspire tout l'air du plateau, puis le rend d'un coup.
2. **Déclenchement :** phase 3, au plus une fois par cycle de pression.
3. **Comportement :** aspiration vers lui, puis grande onde frontale (v0.2).
4. **Télégraphie :** la poitrine qui se gonfle, et tout le plateau qui est tiré vers lui.
5. **Zone :** grand cône frontal.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** se placer sur un flanc pendant l'aspiration, puis punir la récupération (v0.2). Un abri sur le flanc donne une ombre.
8. **Variantes :** l'aspiration ne tire jamais le joueur au contact. Elle est bornée.
9. **Enchaînements :** suivi d'une longue récupération.
10. **Implémentation UE5 :** force d'aspiration bornée, puis volume `cone`.

### 013-P10 — Ciel en rotation

1. **Identité :** le cycle complet du ciel : couloir, deux pressions, bourrasque.
2. **Déclenchement :** phase 3.
3. **Comportement :** couloir, deux pressions circulaires, puis frappe de bourrasque, dans un ordre stable (v0.2).
4. **Télégraphie :** les rubans montrent le cycle (v0.2).
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** atteindre le flanc après la dernière onde (v0.2).
8. **Variantes :** aucune. L'ordre stable est la récompense de l'apprentissage.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## C2.4 Structure du combat (phases v0.2 précisées)

- **I, le vent dominant (100–70 %) :** P01 à P05. Une seule rotation du vent. Le joueur apprend les abris et les ombres de vent.
- **II, le plateau s'anime (70–35 %) :** P06, P07 et P08 s'ajoutent. Un renfort au plus à la fois (loup ou géant). Les abris ne sont plus sûrs à cause du loup.
- **III, le ciel tourne (35–0 %) :** P09 et P10. Rotations plus fréquentes, toujours annoncées par la harpe.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| La poussée | P02 → P07 | Ne pas finir à découvert | Après le lancer |
| La cachette | P06 + abri | Surveiller l'ombre | Loup éliminé |
| La harpe | P05 → rotation | Anticiper la nouvelle ombre | Après les éventails |
| Le souffle | P09 | Flanc et abri | Longue |

**Conclusion (PROPOSITION v1.2) :** Skald tombe assis contre un abri. Le vent cesse pour la première fois du combat, et les herbes se redressent. Le sceau noir cousu dans sa ceinture est visible. La harpe reste muette. Rien n'est dit sur les Veilleurs.

**À ARBITRER :**
- la rose des vents ;
- la déviation des projectiles ;
- la rotation du vent par la dernière note de la harpe.
