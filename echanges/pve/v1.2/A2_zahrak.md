# LOT A — BOSS 002 : ZAHRAK, ROI DES SABLES — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.1. Les neuf patterns ZAH-01 à ZAH-09 sont conservés, sans renommage. La v1.2 ajoute les rubriques manquantes et la structure complète.

**Langage de combat :** l'épée, les mirages et la maîtrise de la distance. Zahrak est un **duelliste physique** : tout ce qui peut blesser vient de son sabre ou du sable qu'il déplace avec son corps. Ses mirages sont des leurres sans dégâts, nés de la chaleur et du sable soulevé. Aucun n'est magique, aucun ne frappe.

**Frontière avec Azhar (011) — À ARBITRER :** la fiche v0.2 d'Azhar reprend mot pour mot huit noms de patterns de Zahrak (Croissant de dune, Double entaille des caravanes, Pas du mirage, Piqûre du scorpion, Voile de sable, Lame enfouie, Faux horizon, Sentence du Sultan). C'est un doublon interdit par la consigne. La fiche de Zahrak est la plus ancienne et la plus détaillée : elle garde ces noms. La refonte d'Azhar est proposée au lot B, avec une règle claire :
- **Zahrak** ne se téléporte jamais, ne lance aucun projectile magique, et ses doubles ne frappent jamais ;
- **Azhar** est un illusionniste lié à sa lampe : réapparitions, sable animé, eau illusoire.

## A2.1 Introduction et mise en scène (PROPOSITION v1.2)

Dans la cour ensablée du palais, Zahrak est assis sur les restes d'un trône. Il se lève sans hâte et tire le sabre au moment où le joueur atteint le centre de la cour. Aucun discours. Il trace dans le sable, du bout de la lame, une ligne entre lui et le joueur, puis recule d'un pas. Ce geste annonce la règle du combat : **la distance lui appartient**. Le sceau fendu du turban est visible, sans lueur.

## A2.2 Mécanique transverse : l'écart du Sultan (PROPOSITION v1.2)

Zahrak a une **portée préférée**, la portée moyenne de son sabre. Hors attaque, il marche en pas croisés pour la retrouver : il avance si le joueur s'éloigne, recule si le joueur colle.

- Le joueur qui **impose** une autre distance force Zahrak à s'engager avec des patterns plus risqués pour lui : ZAH-04 si le joueur reste collé ou avance en ligne droite, ZAH-08 si le joueur reste loin.
- Ces deux patterns ont les récupérations les plus longues. **Maîtriser la distance, c'est provoquer ses meilleures fenêtres de punition.**
- La marche de placement ne fait pas de dégâts. C'est la respiration naturelle du combat.

Implémentation : un paramètre `ecart_ideal` (à régler) et un état de placement `Footwork`. Le directeur augmente le poids de ZAH-04 ou ZAH-08 selon le temps passé hors de l'écart idéal.

## A2.3 Patterns approfondis

### ZAH-01 — Croissant de dune

1. **Identité :** la coupe courbe et diagonale du sabre, la phrase de base du duelliste.
2. **Déclenchement :** joueur à l'écart idéal, dans le demi-plan frontal.
3. **Comportement :** poignet qui tourne, poids sur le pied arrière, une coupe en croissant légèrement montante.
4. **Télégraphie :** rotation du poignet et inclinaison de la lame. Le reflet du soleil passe sur le tranchant juste avant le coup : un signal lumineux, physique et naturel.
5. **Zone :** arc courbe de portée moyenne, côté sabre. Jamais à 360 degrés.
6. **Conséquences :** dégâts standard.
7. **Contre-jeu :** esquive à travers le plan de coupe, vers le côté opposé au sabre ; sortie de portée ; parade si l'arme le permet.
8. **Variantes :** en phase 2, il peut sortir d'un Pas du mirage (ZAH-03) sur le côté où le joueur a esquivé. Le pas reste visible avant.
9. **Enchaînements :** peut précéder ZAH-02 (la seconde entaille commence alors du côté opposé) ou une marche de placement. Jamais suivi immédiatement de ZAH-06.
10. **Implémentation UE5 :** volume `arc` sur `Weapon_R`, avec une inclinaison déclarée dans le JSON. Reflet : événement `Telegraph_Start` vers un effet visuel sur le tranchant.

### ZAH-02 — Double entaille des caravanes

1. **Identité :** deux coupes, aller et retour, qui punissent celui qui recule trop tôt.
2. **Déclenchement :** joueur à l'écart idéal ou légèrement plus près, et qui vient d'esquiver une fois en reculant.
3. **Comportement :** une première coupe diagonale, un pivot du pied avant, une seconde coupe de retour. Le pivot laisse le temps de réévaluer.
4. **Télégraphie :** première coupe annoncée par l'épaule. Pivot du pied avant visible entre les deux. Deux sons de lame distincts, aigu puis grave.
5. **Zone :** deux arcs successifs de directions opposées. La seconde coupe vise la position du joueur au moment du pivot, puis ne suit plus.
6. **Conséquences :** dégâts standard par coupe. Si la première touche, le petit recul du joueur ne garantit jamais la seconde : la seconde est réorientée au pivot.
7. **Contre-jeu :** esquiver la première, lire le pivot, esquiver la seconde vers l'extérieur ; ou se désengager après la première. La punition vient après la seconde.
8. **Variantes :**
   - **Phase 1 :** la seconde coupe ne sort que si le joueur reste à portée au pivot ; sinon Zahrak se remet en garde.
   - **Phase 2 :** même règle, mais le pivot peut finir sur un Pas du mirage au lieu de la seconde coupe si le joueur est déjà loin.
9. **Enchaînements :** fin de séquence. Récupération finale moyenne, sur son flanc armé.
10. **Implémentation UE5 :** deux sous-temps actifs séparés par un sous-temps `pivot`. Pendant le pivot, l'orientation peut être corrigée une seule fois, jusqu'à un angle plafonné. Condition de seconde coupe : `joueur_a_portee_au_pivot`.

### ZAH-03 — Pas du mirage

1. **Identité :** le pas oblique rapide d'un danseur de dunes. Le manteau traîne derrière lui une traînée de chaleur qui laisse un bref mirage de sa position précédente.
2. **Déclenchement :** le joueur le poursuit en ligne droite, ou le vise depuis loin à l'arc ou par un sort.
3. **Comportement :** pas oblique rapide sur un côté. Un mirage sans dégâts reste un instant à l'ancienne position et s'efface. Si le joueur continue sa poursuite, une coupe courte suit.
4. **Télégraphie :** tissu du turban et pan du manteau soulevés **dans le sens du pas**. Le vrai corps reste visible pendant tout le pas. Le mirage n'a pas d'ombre au sol.
5. **Zone :** pendant le pas, aucune. Coupe éventuelle : arc court à l'arrivée.
6. **Conséquences :** surtout spatiales. Un joueur qui frappe le mirage frappe dans le vide.
7. **Contre-jeu :** suivre le manteau et l'ombre, ne pas frapper l'ancienne position, attendre que Zahrak ait repris appui.
8. **Variantes :**
   - **Phase 1 :** il ne laisse pas de mirage, c'est un simple pas.
   - **Phase 2 :** il laisse un mirage. S'il sert d'amorce à ZAH-07, le pas est plus long.
9. **Enchaînements :** peut précéder ZAH-01, ZAH-04 ou ZAH-07. Jamais deux pas de suite sans récupération.
10. **Implémentation UE5 :**
    - déplacement en root motion borné, toujours **continu**, sans téléportation ;
    - le mirage est un acteur visuel sans collision ni volume, qui disparaît après un délai ;
    - drapeau `laisse_mirage` actif en phase 2 seulement ;
    - test du noyau : distance parcourue toujours inférieure au maximum déclaré, et trajectoire continue.

### ZAH-04 — Piqûre du scorpion

1. **Identité :** l'estoc bas et rapide qui punit l'approche en ligne droite.
2. **Déclenchement :** le joueur avance droit vers lui, ou reste collé hors de l'écart idéal (A2.2).
3. **Comportement :** centre de gravité abaissé, sabre à la hanche, estoc droit.
4. **Télégraphie :** l'abaissement du corps est le signal. Le sabre recule contre la hanche, avec un sifflement court.
5. **Zone :** ligne étroite et droite, de portée limitée.
6. **Conséquences :** dégâts moyens. L'estoc interrompt une attaque du joueur en cours d'anticipation.
7. **Contre-jeu :** pas latéral (le meilleur), parade précise. Reculer en ligne droite est risqué, car la portée de l'estoc dépasse un petit recul.
8. **Variantes :** raté → récupération longue, Zahrak en appui avant. C'est la meilleure punition au corps à corps.
9. **Enchaînements :** peut suivre un Pas du mirage. Jamais suivi d'un autre estoc.
10. **Implémentation UE5 :** volume `ligne` étroit sur `Weapon_R`. Poids augmenté par la condition `approche_lineaire` (vitesse du joueur alignée sur l'axe boss-joueur) et par le temps passé trop près.

### ZAH-05 — Voile de sable

1. **Identité :** un coup de talon soulève un rideau de sable bas. Zahrak change d'angle derrière.
2. **Déclenchement :** phase 2. Le joueur a un bon placement (il est resté à son flanc ou l'a punit deux fois de suite).
3. **Comportement :** coup de talon, sable soulevé autour de sa jambe, rideau bas qui part dans une direction visible. Zahrak se déplace derrière le rideau.
4. **Télégraphie :** le talon qui frappe et le sable qui se lève d'abord autour de la jambe. Le contour du vrai corps reste perceptible à travers le rideau. Le bruit de ses pas reste audible.
5. **Zone :** aucune. **Aucun dégât pendant le voile** (v0.1).
6. **Conséquences :** perte momentanée de repère, rien d'autre.
7. **Contre-jeu :** reculer pour élargir le champ de vision, suivre le bruit des pas et le déplacement du sable.
8. **Variantes :** il ne sert qu'à se repositionner. La première attaque qui suit le voile ne peut jamais partir avant la dissipation du rideau.
9. **Enchaînements :** peut précéder ZAH-01 ou ZAH-07, après la dissipation.
10. **Implémentation UE5 :**
    - effet de particules bas et localisé, de durée bornée ;
    - contour du boss rendu par un matériau en post-process qui reste visible à travers le sable ;
    - règle du noyau : aucun pattern offensif ne peut entrer en anticipation tant que le voile est actif.

### ZAH-06 — Lame enfouie

1. **Identité :** le sabre planté dans le sable puis arraché d'un coup vertical, qui projette un éventail de sable.
2. **Déclenchement :** joueur à portée moyenne, en face, immobile ou en train d'attaquer à distance.
3. **Comportement :** pointe plantée, coude et épaule levés, arrachement vertical, sable projeté en cône.
4. **Télégraphie :** la lame plantée est unique dans le kit. Le sable se met à vibrer autour de la pointe.
5. **Zone :** cône frontal, plus long que large. Jamais un cercle.
6. **Conséquences :** dégâts élevés et un bref aveuglement **visuel seulement** (vignettage léger sur les bords de l'écran) si le joueur est touché au visage. Aucune perte de contrôle.
7. **Contre-jeu :** sortir du cône par le côté, ou traverser son bord au bon moment. Le côté donne une punition moyenne à élevée.
8. **Variantes :** en phase 2, le cône peut être plus large quand le vent souffle dans la même direction. Le sens du vent est visible (les drapeaux de tissu de l'arène).
9. **Enchaînements :** peut suivre ZAH-03. Jamais suivi de ZAH-08.
10. **Implémentation UE5 :** volume `cone` posé au `Commit`, depuis la pointe. Largeur modifiée par la variable d'arène `direction_vent`, connue du joueur. Effet `aveuglement_leger` : uniquement en post-process.

### ZAH-07 — Faux horizon

1. **Identité :** deux silhouettes du Sultan, une seule a une ombre. Le vrai coupe, le faux s'efface.
2. **Déclenchement :** phase 2. Il faut que ZAH-03 avec mirage ait déjà été vu.
3. **Comportement :** un pas latéral crée deux silhouettes. Le faux double reste immobile puis disparaît. Le vrai Zahrak frappe depuis sa position réelle.
4. **Télégraphie :** seule la vraie silhouette projette une ombre et déplace le sable sous ses pieds (v0.1). Indice ajouté en v1.2 : le reflet du tranchant, celui de ZAH-01, n'apparaît que sur la vraie lame.
5. **Zone :** celle de la coupe du vrai corps, un arc de type ZAH-01.
6. **Conséquences :** celles de la coupe. Frapper le double ne coûte que le temps perdu.
7. **Contre-jeu :** regarder les pieds et l'ombre, ignorer le double, esquiver la coupe réelle.
8. **Variantes :** le double ne fait jamais de dégâts. Le nombre de doubles est **plafonné à un**, pour distinguer Zahrak d'Azhar, qui jouera sur plusieurs leurres.
9. **Enchaînements :** peut suivre ZAH-05 ou ZAH-03. Après la coupe réelle, récupération moyenne.
10. **Implémentation UE5 :**
    - le double est un acteur visuel sans collision ni volume, sans ombre (ombre désactivée) ;
    - test du noyau : un pattern ne peut créer de volume de dégâts que s'il est rattaché à l'acteur réel du boss ;
    - les deux indices (ombre et reflet) restent actifs avec les réglages graphiques minimaux.

### ZAH-08 — Sentence du Sultan

1. **Identité :** le sabre levé au-dessus de l'épaule, un temps d'arrêt, puis une coupe plongeante avec un pas engagé. Le jugement du roi.
2. **Déclenchement :** joueur loin, hors de l'écart idéal (A2.2), qui soigne, recharge ou attaque à distance.
3. **Comportement :** sabre levé, arrêt, grand pas engagé, coupe diagonale descendante.
4. **Télégraphie :** l'arrêt avec le sabre haut. Le turban flotte puis retombe au moment de l'engagement.
5. **Zone :** arc diagonal avec une avance réelle du corps. Portée annoncée, aucun suivi à 180 degrés.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** esquive latérale tardive, interruption par une compétence pendant l'arrêt, sortie de portée **avant** l'engagement.
8. **Variantes :** en phase 2, il peut être précédé d'une marche rapide pour combler la distance. Cette marche est visible et ne fait pas de dégâts.
9. **Enchaînements :** fin de la séquence de ZAH-09. Récupération longue : la meilleure punition à distance moyenne.
10. **Implémentation UE5 :** sous-temps `arret` interruptible, avec un seuil d'interruption déclaré. Engagement avec root motion bornée. Volume `arc` incliné.

### ZAH-09 — Le désert reprend son dû

1. **Identité :** le vent tombe d'un coup, le sable converge en deux lignes, et le Sultan avance derrière la seconde vague.
2. **Déclenchement :** phase 2, au plus une fois par cycle de pression, quand le joueur a de l'espace derrière lui.
3. **Comportement :**
   - silence du vent, tissus figés ;
   - deux lignes de sable convergent vers le joueur ;
   - deux vagues basses décalées dans le temps ;
   - Zahrak avance derrière la seconde vague pour une coupe de type ZAH-08.
4. **Télégraphie :** **l'arrêt du vent** est le signal unique : son coupé, drapeaux retombés. Les lignes se dessinent au sol avant les vagues.
5. **Zone :**
   - deux bandes basses qui traversent la cour avec un décalage ;
   - un couloir libre garanti entre les deux, et sur un côté ;
   - puis la coupe.
6. **Conséquences :** chaque vague fait un dégât léger et un petit déséquilibre. La coupe fait des dégâts élevés.
7. **Contre-jeu :**
   - sauter la première vague, ou passer par son extrémité ;
   - se déplacer latéralement par rapport à la seconde ;
   - esquiver la coupe finale.
8. **Variantes :** les vagues suivent la direction du vent en cours. Les bancs de sable de la phase 2 (v0.1) changent les couloirs, mais le couloir libre est toujours vérifié.
9. **Enchaînements :** fin de séquence. Longue récupération si tout a raté. Respiration forcée ensuite.
10. **Implémentation UE5 :**
    - volumes `ligne` larges, qui avancent à vitesse fixe ;
    - avant de lancer la seconde vague, le directeur vérifie la route de sortie (IV.1.4) ;
    - coupe finale : réutilisation de ZAH-08 avec la condition `apres_vague` ;
    - coût de pression maximal.

## A2.4 Structure du combat

### Phase 1 — Le roi des routes (environ 100 à 65 %)

- **Pool :** ZAH-01, 02, 04 et 08, plus ZAH-03 sans mirage.
- **Placement :** marche de placement fréquente (respiration).
- **Leçon :** la distance compte. Rester à l'écart idéal ne donne rien, l'imposer donne des ouvertures.

### Transition — Le vent se tait (v0.1 conservée)

Arrêt des attaques, vent coupé, main sur le turban. Aucune explication du sceau. Le délai de grâce s'applique.

### Phase 2 — Le trône mouvant (environ 65 à 0 %)

- **Pool :** tout le kit. ZAH-03 laisse un mirage.
- **Arène :** les bancs de sable se déplacent (v0.1).
- **Plafond :** un seul leurre à la fois, une seule ZAH-09 par cycle de pression.

### Combinaisons proposées (PROPOSITION v1.2)

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| Le duel | ZAH-01 → ZAH-02 | Lire le pivot | Après la seconde entaille |
| La poursuite piégée | ZAH-03 → ZAH-04 | Ne pas poursuivre en ligne droite | Après l'estoc raté |
| Le faux jour | ZAH-05 → ZAH-07 | Identifier le vrai corps | Après la coupe réelle |
| La sentence | Marche → ZAH-08 | Ne pas rester loin à soigner | Longue, après la coupe |
| Le dû | ZAH-09 → (ZAH-08 intégrée) | Lire le vent, garder un couloir | Très longue si tout est raté |

**Interdits :**
- ZAH-06 → ZAH-08 ;
- deux leurres actifs en même temps ;
- une attaque pendant le Voile de sable.

### Pression et respiration

La marche de placement est la respiration naturelle. Elle est plus fréquente en phase 1. En phase 2, la marche raccourcit, mais elle suit toujours ZAH-09 et ZAH-08.

### Conclusion (PROPOSITION v1.2)

Zahrak plante le sabre dans le sable pour ne pas tomber. Il reste un genou à terre, puis s'immobilise. Le turban glisse et le sceau fendu apparaît. Pas un mot sur l'étranger qui le lui a offert. La ligne qu'il avait tracée au début est effacée par le vent.

## A2.5 Contrôle qualité

- Mirages inoffensifs et plafonnés, vrai corps toujours physique : la frontière avec Azhar est tenue de ce côté.
- Distance : l'écart du Sultan est la mécanique propre à Zahrak, et aucun autre boss du lot A ne l'utilise.
- **À ARBITRER :** l'écart du Sultan (A2.2) est un ajout de système léger, mais il change la logique de choix des patterns. Proposition à valider par le créateur.
