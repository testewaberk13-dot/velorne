# LOT C — BOSS 020 : PYRRHOS, CŒUR DE MAGMA — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix codes 020-P01 à P10 sont conservés.

**Doublon de nom — VALIDÉ par le créateur le 8 décembre 2026, refonte appliquée :** 020-P10 s'appelle « Le cœur en fusion », exactement comme IGN-09 d'Ignaroth. Nouveau nom : **« La dernière systole »**. Le code est conservé.

**Langage de combat :** un **tempo** et un **flux**.
- **Le tempo :** le cœur de Pyrrhos bat, et toute la caldeira bat avec lui. Les coulées, les geysers et les ondes partent sur ses battements.
- **Le flux :** la lave suit des chenaux, que le joueur peut détourner avec les vannes.

**Frontière avec les deux autres boss du feu :**

| Boss | Ce qui le définit | Ce que fait le joueur |
|---|---|---|
| Ignaroth | Un artisan et la pression de son atelier | Il refroidit |
| Gorvak | Une forge vivante | Il le pousse à surchauffer |
| **Pyrrhos** | Un rythme et des routes de lave | Il **se cale sur le tempo** et **détourne le flux** |

## C6.1 Introduction (PROPOSITION v1.2)

Dans la caldeira, un battement sourd, régulier. À chaque battement, les quatre chenaux de lave avancent d'un cran. Pyrrhos émerge du bassin central comme une masse d'obsidienne fissurée. Son cœur bat au même rythme que la caldeira. Le joueur est sur un îlot : il voit la lave avancer, battement par battement, puis s'arrêter devant une vanne fermée. En silence, il a appris le tempo et le flux.

## C6.2 Mécanique transverse : le tempo et les vannes (PROPOSITION v1.2, À ARBITRER)

**Le tempo :**
- le cœur bat selon un rythme **fixe pour chaque phase** : lent en phase I, moyen en II, rapide en III ;
- toutes les menaces d'arène tombent **sur les battements** : coulées, geysers, onde P01 ;
- une option d'accessibilité fait battre la bordure de l'écran et vibrer la manette en rythme ;
- conséquence : le joueur peut **compter**. Entre deux battements, il n'y a jamais de nouvelle menace d'arène. C'est le temps sûr pour agir.

**Les vannes** (elles existent en v0.2) :
- quatre vannes, chacune ferme ou ouvre un chenal vers un bassin ;
- le joueur les actionne d'une attaque ;
- ouvrir une vanne près de Pyrrhos peut **l'inonder lui-même**. Sa croûte se ramollit, ce qui accélère P08 ;
- **plafond :** au moins deux vannes restent ouvrables à tout moment. L'élémentaire (P06) ne les verrouille jamais toutes (v0.2).

Implémentation : une horloge d'arène `battement`, avec une période par phase. Tous les patterns d'arène sont planifiés sur cette horloge. Des acteurs `Vanne` avec un état et un chenal associé. Un statut `croute_ramollie` sur le boss.

**Note anti-doublon :** la cloche de Grisebrume est un **motif de trois battements par attaque**. Le cœur de Pyrrhos est **l'horloge de toute l'arène**.

## C6.3 Patterns approfondis

### 020-P01 — Battement du cœur

1. **Identité :** une pulsation thermique sur le battement. La suivante est plus large si le joueur reste près.
2. **Déclenchement :** joueur proche de Pyrrhos sur un battement.
3. **Comportement :** onde thermique, puis une seconde plus large si le joueur reste (v0.2).
4. **Télégraphie :** le cœur gonfle et sa lueur monte juste avant le battement.
5. **Zone :** cercle, puis cercle plus large.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sortir avant le second battement, ou se placer derrière un relief (v0.2).
8. **Variantes :** le second cercle n'existe que si le joueur reste dans le premier rayon.
9. **Enchaînements :** sur le tempo.
10. **Implémentation UE5 :** volume `cercle` planifié sur l'horloge.

### 020-P02 — Coulée détournée

1. **Identité :** il frappe un chenal, et la lave part dans une rigole.
2. **Déclenchement :** joueur près d'une rigole.
3. **Comportement :** frappe du chenal, la rigole rougit, puis la coulée avance (v0.2), d'un cran par battement.
4. **Télégraphie :** la rigole qui rougit (v0.2).
5. **Zone :** la rigole.
6. **Conséquences :** dégâts élevés au contact. La zone reste chaude un moment.
7. **Contre-jeu :** quitter la rigole, ou **fermer la vanne** en amont pour arrêter la coulée.
8. **Variantes :** si une vanne est ouverte vers lui, la coulée revient vers Pyrrhos.
9. **Enchaînements :** deuxième élément de P10.
10. **Implémentation UE5 :** la coulée avance par crans sur l'horloge. Elle s'arrête à une vanne fermée.

### 020-P03 — Morsure d'obsidienne

1. **Identité :** il se replie, puis projette sa mâchoire en avant en arrachant une plaque de sol.
2. **Déclenchement :** joueur devant lui, à moyenne portée.
3. **Comportement :** repli, puis projection (v0.2).
4. **Télégraphie :** le repli de la tête.
5. **Zone :** ligne devant lui.
6. **Conséquences :** dégâts élevés. Si elle rate, la mâchoire reste bloquée et la tête est exposée (v0.2).
7. **Contre-jeu :** esquiver latéralement, puis frapper la tête.
8. **Variantes :** la plaque arrachée laisse un trou de lave temporaire.
9. **Enchaînements :** hors du tempo. C'est sa seule attaque qui ne tombe pas sur un battement, et elle est donc plus lisible par le corps.
10. **Implémentation UE5 :** volume `ligne`. État `machoire_bloquee`.

### 020-P04 — Croûte protectrice

1. **Identité :** une plaque d'obsidienne recouvre une partie de son corps.
2. **Déclenchement :** après avoir subi des dégâts importants.
3. **Comportement :** la croûte se forme et réduit les dégâts. Elle se fissure sous les impacts lourds ou après deux battements (v0.2).
4. **Télégraphie :** la lave qui durcit sur la zone, en noircissant.
5. **Zone :** aucune.
6. **Conséquences :** les dégâts sont réduits sur cette zone.
7. **Contre-jeu :** coups lourds, ou inonder Pyrrhos par une vanne (C6.2).
8. **Variantes :** une croûte ramollie se fissure en un seul battement.
9. **Enchaînements :** souvent suivi de P07.
10. **Implémentation UE5 :** zone d'armure temporaire.

### 020-P05 — Salamandre de fournaise

1. **Identité :** une salamandre sort d'un bassin et crache une nappe en ligne.
2. **Déclenchement :** phase 2, aucune salamandre active.
3. **Comportement :** sortie du bassin, puis nappe en ligne droite (v0.2).
4. **Télégraphie :** des bulles dans le bassin, puis la tête qui sort.
5. **Zone :** ligne.
6. **Conséquences :** dégâts moyens. Une seule salamandre (v0.2).
7. **Contre-jeu :** sortir de la ligne. **PROPOSITION :** fermer la vanne de son bassin la fait replonger.
8. **Variantes :** elle crache sur le battement.
9. **Enchaînements :** pendant une respiration du boss.
10. **Implémentation UE5 :** renfort lié à un bassin. Sa vanne contrôle sa présence.

### 020-P06 — Élémentaire incandescent

1. **Identité :** un élémentaire tente de verrouiller une vanne.
2. **Déclenchement :** phase 2, le joueur vient d'utiliser une vanne.
3. **Comportement :** canalisation lente sur une vanne (v0.2).
4. **Télégraphie :** l'élémentaire collé à la vanne, et la vanne qui rougit.
5. **Zone :** aura de chaleur autour de lui.
6. **Conséquences :** si la canalisation aboutit, la vanne est verrouillée pendant un moment. Il ne verrouille jamais toutes les vannes (v0.2).
7. **Contre-jeu :** l'interrompre, ou l'éliminer.
8. **Variantes :** il cible la vanne la plus utile au joueur, c'est-à-dire celle qui inonde Pyrrhos.
9. **Enchaînements :** il précède P02.
10. **Implémentation UE5 :** IA simple. Vérification qu'au moins deux vannes restent libres.

### 020-P07 — Anneau de scories

1. **Identité :** il gratte le sol, et un anneau de scories s'étend, coupé par les îlots.
2. **Déclenchement :** joueur à mi-distance.
3. **Comportement :** grattement, puis anneau en expansion (v0.2).
4. **Télégraphie :** le grattement.
5. **Zone :** anneau, interrompu par les îlots (v0.2).
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sauter, ou se placer derrière un îlot (v0.2).
8. **Variantes :** il part sur le battement.
9. **Enchaînements :** après P04.
10. **Implémentation UE5 :** volume `anneau`. Les îlots créent des ombres d'occlusion.

### 020-P08 — Fissure du noyau

1. **Identité :** la croûte de la poitrine se fend, et le cœur se montre pendant une durée fixe.
2. **Déclenchement :** après une croûte brisée, une inondation par vanne, ou en fin de P10.
3. **Comportement :** fissure thoracique, puis cœur révélé pendant une durée fixe (v0.2).
4. **Télégraphie :** une lueur dans les fissures.
5. **Zone :** aucune.
6. **Conséquences :** dégâts accrus sur le cœur.
7. **Contre-jeu :** frapper avant la fermeture (v0.2).
8. **Variantes :** pendant l'exposition, **le tempo ralentit**. Il n'y a donc pas de menace d'arène pendant la fenêtre.
9. **Enchaînements :** suivi d'une respiration.
10. **Implémentation UE5 :** point faible exposé pendant une durée fixe. L'horloge est ralentie.

### 020-P09 — Éruption de la fournaise

1. **Identité :** les parois s'illuminent en séquence, puis trois geysers jaillissent.
2. **Déclenchement :** phase 3, au plus une fois par cycle de pression.
3. **Comportement :** illumination, puis trois geysers dans des zones marquées (v0.2), sur trois battements consécutifs.
4. **Télégraphie :** les zones marquées s'allument dans l'ordre.
5. **Zone :** trois cercles successifs.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** compter les battements, ou utiliser les îlots (v0.2).
8. **Variantes :** **PROPOSITION :** une vanne ouverte vers une zone marquée **noie** le geyser, qui est annulé.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** trois volumes planifiés sur l'horloge. Annulation si le bassin est inondé.

### 020-P10 — La dernière systole *(nom proposé ; v0.2 : Le cœur en fusion)*

1. **Identité :** battements, coulées, puis la fissure du noyau, et une pulsation longue pour finir.
2. **Déclenchement :** phase 3.
3. **Comportement :** battements, coulées, fissure du noyau, puis la pulsation longue (v0.2).
4. **Télégraphie :** le tempo s'accélère, puis s'arrête net avant la pulsation longue.
5. **Zone :** celles des éléments, puis un grand cercle.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** compter, détourner, puis frapper le noyau exposé.
8. **Variantes :** l'arrêt du tempo est le signal de la pulsation longue.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## C6.4 Structure du combat (phases v0.2 précisées)

- **I, le cœur lent (100–70 %) :** P01 à P04, P07, tempo lent. Le joueur apprend à compter et à utiliser les vannes.
- **II, la caldeira s'agite (70–35 %) :** P05, P06, P08. Tempo moyen. Les renforts contestent les vannes.
- **III, la dernière systole (35–0 %) :** P09 et P10. Tempo rapide, mais toujours régulier.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| La coulée | P02 + vanne | Couper le flux | Coulée arrêtée |
| La croûte | P04 + inondation | Ramollir | Fissure |
| La mâchoire | P03 | Lire le corps hors tempo | Mâchoire bloquée |
| L'éruption | P09 + vanne | Noyer un geyser | Après le troisième geyser |
| La systole | P10 | Tout | Noyau |

**Conclusion (PROPOSITION v1.2) :** le tempo ralentit, battement par battement, puis s'arrête. Pyrrhos s'affaisse dans le bassin central. Dans le magma figé, le sceau noir reste incrusté. La couronne fendue de la Fournaise endormie n'est pas reliée à celle de Brumeval.

**À ARBITRER :**
- le nom de P10 ;
- l'horloge d'arène ;
- l'inondation de Pyrrhos par une vanne ;
- le geyser noyé.
