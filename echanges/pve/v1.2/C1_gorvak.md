# LOT C — BOSS 012 : GORVAK, GOLEM-ROI DES FORGES — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix codes 012-P01 à P10 sont conservés.

**Langage de combat :** une forge vivante au cœur qui surchauffe. **Gorvak est la forge** : il se fabrique lui-même pendant le combat (plaques d'armure, rivets, ouvriers qui le réparent). Sa propre chaleur finit par le trahir.

**Frontière avec Ignaroth (005), doublon — VALIDÉ par le créateur le 8 décembre 2026, refonte appliquée :** trois patterns de Gorvak v0.2 reprenaient des mécaniques d'Ignaroth :
- P06, presse sur rail, proche de IGN-05 ;
- P07, moule qui produit un ouvrier, proche de IGN-07 ;
- P09, trois pulsations, proche de IGN-09.

Les noms et les codes sont conservés, mais leur fonctionnement est recentré.

**La règle qui les sépare :**

| | Ignaroth | Gorvak |
|---|---|---|
| Ce qu'il forge | Des objets extérieurs, dans son atelier | Son propre corps |
| Où est la chaleur | Dans l'arène | Dans son cœur |
| Ce que fait le joueur | **Refroidir** l'atelier pour se créer des ouvertures | **Pousser Gorvak à surchauffer** pour exposer son cœur |

## C1.1 Introduction (PROPOSITION v1.2)

Dans la Forge des anciens, des moules en forme de cœur sont alignés le long du mur. Gorvak est immobile au centre, comme une statue. Un ouvrier de fer vient visser une dernière plaque sur son épaule, puis se fige. Le sternum de Gorvak s'entrouvre : une lueur, le rivet noir. Il se met en marche. Le joueur comprend en silence que **ce colosse se construit**.

## C1.2 Mécanique transverse : la chaleur du cœur et l'armure rapportée (PROPOSITION v1.2, À ARBITRER)

**Chaleur du cœur :**
- **Signal :** la couleur des jointures de Gorvak, du sombre au rouge puis au blanc, et le sifflement de ses soupapes.
- **Ce qui la fait monter :** chacune de ses actions de forge (P03, P05, P08), et les coups lourds ou de feu que le joueur porte sur son sternum.
- **Au maximum :** il entre en **Surchauffe (P09)**. Il vide sa chaleur et son cœur est exposé.
- Le joueur peut donc **accélérer la surchauffe**. Ignaroth fonctionne à l'inverse.

**Armure rapportée :**
- des plaques couvrent des zones de son corps : épaules, torse, dos ;
- une zone couverte reçoit des dégâts très réduits ;
- un coup lourd ou un sort de choc fait **tomber** une plaque ;
- une plaque au sol peut être reprise par Gorvak (P04) ou ramassée par un ouvrier (P07).

**Plafonds :**
- trois plaques au plus sur lui ;
- un ouvrier actif ;
- une presse active.

Implémentation : une jauge `chaleur_coeur` bornée, avec des seuils. Des zones d'armure (`epaule_g`, `epaule_d`, `torse`, `dos`), chacune avec un état `couverte` ou `nue` et ses propres points de vie. Des acteurs `Plaque` au sol.

## C1.3 Patterns approfondis

### 012-P01 — Marteau du roi de fer

1. **Identité :** un poing-outil levé au-dessus de l'épaule et abattu.
2. **Déclenchement :** joueur à courte ou moyenne portée devant lui.
3. **Comportement :** poing levé, puis impact sur une zone compacte (v0.2).
4. **Télégraphie :** le poing levé et une fissure lumineuse qui dessine la zone (v0.2). Bruit de piston.
5. **Zone :** cercle compact.
6. **Conséquences :** dégâts élevés. Le bras reste bloqué au sol.
7. **Contre-jeu :** sortir sur le côté, puis punir le bras bloqué (v0.2). C'est la zone d'armure la plus souvent nue.
8. **Variantes :** à chaleur haute, l'impact laisse une petite flaque de métal brûlant, de courte durée.
9. **Enchaînements :** peut précéder P04 (il arrache une plaque au sol avec le même bras).
10. **Implémentation UE5 :** volume `cercle`. Sous-temps de récupération `bras_bloque`.

### 012-P02 — Balayage de lingot

1. **Identité :** l'avant-bras qui balaie en grand arc.
2. **Déclenchement :** joueur sur son flanc.
3. **Comportement :** pivot sur la jambe arrière, puis large arc (v0.2).
4. **Télégraphie :** le bassin annonce le sens (v0.2).
5. **Zone :** arc large.
6. **Conséquences :** dégâts moyens et recul.
7. **Contre-jeu :** passer derrière la hanche, ou sortir de l'arc (v0.2).
8. **Variantes :** si une plaque d'épaule est tombée, l'arc est un peu plus court, mais aussi plus rapide.
9. **Enchaînements :** peut précéder P05.
10. **Implémentation UE5 :** volume `arc`. Ses paramètres dépendent de l'état des zones d'armure.

### 012-P03 — Cœur de forge

1. **Identité :** le sternum qui s'ouvre et souffle sa chaleur devant lui.
2. **Déclenchement :** joueur en face, à portée moyenne.
3. **Comportement :** les plaques sternales s'écartent, puis une chaleur frontale avance en cône (v0.2).
4. **Télégraphie :** le sternum qui s'ouvre et une lueur croissante.
5. **Zone :** cône frontal.
6. **Conséquences :** dégâts moyens et brûlure brève. La chaleur du cœur **monte**.
7. **Contre-jeu :** se décaler sur un flanc, puis frapper le noyau après l'impulsion finale (v0.2). Les dégâts de feu portés dans le noyau ouvert font encore monter la chaleur.
8. **Variantes :** à chaleur haute, le cône est plus long.
9. **Enchaînements :** souvent juste avant une surchauffe.
10. **Implémentation UE5 :** volume `cone`. Événement `chaleur +`. Point faible du sternum ouvert pendant la récupération.

### 012-P04 — Plaque projectile

1. **Identité :** il arrache une plaque, du sol ou **de son propre corps**, et la lance.
2. **Déclenchement :** joueur à distance, avec une plaque au sol à sa portée ou sur lui.
3. **Comportement :** il arrache, aligne et lance en ligne droite (v0.2).
4. **Télégraphie :** la plaque s'aligne avec la cible avant le lancer (v0.2).
5. **Zone :** ligne.
6. **Conséquences :** dégâts élevés. La plaque plantée devient un couvert (v0.2). Si elle vient de son corps, la zone d'armure correspondante est désormais **nue**.
7. **Contre-jeu :** esquive perpendiculaire.
8. **Variantes :** en phase 3, il lance de préférence ses propres plaques. Il s'expose donc davantage.
9. **Enchaînements :** après P01.
10. **Implémentation UE5 :** projectile. Changement d'état de la zone d'armure d'origine.

### 012-P05 — Armure rapportée

1. **Identité :** il fixe une plaque sur son corps à grands coups de rivet.
2. **Déclenchement :** une zone d'armure est nue et une plaque est à sa portée.
3. **Comportement :** il saisit la plaque et la fixe. Le geste expose son dos (v0.2).
4. **Télégraphie :** la plaque soulevée vers l'épaule ou le torse, puis trois coups de rivet sonores.
5. **Zone :** aucune.
6. **Conséquences :** la zone redevient couverte. La chaleur monte.
7. **Contre-jeu :** interrompre la pose, ou frapper le dos exposé (v0.2).
8. **Variantes :** interrompu au deuxième coup de rivet, il fait tomber la plaque et chancelle.
9. **Enchaînements :** après P02.
10. **Implémentation UE5 :** trois sous-temps de rivet, interruptibles. Zone de dos nue pendant le pattern.

### 012-P06 — Presse des anciens *(fonctionnement recentré, validé le 8 décembre)*

1. **Identité :** la grande presse fixe de la forge, où Gorvak vient se recompacter. C'est une occasion pour le joueur.
2. **Déclenchement :** au moins deux zones d'armure nues.
3. **Comportement :** il marche jusqu'à la presse et se place dessous. La presse descend sur lui pour resserrer ses plaques.
4. **Télégraphie :** un voyant parcourt le levier de la presse (repris du v0.2), et Gorvak se met en position.
5. **Zone :** sous la presse uniquement.
6. **Conséquences :** si la presse descend normalement, il récupère une zone d'armure.
7. **Contre-jeu :** **frapper le levier** pendant la descente. La presse s'abat d'un coup sur Gorvak et lui inflige de gros dégâts, puis il chancelle. Un joueur qui reste sous la presse est touché.
8. **Variantes :** plus de rail. Ce pattern ne partage donc plus de mécanique avec IGN-05.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** acteur `Presse` fixe, avec le levier frappable. Événement `presse_sabotee`.

### 012-P07 — Moule actif *(fonctionnement recentré, validé le 8 décembre)*

1. **Identité :** un moule en forme de cœur s'allume et coule un ouvrier de fer. L'ouvrier ne vient pas combattre : il vient **réparer** son roi.
2. **Déclenchement :** une plaque est au sol et aucun ouvrier n'est actif.
3. **Comportement :** canalisation visible sur le moule, puis un seul ouvrier en sort (v0.2). Il ramasse une plaque au sol et marche vers Gorvak pour la riveter.
4. **Télégraphie :** le moule rougit, et un tintement de coulée.
5. **Zone :** l'ouvrier ne frappe que s'il est attaqué de face (riposte courte).
6. **Conséquences :** s'il atteint Gorvak, une zone d'armure est restaurée.
7. **Contre-jeu :** neutraliser le moule avant la fin (v0.2), détruire l'ouvrier, ou lui faire lâcher la plaque. Un seul ouvrier actif (v0.2).
8. **Variantes :** c'est la question de la quête Q030 (« avant qu'il ne forge une armée ») traduite en priorité de combat, sans rien affirmer sur la conscience des golems (garde-fou v0.2).
9. **Enchaînements :** pendant P05 ou P06.
10. **Implémentation UE5 :** acteur `Ouvrier`, avec une IA simple : prendre une plaque, puis rejoindre Gorvak. Il n'est **pas** un attaquant, ce qui le distingue des Ébauches d'Ignaroth.

### 012-P08 — Onde de masselotte

1. **Identité :** les deux poings frappent le sol, et les rivets de l'arène sautent en anneau irrégulier.
2. **Déclenchement :** joueur près de lui, en arc.
3. **Comportement :** frappe à deux poings, puis rivets successifs (v0.2).
4. **Télégraphie :** les poings levés ensemble. Chaque rivet rougit juste avant de sauter.
5. **Zone :** anneau irrégulier avec des trous.
6. **Conséquences :** dégâts moyens. La chaleur monte.
7. **Contre-jeu :** passer entre deux rivets, ou sauter l'onde (v0.2).
8. **Variantes :** le motif des trous est fixe pour chaque position de l'arène, donc apprenable.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** liste de points différés en anneau, avec des trous déclarés.

### 012-P09 — Surchauffe du noyau *(fonctionnement recentré, validé le 8 décembre)*

1. **Identité :** le colosse ne supporte plus sa chaleur. Ses soupapes sifflent, des plaques sautent, et le cœur se montre.
2. **Déclenchement :** la jauge de chaleur est au maximum (C1.2).
3. **Comportement :** trois pulsations **depuis son propre corps** (et non depuis des points de l'arène, comme IGN-09). À chaque pulsation, une jointure lâche de la vapeur dans une direction annoncée. À la troisième, le cœur est exposé (v0.2).
4. **Télégraphie :** les jointures blanchissent dans l'ordre où elles vont souffler.
5. **Zone :** trois jets de vapeur courts depuis ses jointures, dans des directions fixes. Les plaques éjectées tombent sur des points marqués.
6. **Conséquences :** dégâts moyens par jet. **Ensuite, cœur exposé et longue fenêtre de punition.** La chaleur revient à zéro.
7. **Contre-jeu :** respecter le rythme (v0.2), rester hors des axes des jointures, puis punir le noyau.
8. **Variantes :** un joueur qui a fait monter la chaleur volontairement déclenche plus de surchauffes. C'est la stratégie récompensée.
9. **Enchaînements :** suivie d'une longue récupération.
10. **Implémentation UE5 :**
    - séquence de trois sous-temps ;
    - volumes `cone` courts attachés aux os des jointures ;
    - éjection de plaques vers des points marqués ;
    - remise à zéro de la jauge.

### 012-P10 — Dernier ouvrage

1. **Identité :** marteau, plaque lancée, puis un poste de forge : son dernier geste d'artisan sur lui-même.
2. **Déclenchement :** phase 3, au plus une fois par cycle de pression.
3. **Comportement :** P01, puis P04, puis l'activation d'un poste (P05 ou P07), toujours dans cet ordre (v0.2).
4. **Télégraphie :** l'ordre stable.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** survivre à la séquence, saboter le poste, et punir le redressement final (v0.2).
8. **Variantes :** si la chaleur dépasse le seuil pendant la séquence, elle s'interrompt sur une surchauffe.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## C1.4 Structure du combat

Les phases v0.2 étaient génériques. Elles sont **précisées** sans changer leurs seuils.

- **I, le roi intact (100–70 %) :** P01, P02, P03, P04 (au sol seulement), P05, P08. Il porte trois plaques. Le joueur découvre l'armure, la chaleur, et une première surchauffe s'il frappe le sternum.
- **II, la forge s'éveille (70–35 %) :** les moules (P07) et la presse (P06) entrent en jeu. Les priorités se posent : saboter, détruire l'ouvrier, ou frapper le roi.
- **III, le cœur à nu (35–0 %) :** il lance ses propres plaques (P04) et ouvre P10. La chaleur monte plus vite, donc les surchauffes sont plus fréquentes : le combat s'accélère, mais les fenêtres aussi.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| Le bras | P01 → P04 | Punir le bras bloqué | Bras au sol |
| La réparation | P07 + P05 | Priorité ouvrier ou roi | Rivet interrompu |
| Le sabotage | P06 | Frapper le levier | Presse sur lui |
| La surchauffe | P03 → P09 | Provoquer la chaleur | Cœur exposé |

**Conclusion (PROPOSITION v1.2) :** Gorvak s'arrête, figé comme au début. Ses plaques tombent une à une. Dans son cœur ouvert, le rivet noir reste en place. Le joueur peut lire l'épitaphe du premier forgeron. Rien n'affirme que Gorvak est ce forgeron (garde-fou v0.2).

**À ARBITRER :**
- les **trois patterns recentrés** (P06, P07, P09) ;
- la chaleur du cœur, que le joueur peut faire monter ;
- les zones d'armure.
