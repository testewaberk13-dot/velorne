# DR-01 — VARKHARYS, LE DÉVOREUR DE SOLEILS

**Langage de combat :** le prédateur du ciel. Il **déplace le soleil** : en volant, il change la direction de la lumière, et donc **les ombres**. Les ombres des trois piliers d'obsidienne sont les seuls abris contre ses attaques de lumière. Elles tournent avec lui.

**Introduction (PROPOSITION v1.2) :** dans la faille solaire, le soleil est trop haut, trop blanc. Une ombre immense passe sur la terrasse : Varkharys tourne au-dessus. Il se pose sur un pilier, et l'ombre des piliers pivote. Il fixe le joueur, la gorge rougeoyante, sans le reconnaître. On voit sa folie : il gratte la pierre, toujours au même endroit.

## Mécanique signature : le soleil captif (PROPOSITION v1.2, À ARBITRER)

- **La lumière :** sa position dans le ciel fixe la direction de la lumière. Les ombres des piliers et des alcôves s'allongent du côté opposé.
- **Les attaques de lumière** (P01, P04, P07, P09) **ne touchent pas dans les ombres.**
- **Les ombres bougent :** quand il change de position (P02, P05), elles pivotent. L'animation de vol annonce leur nouvelle direction : l'ombre glisse lentement, jamais d'un coup.
- **Sol brûlant** (document des dragons, phase 2) : les rayons laissent des bandes brûlantes temporaires. Elles ne sont jamais dans une ombre.

Implémentation : une source de lumière directionnelle liée à la position du dragon. Les volumes d'ombre sont calculés par projection des piliers dans le noyau. Les attaques de lumière excluent ces volumes.

## Patterns

### DR-01-P01 — Souffle solaire
1. **Identité :** un éventail de feu solaire, la gorge qui s'illumine de l'arrière vers l'avant.
2. **Déclenchement :** joueur hors d'une ombre, dans l'axe de la tête.
3. **Comportement :** illumination, puis un éventail dont l'angle est fixé au départ (v0.2).
4. **Télégraphie :** la gorge qui s'allume progressivement, et une annonce rouge au sol.
5. **Zone :** éventail.
6. **Conséquences :** dégâts très élevés.
7. **Contre-jeu :** sortir de l'éventail ou rejoindre une ombre (v0.2), puis punir la tête.
8. **Variantes :** en phase II, il laisse une bande de sol brûlant au centre de l'éventail.
9. **Enchaînements :** premier temps de P10.
10. **Implémentation UE5 :** volume `cone`, avec exclusion des ombres.

### DR-01-P02 — Plongée du zénith
1. **Identité :** il quitte le cadre, son ombre se resserre, puis il pique.
2. **Déclenchement :** joueur à découvert depuis un moment.
3. **Comportement :** il sort du cadre. Son ombre se resserre et marque une ligne de piqué (v0.2).
4. **Télégraphie :** l'ombre qui se resserre. Annonce bleue.
5. **Zone :** ligne de piqué.
6. **Conséquences :** dégâts très élevés. **Les ombres des piliers pivotent** selon son point d'arrivée.
7. **Contre-jeu :** esquive perpendiculaire, puis punir son arrêt au sol (v0.2).
8. **Variantes :** en phase III, c'est le piqué « sur la position annoncée » du document des dragons. L'annonce reste la règle commune.
9. **Enchaînements :** deuxième temps de P10.
10. **Implémentation UE5 :** trajectoire figée au départ du piqué. Mise à jour de la direction du soleil.

### DR-01-P03 — Ailes de fournaise
1. **Identité :** un battement d'ailes et deux arcs de chaleur latéraux.
2. **Déclenchement :** joueur sur ses flancs.
3. **Comportement :** les membranes se tendent, puis deux arcs latéraux (v0.2).
4. **Télégraphie :** membranes tendues. Annonce jaune (parable).
5. **Zone :** deux arcs.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** passer sous l'aile pendant la préparation, se couvrir, ou parer (v0.2).
8. **Variantes :** ce n'est pas une attaque de lumière : les ombres ne protègent pas. C'est la leçon « pas d'abri universel ».
9. **Enchaînements :** répond à un joueur qui reste collé à lui.
10. **Implémentation UE5 :** deux volumes `arc`, sans exclusion des ombres.

### DR-01-P04 — Éclipse ardente
1. **Identité :** la lumière baisse, et trois foyers s'allument en cercles.
2. **Déclenchement :** phase II, milieu de cycle.
3. **Comportement :** trois foyers successifs (v0.2).
4. **Télégraphie :** des cercles lumineux, toujours visibles (v0.2).
5. **Zone :** trois cercles.
6. **Conséquences :** dégâts très élevés.
7. **Contre-jeu :** suivre la route sûre entre les foyers (v0.2).
8. **Variantes :** le **Zénith** du document des dragons (trois ombres près du héros, le reste brûle) est proposé comme **forme inversée** de ce pattern en phase III : les foyers couvrent tout, et seules trois ombres sont sûres. L'abri reste atteignable à pied.
9. **Enchaînements :** troisième temps de P10.
10. **Implémentation UE5 :** volumes `point_differe`. La variante inversée exclut trois volumes d'ombre placés près du joueur, toujours à une distance atteignable.

### DR-01-P05 — Griffe du levant
1. **Identité :** un passage en vol bas, griffes tendues, du côté de l'aile basse.
2. **Déclenchement :** joueur au centre de la terrasse.
3. **Comportement :** traversée en vol bas, frappe du côté de l'aile abaissée (v0.2).
4. **Télégraphie :** l'aile abaissée. Annonce jaune.
5. **Zone :** bande latérale.
6. **Conséquences :** dégâts élevés. Les ombres pivotent.
7. **Contre-jeu :** aller vers l'aile haute, ou parer, puis punir le passage au sol (v0.2).
8. **Variantes :** ce sont les griffes parables du document des dragons.
9. **Enchaînements :** précède P01.
10. **Implémentation UE5 :** trajectoire de vol bas figée. Volume `capsule` latéral.

### DR-01-P06 — Pluie de braises
1. **Identité :** il secoue ses écailles et les braises tombent.
2. **Déclenchement :** joueur immobile.
3. **Comportement :** projection de braises sur des zones fixes marquées par des étincelles (v0.2).
4. **Télégraphie :** les étincelles.
5. **Zone :** des points.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** garder une route entre les impacts. Les braises ne poursuivent pas (v0.2).
8. **Variantes :** les zones sont placées autour de la position du joueur au moment de l'annonce (document des dragons), jamais pendant la chute.
9. **Enchaînements :** pendant une respiration.
10. **Implémentation UE5 :** volumes `point_differe`.

### DR-01-P07 — Rayon du zénith
1. **Identité :** un rayon vertical qui balaie un secteur limité.
2. **Déclenchement :** joueur dans le secteur.
3. **Comportement :** concentration, puis rayon (v0.2).
4. **Télégraphie :** le secteur indiqué au sol.
5. **Zone :** secteur balayé.
6. **Conséquences :** dégâts très élevés. Laisse du sol brûlant en phase II.
7. **Contre-jeu :** sortir du secteur, ou utiliser un pilier (v0.2). La tête est exposée.
8. **Variantes :** le balayage est déclaré (`suivi_actif_declare`), avec une vitesse angulaire fixe et visible.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** volume `ligne` en rotation déclarée, exclusion des ombres.

### DR-01-P08 — Cercle de chaleur
1. **Identité :** il tourne autour de l'arène et dessine un anneau de chaleur.
2. **Déclenchement :** phase II.
3. **Comportement :** vol circulaire, puis anneau thermique avec une brèche stable face au vent (v0.2).
4. **Télégraphie :** les particules montrent la brèche.
5. **Zone :** anneau.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** franchir la brèche (v0.2).
8. **Variantes :** la brèche reste stable. Chez Tharz'ul, l'anneau est différencié (voir D0.4).
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** volume `anneau` avec une brèche.

### DR-01-P09 — Cœur solaire
1. **Identité :** les plaques sternales s'écartent, une impulsion de lumière, puis le noyau.
2. **Déclenchement :** après P10, ou après un piqué raté.
3. **Comportement :** les plaques s'écartent, l'impulsion part, le noyau est exposé (v0.2).
4. **Télégraphie :** un halo croissant.
5. **Zone :** impulsion radiale de **lumière**.
6. **Conséquences :** dégâts très élevés hors ombre.
7. **Contre-jeu :** **se mettre dans une ombre** pendant l'impulsion, puis attaquer à l'extinction du halo (v0.2).
8. **Variantes :** voir D0.4. Sa réponse propre est l'ombre.
9. **Enchaînements :** grande fenêtre de punition.
10. **Implémentation UE5 :** volume `cercle` large, exclusion des ombres, puis point faible exposé.

### DR-01-P10 — Dernier zénith
1. **Identité :** souffle, piqué, éclipse.
2. **Déclenchement :** phase III.
3. **Comportement :** P01, P02, puis P04, dans cet ordre (v0.2).
4. **Télégraphie :** l'ordre fixe.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** garder une alcôve, puis punir après le troisième (v0.2).
8. **Variantes :** il se termine par un **moment de lucidité** (D0.3).
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## Structure

- **I (100–66 %) :** P01, P02, P03, P05, P06. Le joueur apprend que l'ombre protège.
- **II (66–33 %) :** P04, P07, P08, sol brûlant. Les ombres et le sol brûlant forment des itinéraires.
- **III (33–0 %) :** P09, P10, Zénith inversé, et des moments de lucidité.

**Fin (canon) :** il se pose et la lueur de ses yeux change. Il se retire et remercie (texte à écrire par la narration). **Conséquence :** moins de cendres à Cendrefeu (document des dragons).

**À ARBITRER :**
- le soleil captif (ombres mobiles) ;
- le Zénith comme forme inversée de P04.
