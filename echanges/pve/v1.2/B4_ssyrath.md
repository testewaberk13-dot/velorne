# LOT B — BOSS 010 : SSYRATH, REINE-SERPENT — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix patterns SSY-01 à SSY-10 sont conservés.

**Langage de combat :** son corps est **à la fois l'arme et l'arène**. Sa longueur dessine des murs mouvants, ses anneaux ferment des zones, et elle disparaît dans le couvert pour changer d'angle.

**Ce qui la distingue :**
- **Kragh** vise où le joueur va. **Ssyrath** ne prédit rien : elle **occupe l'espace** avec son corps ;
- Malvorak lit les habitudes, ce qu'elle ne fait pas (v0.2).

## B4.1 Introduction (PROPOSITION v1.2)

Un tintement étouffé de clochette dans la clairière des racines, puis plus rien. Le joueur avance. Des feuilles bougent en ligne autour de lui, sur tout le tour de la clairière : elle l'entoure déjà. La tête sort du couvert face à lui, se dresse et siffle. Le corps reste un instant enroulé sur le pourtour, puis se retire. Le joueur voit avant le premier coup **la longueur de la reine**.

## B4.2 Mécanique transverse : le corps posé (PROPOSITION v1.2, À ARBITRER)

Quand Ssyrath se déplace, son corps reste **au sol sur le chemin parcouru** pendant un moment, comme un mur bas et mouvant.

- **Ce que fait le corps posé :** il bloque le passage, mais se franchit d'un **saut**. Il ne fait pas de dégâts au contact, sauf pendant un anneau de constriction (SSY-05).
- **Lisibilité :** les motifs de peau orientent toujours vers la tête (v0.2), donc le joueur sait de quel côté elle va frapper.
- **Frapper le corps :** possible, avec des dégâts réduits. Frapper la tête donne les dégâts complets, ce qui récompense le placement.
- **Couvert :** dans la végétation (SSY-08), le corps posé est visible par les feuilles écrasées.

Implémentation : une chaîne de segments (spline) qui suit la tête avec un retard, et des collisions basses franchissables par saut. Les points faibles sont sur la tête : multiplicateur tête, réduction sur le corps.

## B4.3 Patterns approfondis

### SSY-01 — Morsure éclair

1. **Identité :** le cou qui se rétracte et la tête qui frappe.
2. **Déclenchement :** joueur à portée du cou, devant la tête.
3. **Comportement :** retrait, puis frappe en ligne courte (v0.2).
4. **Télégraphie :** le cou en S qui se resserre. Sifflement aigu.
5. **Zone :** ligne courte, verrouillée au départ (v0.2).
6. **Conséquences :** dégâts moyens et un poison très court.
7. **Contre-jeu :** esquive latérale, parade, interruption à distance (v0.2). La tête basse en récupération est la cible idéale.
8. **Variantes :** depuis le couvert, elle sort par une ligne de feuilles visible.
9. **Enchaînements :** peut précéder SSY-03.
10. **Implémentation UE5 :** volume `ligne` sur l'os `Head`.

### SSY-02 — Regard de la reine *(nouveau ; remplace « Double morsure », qui doublait ZAH-02)*

**DÉCISION DU CRÉATEUR, 8 décembre 2026 :** mécanique en double remplacée par une création nouvelle. L'ancien texte reste dans la partie II, pour l'historique.

1. **Identité :** la reine se dresse, fixe le joueur, et ses yeux se mettent à luire. Il ne faut pas soutenir son regard.
2. **Déclenchement :** joueur face à sa tête, à moyenne portée, depuis un moment.
3. **Comportement :** elle se dresse et ouvre le capuchon. Ses yeux luisent en trois pulsations, puis un éclair de regard part au troisième temps.
4. **Télégraphie :** le capuchon qui s'ouvre, des yeux qui pulsent et un sifflement modulé. Une icône d'œil s'affiche en option d'accessibilité.
5. **Zone :** aucune zone au sol. Elle touche le joueur qui **fait face** à sa tête (angle de caméra et du personnage) au troisième temps, avec une ligne de vue dégagée.
6. **Conséquences :** un ralentissement bref et une vision voilée. Ni immobilisation, ni dégâts directs.
7. **Contre-jeu :** se retourner ou détourner la caméra au troisième temps, briser la ligne de vue derrière une racine, ou frapper sa tête pendant les pulsations (cela interrompt le regard).
8. **Variantes :** depuis le couvert (SSY-08), seuls les yeux sont visibles, et le pattern reste identique.
9. **Enchaînements :** elle peut précéder SSY-04 : le joueur qui a détourné le regard doit vite retrouver l'ombre au sol.
10. **Implémentation UE5 :** test au troisième temps (orientation du personnage et de la caméra par rapport à la tête, ligne de vue). Statut `voile_ralenti`. **Aucun autre boss** n'utilise l'orientation du regard.

### SSY-03 — Balayage de queue

1. **Identité :** la queue qui fauche large.
2. **Déclenchement :** joueur derrière ou sur le côté du corps.
3. **Comportement :** la queue se lève et balaie (v0.2).
4. **Télégraphie :** écailles dressées (v0.2), et la queue qui se tend.
5. **Zone :** arc large et bas.
6. **Conséquences :** dégâts moyens et forte poussée.
7. **Contre-jeu :** passer près de la tête (zone sûre), sauter, esquiver.
8. **Variantes :** la queue laisse un corps posé au bout du balayage.
9. **Enchaînements :** ouverture de SSY-10.
10. **Implémentation UE5 :** volume `arc` sur la chaîne d'os `Tail`.

### SSY-04 — Frappe verticale

1. **Identité :** la reine se dresse de toute sa hauteur et plonge.
2. **Déclenchement :** joueur à portée moyenne, immobile ou qui soigne.
3. **Comportement :** redressement, puis plongeon sur une zone circulaire (v0.2).
4. **Télégraphie :** l'ombre et la poussière (v0.2). Elle se dresse **plus haut que la caméra**, et la caméra recule automatiquement pour garder la tête visible.
5. **Zone :** cercle d'impact.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir de l'ombre, puis punir la tête au sol (récupération importante, v0.2).
8. **Variantes :** en phase 2, elle peut finir en enroulement court sur place, sans dégâts, simple obstacle.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** volume `cercle`. Ajustement de la caméra par l'événement `Telegraph_Start` (bras de caméra allongé).

### SSY-05 — Anneau de constriction

1. **Identité :** le corps qui s'enroule autour d'un secteur et se resserre.
2. **Déclenchement :** joueur dans une zone dégagée assez grande pour l'anneau.
3. **Comportement :** enroulement, délai, puis resserrement (v0.2).
4. **Télégraphie :** la zone de fermeture au sol (v0.2). Le corps forme l'anneau **avant** de se resserrer, et la tête marque l'ouverture.
5. **Zone :** l'anneau qui se referme. Une ouverture est maintenue (v0.2).
6. **Conséquences :** dégâts élevés en cas de serrage. Jamais d'immobilisation automatique (v0.2).
7. **Contre-jeu :** sortir par l'ouverture, ou **sauter par-dessus le corps** avant le serrage (B4.2).
8. **Variantes :** en phase 2, l'ouverture est près de la tête : plus risquée, mais elle mène directement à une fenêtre sur la tête.
9. **Enchaînements :** une seule mécanique de terrain à la fois (v0.2).
10. **Implémentation UE5 :** la spline du corps forme un cercle, avec un volume `anneau` qui se resserre. La route de sortie est garantie par l'ouverture et le saut.

### SSY-06 — Jet de venin

1. **Identité :** la gorge qui gonfle et le jet.
2. **Déclenchement :** joueur à distance.
3. **Comportement :** jet en ligne ou en cône étroit, qui laisse une flaque temporaire (v0.2).
4. **Télégraphie :** gorge gonflée, crocs brillants (v0.2).
5. **Zone :** ligne ou cône, puis une flaque.
6. **Conséquences :** poison court.
7. **Contre-jeu :** esquiver, et casser la ligne en se plaçant derrière une racine (v0.2).
8. **Variantes :** les flaques ne ferment jamais l'arène (v0.2).
9. **Enchaînements :** l'une des branches de SSY-10.
10. **Implémentation UE5 :** projectile qui pose une flaque. La flaque compte dans le plafond de zones.

### SSY-07 — Éventail toxique

1. **Identité :** trois jets sur des angles fixes.
2. **Déclenchement :** joueur en face, à distance moyenne.
3. **Comportement :** trois jets successifs (v0.2).
4. **Télégraphie :** l'orientation de la tête annonce l'ordre (v0.2).
5. **Zone :** trois lignes, avec une zone sûre entre deux (v0.2).
6. **Conséquences :** poison court.
7. **Contre-jeu :** rester dans la zone sûre, ou interrompre la préparation.
8. **Variantes :** les jets ne laissent pas de flaque, pour éviter de surcharger les zones avec SSY-06.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** trois volumes `ligne`. Angles fixes dans le JSON.

### SSY-08 — Retrait sous les feuilles

1. **Identité :** la reine disparaît dans le couvert et revient d'un autre angle.
2. **Déclenchement :** phase 2, ou après une grosse fenêtre de punition subie.
3. **Comportement :** retrait dans la végétation, puis changement d'angle (v0.2).
4. **Télégraphie :** bruissement directionnel, ligne de feuilles et reflet des yeux (v0.2).
5. **Zone :** l'embuscade part d'un point visible (v0.2).
6. **Conséquences :** celles de l'attaque d'embuscade (SSY-01 ou SSY-04).
7. **Contre-jeu :** suivre la ligne de feuilles et se tourner vers le reflet des yeux.
8. **Variantes :** le corps posé reste visible au sol par les feuilles écrasées (B4.2).
9. **Enchaînements :** milieu de SSY-10.
10. **Implémentation UE5 :** état `Couvert`, déplacement sur le pourtour. Ligne de feuilles rendue à partir de la spline.

### SSY-09 — Marquage territorial

1. **Identité :** la reine frappe le sol, et les racines de son territoire se dressent.
2. **Déclenchement :** joueur qui reste dans une partie de la clairière.
3. **Comportement :** frappe au sol, zone de racines selon une forme prédéfinie, puis elles se rétractent (v0.2).
4. **Télégraphie :** le sol se soulève selon la forme, jamais sous le joueur (v0.2).
5. **Zone :** forme prédéfinie.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sortir de la forme.
8. **Variantes :** **PROPOSITION :** les racines bloquent aussi son propre corps. Le joueur peut se placer pour qu'elles gênent l'anneau.
9. **Enchaînements :** pas en même temps que SSY-05.
10. **Implémentation UE5 :** formes dans le JSON. Collision qui affecte la spline du corps.

### SSY-10 — La reine défend son territoire

1. **Identité :** le balayage, le retrait, puis l'anneau ou le venin.
2. **Déclenchement :** phase 2, au plus une fois par cycle de pression.
3. **Comportement :** SSY-03, puis SSY-08 annoncé, puis SSY-05 ou SSY-06. Repos visible à la fin (v0.2).
4. **Télégraphie :** la branche est choisie au retour du couvert : la tête dressée annonce l'anneau, la gorge gonflée annonce le venin.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** enchaîner les lectures, puis punir le repos.
8. **Variantes :** une seule mécanique de terrain active à la fois (v0.2).
9. **Enchaînements :** fin, avec un repos long.
10. **Implémentation UE5 :** séquence composée, avec une branche annoncée.

## B4.4 Structure du combat

- **Phase I, la prédatrice (100–60 %) :** SSY-01 à SSY-07 (v0.2).
- **Transition, la clochette étouffée (v0.2) :** le tintement est entendu, elle se retire et revient d'un autre côté.
- **Phase II, la reine du couvert (60–0 %) :** SSY-08 à SSY-10.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| La riposte | SSY-01 → SSY-03 | Ne pas rester sur le côté | Tête basse |
| Le regard | SSY-02 | Détourner les yeux | Tête frappée pendant les pulsations |
| Le piège | SSY-05 | Sauter le corps | Tête près de l'ouverture |
| Le couvert | SSY-08 → embuscade | Suivre les feuilles | Après l'embuscade |
| Le territoire | SSY-10 | Lire la branche | Repos final |

**Conclusion (PROPOSITION v1.2) :** Ssyrath se love une dernière fois et pose la tête au centre de ses anneaux. La clochette bouchée à la cire noire roule hors des écailles. Aucune explication du lien avec l'idole ni avec les Gardiens du Vivant.

**À ARBITRER :**
- le corps posé ;
- les dégâts réduits sur le corps ;
- les racines qui gênent son propre anneau.
