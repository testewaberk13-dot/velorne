# LOT C — BOSS 015 : HRAFN, ROI DES PILLARDS — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix codes 015-P01 à P10 sont conservés.

**Langage de combat :** le **raid**. Hrafn frappe, se replie derrière une épave, revient au harpon. Il est lourd, et la glace du fjord est son point faible : le joueur peut **l'attirer sur la glace fissurée**.

**Doublons avec Grakhul — VALIDÉ par le créateur le 8 décembre 2026, refonte appliquée :**
- 015-P05 « Garde du pavois » (trois pas, puis coup de bouclier) reproduit presque exactement GRK-09 « Dernière poussée » (deux pas, puis coup de bouclier) ;
- P03 (charge) était proche de GRK-06, recentrée sur la glace. P04 (feinte haute/basse) doublait GRK-07 et MAL-08 : il est **remplacé** par une création nouvelle, la Hache de jet.

La v1.2 recentre ces trois patterns sur le raid et la glace. Les noms sont conservés.

**Limite d'IA :** la v0.2 dit que Hrafn « observe le comportement du joueur ». La v1.2 précise qu'il réagit seulement à des déclencheurs immédiats (distance, couvert, position sur la glace). L'adaptation aux habitudes reste réservée à Malvorak.

**Garde-fous (v0.2) :** il ne contrôle pas les baleines, le silence des baleines n'est pas expliqué, et le coffret vide reste un mystère.

## C3.1 Introduction (PROPOSITION v1.2)

Sous l'arche de squelette de baleine, un drakkar échoué. Hrafn débarque en sautant dans l'eau peu profonde, hache à la main, et plante son pavois dans la grève. Il frappe deux fois le pavois du plat de la hache, et un pillard répond d'une épave. Pas un bruit du côté de la mer. Le joueur voit en silence le roi, son couvert, ses hommes, et la glace fissurée entre eux.

## C3.2 Mécanique transverse : la glace du fjord (PROPOSITION v1.2, À ARBITRER)

- **Signal :** des plaques de glace fissurées, lisibles (fissures blanches, craquements quand on marche dessus).
- **Le joueur est léger :** il traverse sans risque.
- **Hrafn est lourd :** s'il s'arrête sur une plaque fissurée (après une charge ou un coup lourd), elle cède et il tombe dans l'eau peu profonde. Il met du temps à en sortir : c'est la plus grande fenêtre de punition du combat.
- **Il le sait :** il évite de marcher sur la glace fissurée, mais il peut y être **entraîné** par ses propres charges (P03) ou par son harpon (P09).
- **P08 « Glace rompue » existe déjà (v0.2) :** il casse la glace pour gêner le joueur. Une eau peu profonde, sans danger mortel (v0.2).

Implémentation : des acteurs `PlaqueGlace` avec un seuil de poids. Une détection d'arrêt de Hrafn sur une plaque fissurée. Un état `A_l_eau` avec une longue animation de sortie.

## C3.3 Patterns approfondis

### 015-P01 — Hache du chef

1. **Identité :** la hache passée derrière l'épaule, puis le coup en diagonale.
2. **Déclenchement :** joueur à portée moyenne.
3. **Comportement :** arme derrière l'épaule, puis frappe diagonale (v0.2).
4. **Télégraphie :** sa garde indique l'angle (v0.2).
5. **Zone :** arc diagonal.
6. **Conséquences :** dégâts élevés. L'arme reste au sol.
7. **Contre-jeu :** esquiver du côté opposé à l'angle, bloquer, puis punir l'arme au sol (v0.2).
8. **Variantes :** sur la glace fissurée, l'impact la casse sous lui.
9. **Enchaînements :** peut précéder P02.
10. **Implémentation UE5 :** volume `arc` incliné. Un impact au sol sur une plaque compte comme arrêt lourd.

### 015-P02 — Balayage de grève

1. **Identité :** un revers horizontal qui repousse.
2. **Déclenchement :** joueur au contact.
3. **Comportement :** pied avant qui pivote, puis balayage (v0.2).
4. **Télégraphie :** le pivot du pied (v0.2).
5. **Zone :** arc.
6. **Conséquences :** dégâts moyens et recul.
7. **Contre-jeu :** sortir de l'arc.
8. **Variantes :** il repousse le joueur vers l'eau, mais jamais hors de l'arène (v0.2).
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** volume `arc` avec recul.

### 015-P03 — Charge de brise-coque *(recentrée)*

1. **Identité :** l'épaule en avant, la course qui fend la grève… et parfois la glace.
2. **Déclenchement :** joueur à moyenne portée, de préférence **de l'autre côté d'une plaque fissurée** (c'est là qu'il prend des risques).
3. **Comportement :** épaule baissée, puis charge courte jusqu'à une distance maximale (v0.2). À l'arrêt, il est sur la plaque.
4. **Télégraphie :** épaule baissée, raclement des bottes.
5. **Zone :** capsule en ligne courte.
6. **Conséquences :** dégâts élevés. S'il percute une épave, il est sonné (v0.2). S'il s'arrête sur une plaque fissurée, il tombe à l'eau (C3.2).
7. **Contre-jeu :** se placer pour que la plaque soit sur sa trajectoire, puis esquiver.
8. **Variantes :** ce qui la distingue de GRK-06, c'est que la punition dépend de **la glace** que le joueur choisit.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** trajectoire figée au `Commit`. Test d'arrêt sur `PlaqueGlace`.

### 015-P04 — Hache de jet *(nouveau ; remplace « Feinte du roi », qui doublait GRK-07 et MAL-08)*

**DÉCISION DU CRÉATEUR, 8 décembre 2026 :** mécanique en double remplacée par une création nouvelle. L'ancien texte reste dans la partie II, pour l'historique.

1. **Identité :** le roi pillard lance sa hache, puis la rappelle par la corde du harpon.
2. **Déclenchement :** joueur à moyenne distance, derrière un obstacle ou en train de fuir.
3. **Comportement :** il lance la hache. Elle se plante dans l'épave, la glace ou le sol. Hrafn se bat ensuite au pavois et au poing, jusqu'à ce qu'il tire la corde : la hache revient **en ligne droite** de son point d'impact jusqu'à sa main.
4. **Télégraphie :** le bras armé ramené loin derrière la tête au lancer. Au rappel, la corde se tend entre lui et la hache et vibre.
5. **Zone :** le lancer suit une ligne. Au retour, la ligne relie la hache à Hrafn, et sa position au moment du rappel compte.
6. **Conséquences :** dégâts élevés à l'aller comme au retour. **Sans hache, il est moins dangereux et plus lent.**
7. **Contre-jeu :**
   - esquiver le lancer ;
   - ne jamais se tenir entre Hrafn et sa hache ;
   - si la hache est plantée dans une plaque de glace, **briser cette plaque** : la hache coule, Hrafn est désarmé longtemps et ne fait plus que des coups de pavois.
8. **Variantes :** si la corde est coupée, il doit aller chercher sa hache à pied, ce qui ouvre une longue fenêtre.
9. **Enchaînements :** le rappel peut l'entraîner lui-même sur une plaque fissurée (lien avec C3.2).
10. **Implémentation UE5 :** acteur `Hache` (états `en_main`, `plantee`, `coulee`), corde frappable, volume `ligne` dynamique au rappel, figé au moment de la tension.

### 015-P05 — Garde du pavois *(recentré, validé le 8 décembre)*

1. **Identité :** le pavois planté dans la grève comme un rempart de raid, derrière lequel le roi recharge son harpon.
2. **Déclenchement :** joueur à distance, ou Hrafn blessé dans le cycle.
3. **Comportement :** il plante le pavois et se tient derrière. Il prépare un tir de harpon (P09) par-dessus.
4. **Télégraphie :** le pavois planté avec un bruit sourd, et le harpon qu'on arme.
5. **Zone :** aucune pour le pavois. Le tir suit.
6. **Conséquences :** le pavois bloque les coups de face et les tirs de face.
7. **Contre-jeu :** **contourner** le pavois (il ne le déplace pas), ou le briser par des coups lourds.
8. **Variantes :** si un pillard est présent, il se place à côté du pavois et forme un mur de deux. Il faut alors contourner par un côté seulement.
9. **Enchaînements :** suivi de P09.
10. **Implémentation UE5 :** acteur `Pavois` fixe avec des points de vie. Hrafn passe en état `Couvert`. Plus de séquence de pas, donc plus de doublon avec GRK-09.

### 015-P06 — Rugissement du roi

1. **Identité :** l'appel d'un pillard depuis une porte d'épave.
2. **Déclenchement :** aucun pillard actif.
3. **Comportement :** appel, puis un pillard entre par une porte signalée (v0.2).
4. **Télégraphie :** la hache levée vers le ciel.
5. **Zone :** aucune.
6. **Conséquences :** un renfort humain unique (v0.2).
7. **Contre-jeu :** interrompre l'appel (v0.2).
8. **Variantes :** le pillard va de préférence vers le pavois (P05).
9. **Enchaînements :** avant P05.
10. **Implémentation UE5 :** sous-temps interruptible.

### 015-P07 — Ours des glaces

1. **Identité :** un sifflement, et un ours charge une fois sur une ligne marquée.
2. **Déclenchement :** phase 2, aucun ours actif.
3. **Comportement :** sifflement, puis l'ours charge sur une ligne (v0.2).
4. **Télégraphie :** la ligne marquée.
5. **Zone :** ligne.
6. **Conséquences :** dégâts élevés. Hrafn ne lance pas d'attaque lourde pendant cette charge (v0.2).
7. **Contre-jeu :** sortir de la ligne. **PROPOSITION :** l'ours est lourd lui aussi : une plaque fissurée sur sa ligne le fait tomber à l'eau, et il quitte le combat.
8. **Variantes :** une seule charge, puis l'ours repart.
9. **Enchaînements :** pendant une respiration de Hrafn.
10. **Implémentation UE5 :** IA d'ours à une seule charge. Il partage la règle de poids des plaques.

### 015-P08 — Glace rompue

1. **Identité :** il frappe une plaque, qui se fissure puis cède.
2. **Déclenchement :** joueur sur une plaque saine.
3. **Comportement :** frappe, fissure, délai fixe, puis rupture (v0.2).
4. **Télégraphie :** la fissure qui s'étend.
5. **Zone :** la plaque.
6. **Conséquences :** eau peu profonde, non létale (v0.2). Ralentissement du joueur.
7. **Contre-jeu :** quitter la plaque.
8. **Variantes :** une plaque fissurée sans être rompue devient un piège pour **lui** (C3.2).
9. **Enchaînements :** prépare P03.
10. **Implémentation UE5 :** changement d'état de `PlaqueGlace` : `saine`, puis `fissuree`, puis `rompue`.

### 015-P09 — Ancre de harpon

1. **Identité :** le harpon relié à une corde, qui se tend puis tire.
2. **Déclenchement :** joueur à distance, souvent depuis le pavois.
3. **Comportement :** lancer, la corde se tend, puis traction (v0.2).
4. **Télégraphie :** la corde qui se tend (v0.2).
5. **Zone :** ligne.
6. **Conséquences :** il tire le joueur vers lui sur une courte distance. **PROPOSITION :** s'il rate le joueur et accroche une épave, il **se tire lui-même** vers l'épave (repositionnement).
7. **Contre-jeu :** couper la corde, puis punir la récupération (v0.2). Ou esquiver pour qu'il se tire **sur la glace fissurée**.
8. **Variantes :** différente du grappin de Morne, qui sert à l'abordage. Ici, le harpon sert au déplacement du raider et à le faire chuter.
9. **Enchaînements :** après P05.
10. **Implémentation UE5 :** corde frappable. Deux résultats : traction du joueur, ou déplacement de Hrafn vers le point d'accroche.

### 015-P10 — Silence du fjord

1. **Identité :** il cesse les appels et se bat seul : deux coups, puis la hache lancée.
2. **Déclenchement :** phase 3.
3. **Comportement :** deux attaques personnelles, puis une feinte (v0.2).
4. **Télégraphie :** il jette son pavois.
5. **Zone :** P01, P02, puis P04 (Hache de jet).
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** esquiver les deux coups, puis ne pas rester entre Hrafn et sa hache au rappel.
8. **Variantes :** sans pavois, il se repose davantage sur la charge, donc sur la glace.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## C3.4 Structure du combat (phases v0.2 précisées)

- **I, le débarquement (100–70 %) :** P01 à P04, P08. Le joueur découvre la glace.
- **II, le raid (70–35 %) :** P05, P06, P07, P09. Pavois, harpon, renforts : contourner et attirer sur la glace.
- **III, le silence (35–0 %) :** P10. Plus de pavois ni d'appels, il se bat seul.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| Le leurre | P08 → P03 | L'attirer sur la glace | Hrafn à l'eau |
| Le rempart | P06 → P05 → P09 | Contourner | Corde coupée |
| La hache | P04 + glace | Couler la hache | Hrafn désarmé |
| L'ours | P07 + glace | Placement | Ours parti |

**Conclusion (PROPOSITION v1.2) :** Hrafn recule dans l'eau jusqu'aux genoux, lâche sa hache et regarde la mer. On n'entend rien. Le coffret vide au cercle brisé est sur lui. **Les baleines ne chantent pas à sa mort**, car la source ne l'établit pas. Leur retour dépend de la quête de la Ligue.

**À ARBITRER :**
- les trois patterns recentrés (P03, P05, P09) ;
- la règle de poids de la glace ;
- l'ours qui tombe à l'eau.
