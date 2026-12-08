# LOT B — BOSS 007 : CAPITAINE MORNE, LE NOYÉ — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix patterns MOR-01 à MOR-10 sont conservés.

**Langage de combat :** le commandement d'un équipage mort et la maîtrise d'un pont étroit. Morne ne se bat jamais seul dans sa tête : chaque geste est un ordre. Le navire lui-même est un acteur.

**Ce qui le distingue :**
- MOR-01 ressemble par sa forme à GRK-02 (balayage horizontal), et MOR-02 à ZAH-04 (estoc). La v1.2 leur donne une identité navale : MOR-01 se joue **avec le roulis**, MOR-02 **depuis les cordages** ;
- c'est le seul boss dont l'arène **penche**.

## B1.1 Introduction (PROPOSITION v1.2)

Le joueur monte à bord par la passerelle. Le pont est vide, le navire grince. Une cloche de quart sonne trois fois, toute seule. Morne sort de la cabine en essuyant l'eau de son visage. Il donne un premier ordre (« Aux postes. »), et deux mains de noyés agrippent le bastingage sans monter. Le combat commence quand Morne tire son arme. Le joueur a vu en silence les trois rôles du combat : le capitaine, l'équipage, le navire.

## B1.2 Mécanique transverse : le roulis (PROPOSITION v1.2, À ARBITRER)

Le pont penche alternativement vers bâbord et vers tribord, selon un cycle lent et régulier.

- **Annonce :** la cloche de quart tinte une fois avant chaque bascule, l'horizon visible bascule, et les objets libres (seaux, cordes) glissent.
- **Effet sur le joueur :** il est légèrement plus rapide dans la pente et plus lent en la remontant. Aucune glissade incontrôlée, aucune chute forcée.
- **Effet sur Morne :** il connaît le roulis. Ses coups balayés (MOR-01) et ses vagues (MOR-05) partent **dans le sens de la pente** quand c'est possible.
- **Contre-jeu :** se placer en haut de la pente, du côté qui monte, pour l'obliger à frapper « contre le roulis ». Ses récupérations y sont plus longues.
- **Phase 2 :** le roulis s'accentue un peu. Le cycle reste le même, et les télégraphes aussi.

Implémentation : une variable d'arène `gite`, de −1 à +1, avec une période fixe et une cloche émise à chaque changement de signe. Elle module la vitesse du joueur dans la pente (bornée) et le côté préféré des patterns. Les caméras et collisions restent horizontales : seul le décor et la physique de déplacement penchent.

## B1.3 Patterns approfondis

### MOR-01 — Taille du gaillard

1. **Identité :** le grand balayage d'un capitaine qui tient le pont, lancé dans le sens du roulis.
2. **Déclenchement :** joueur à portée moyenne, de préférence en bas de la pente.
3. **Comportement :** pied arrière planté, épaule ouverte, arc horizontal à hauteur du torse (v0.2).
4. **Télégraphie :** le pied qui se plante et l'épaule qui s'ouvre. Craquement de planche sous le pied.
5. **Zone :** arc frontal à hauteur du torse. Pas de pivot pendant l'actif (v0.2).
6. **Conséquences :** dégâts standard et petit recul dans le sens de la pente.
7. **Contre-jeu :** esquive arrière tardive, parade maîtrisée, passage derrière lui (v0.2). Si le joueur est en haut de la pente, l'arc est plus court.
8. **Variantes :** contre le roulis, récupération plus longue. En phase 2, il peut ouvrir MOR-10.
9. **Enchaînements :** peut précéder MOR-06 (ordre donné pendant la récupération). Jamais suivi immédiatement de MOR-05.
10. **Implémentation UE5 :** volume `arc`. Récupération modulée par `gite` × orientation de l'attaque.

### MOR-02 — Estoc du bosco

1. **Identité :** l'estoc vif du maître d'équipage, porté en se tenant d'une main au cordage.
2. **Déclenchement :** le joueur recule en ligne droite, ou reste à portée moyenne près d'un mât.
3. **Comportement :** il saisit un cordage, ramène la pointe près du corps, marque un bref arrêt, puis porte l'estoc en ligne (v0.2). Le cordage lui donne un léger élan.
4. **Télégraphie :** la main libre qui attrape la corde est le signal propre à Morne. Puis la pointe ramenée.
5. **Zone :** ligne étroite. Trajectoire fixe (v0.2).
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** esquive latérale, parade précise. Couper le cordage d'une attaque à distance pendant l'arrêt annule l'élan (portée réduite).
8. **Variantes :** sans cordage à proximité, l'estoc est plus court.
9. **Enchaînements :** peut suivre MOR-04 (corde déjà en main).
10. **Implémentation UE5 :** volume `ligne`. La longueur dépend de la présence d'un point d'ancrage `Cordage_*` dans un rayon donné. Événement `cordage_coupe`.

### MOR-03 — Coup de bastingage

1. **Identité :** le poing de l'arme dans le bois, qui fait courir une onde le long des planches.
2. **Déclenchement :** joueur aligné avec le sens des planches, à portée moyenne.
3. **Comportement :** frappe au pont, onde courte qui suit **le sens des planches** (v0.2 précisé).
4. **Télégraphie :** craquement et ligne de poussière humide (v0.2). Les planches se soulèvent l'une après l'autre.
5. **Zone :** bande droite qui suit le veinage du pont.
6. **Conséquences :** dégâts moyens et petit soulèvement.
7. **Contre-jeu :** sortir de la bande sur le côté, ou la sauter (non obligatoire).
8. **Variantes :** en phase 2, l'onde peut fragiliser une planche, qui devient une candidate pour MOR-08.
9. **Enchaînements :** peut préparer MOR-08.
10. **Implémentation UE5 :** volume `ligne` orienté selon l'axe des planches de l'arène (donnée de la carte). Marque `planche_fragile`.

### MOR-04 — Crochet de cordage

1. **Identité :** le grappin lancé comme pour un abordage.
2. **Déclenchement :** joueur loin, ou derrière un obstacle.
3. **Comportement :** lancer du crochet dans une zone annoncée. Un joueur resté dans la ligne est tiré sur une courte distance, jamais hors de l'arène (v0.2).
4. **Télégraphie :** le grappin tourne au-dessus de sa tête, de plus en plus vite.
5. **Zone :** ligne fine.
6. **Conséquences :** traction courte, sans contrôle prolongé (v0.2).
7. **Contre-jeu :** esquive latérale, couper le câble (attaque à distance ou en mêlée sur la corde tendue).
8. **Variantes :** si le crochet rate, il s'accroche au bastingage. En phase 2, Morne peut s'en servir pour se hisser vers le joueur : un déplacement visible, sans dégâts.
9. **Enchaînements :** peut précéder MOR-02.
10. **Implémentation UE5 :** volume `ligne`. La corde est un acteur frappable. Traction bornée, avec arrêt garanti avant les bords.

### MOR-05 — Vague de travers

1. **Identité :** la mer qui balaie le pont par le travers, du côté où le navire penche.
2. **Déclenchement :** au moment où le roulis passe au maximum d'un côté. Il faut qu'aucun renfort ne soit en train d'arriver.
3. **Comportement :** l'eau se retire du côté d'origine, puis une vague traverse une bande du pont (v0.2).
4. **Télégraphie :** retrait de l'eau et grondement (v0.2), plus la cloche de quart (B1.2).
5. **Zone :** bande large depuis le bord bas du roulis.
6. **Conséquences :** poussée sans renversement automatique (v0.2). Elle peut repousser les noyés.
7. **Contre-jeu :** se mettre derrière un obstacle fixe, ou traverser la vague au bon moment.
8. **Variantes :** **PROPOSITION :** la vague emporte aussi les noyés qu'elle touche. Le joueur peut l'utiliser pour se débarrasser d'un renfort.
9. **Enchaînements :** jamais en même temps que MOR-06 (v0.2 : pas de vague majeure en même temps qu'un appel).
10. **Implémentation UE5 :** volume `ligne` large qui avance, avec un côté lié à `gite`. Il applique la poussée à tous les acteurs, y compris les sbires.

### MOR-06 — Ordre : remontez

1. **Identité :** le capitaine qui appelle son équipage depuis la cale.
2. **Déclenchement :** moins de noyés actifs que le plafond de la phase.
3. **Comportement :** il tourne la tête vers une trappe et lève le bras. Bruit de coque, une main apparaît, puis un seul noyé arrive (v0.2).
4. **Télégraphie :** l'ordre crié est le **même mot** à chaque fois (« Remontez ! »), plus la main visible.
5. **Zone :** aucune pour l'ordre. Le noyé a ses propres attaques lentes.
6. **Conséquences :** pression latérale.
7. **Contre-jeu :** interrompre Morne pendant l'ordre (bras levé), éliminer le noyé, ou le pousser dans une vague.
8. **Variantes :** si l'ordre est interrompu, Morne chancelle et le noyé replonge.
9. **Enchaînements :** souvent après MOR-01. Jamais pendant MOR-05.
10. **Implémentation UE5 :** sous-temps `ordre` interruptible. Apparition à une trappe nommée `Trappe_*`, hors du champ immédiat du joueur. Plafond global de noyés.

### MOR-07 — Ordre : tenez le pont

1. **Identité :** le noyé qui barre un passage pendant que le capitaine frappe.
2. **Déclenchement :** phase 2. Un seul noyé est actif, et il est placé près d'un couloir.
3. **Comportement :** ordre « Tenez ! ». Le noyé se poste en travers d'un passage, puis Morne engage une frappe frontale (v0.2).
4. **Télégraphie :** le mot d'ordre propre à ce pattern. Le noyé croise les bras en travers du passage.
5. **Zone :** frappe frontale de type MOR-01.
6. **Conséquences :** un passage bloqué temporairement, jamais toutes les routes (v0.2).
7. **Contre-jeu :** prendre l'autre route, éliminer le noyé posté, esquiver la frappe.
8. **Variantes :** impossible avec deux noyés actifs (v0.2).
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** le noyé passe à l'état `Barrage` (volume de blocage). Avant le blocage, le directeur vérifie qu'une route de sortie existe.

### MOR-08 — Pont rompu

1. **Identité :** le pont qui cède sous un coup du capitaine.
2. **Déclenchement :** une planche fragilisée existe (MOR-03), le joueur n'est pas dessus, et le plafond de trous n'est pas atteint.
3. **Comportement :** frappe sur la planche, trois craquements, effondrement d'un rectangle (v0.2).
4. **Télégraphie :** les trois craquements, et la planche qui ploie visiblement.
5. **Zone :** rectangle.
6. **Conséquences :** trou permanent, sans couper l'arène en deux (v0.2). Tomber dans le trou fait atterrir dans la cale, avec dégâts légers et un escalier de retour. Pas de mort instantanée.
7. **Contre-jeu :** quitter le rectangle.
8. **Variantes :** plafond de deux trous.
9. **Enchaînements :** après MOR-03.
10. **Implémentation UE5 :** acteur `Planche` détruisible. Le noyau vérifie la connexité de l'arène avant d'accepter la destruction. Cale sous le pont avec un chemin de retour.

### MOR-09 — La marée monte

1. **Identité :** l'eau qui envahit le pont inférieur.
2. **Déclenchement :** phase 2. Le joueur est sur le pont inférieur depuis un moment.
3. **Comportement :** l'eau monte, une voie devient impraticable pendant un temps, Morne enchaîne un combo court (v0.2).
4. **Télégraphie :** l'eau qui monte par les dalots, l'avertissement visuel et le temps de sortie (v0.2).
5. **Zone :** zone d'eau haute. Elle ralentit fortement, sans dégâts.
6. **Conséquences :** perte d'une voie. Le joueur doit choisir l'autre niveau.
7. **Contre-jeu :** monter sur le pont supérieur par la rampe.
8. **Variantes :** la hauteur d'eau ne cache jamais les pieds ni la caméra (v0.2).
9. **Enchaînements :** combo court de Morne, puis retrait de l'eau.
10. **Implémentation UE5 :** volume d'eau qui ralentit. Route de sortie vérifiée.

### MOR-10 — Le capitaine ne coule pas

1. **Identité :** la manœuvre complète du capitaine : coup, mer, ordre.
2. **Déclenchement :** phase 2, au plus une fois par cycle de pression.
3. **Comportement :** MOR-01 ou MOR-02, puis une vague latérale, puis un ordre bref à un seul noyé. Récupération à la fin (v0.2).
4. **Télégraphie :** celle de chaque élément, dans un ordre stable.
5. **Zone :** celles des éléments.
6. **Conséquences :** jamais deux contrôles enchaînés sur le joueur (v0.2).
7. **Contre-jeu :** esquiver le coup, se placer pour la vague, interrompre l'ordre.
8. **Variantes :** si un noyé est déjà actif, l'ordre devient « Tenez ! » (MOR-07) au lieu d'un appel.
9. **Enchaînements :** fin de séquence, longue récupération.
10. **Implémentation UE5 :** séquence composée de patterns existants. Test : pas deux statuts de contrôle consécutifs sur le joueur.

## B1.4 Structure du combat

- **Phase I (100–65 %) :** MOR-01 à MOR-06. Roulis doux, un noyé au plus.
- **Transition (v0.2) :** le navire répond, la marée monte puis redescend. **PROPOSITION :** pendant la transition, la cloche sonne trois fois, comme à l'introduction.
- **Phase II (65–0 %) :** tout le kit. Roulis accentué, deux noyés au plus, jamais de vague majeure en même temps qu'un appel (v0.2).

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| L'appel | MOR-01 → MOR-06 | Interrompre l'ordre | Ordre interrompu |
| L'abordage | MOR-04 → MOR-02 | Couper le câble | Après l'estoc |
| Le bois | MOR-03 → MOR-08 | Lire les planches | Après l'effondrement |
| Le travers | Roulis → MOR-05 | Se placer en haut | Après la vague |
| La manœuvre | MOR-10 | Tout en même temps | Longue |

**Interdits :**
- MOR-05 pendant MOR-06 ;
- trois noyés ;
- un trou qui coupe l'arène en deux ;
- deux contrôles consécutifs sur le joueur.

**Conclusion (PROPOSITION v1.2) :** Morne recule jusqu'au bastingage, regarde la mer et ne tombe pas. Il s'assoit contre le mât. La cloche de quart se tait. Dans la cabine, la caisse vide marquée du cercle brisé reste sans explication. La cause de sa non-mort n'est pas révélée.

**À ARBITRER :**
- le roulis (système d'arène) ;
- la vague qui emporte aussi les noyés ;
- la chute dans la cale à la place d'une mort.
