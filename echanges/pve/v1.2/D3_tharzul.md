# DR-03 — THARZ'UL, LE BRISEUR DES CIEUX

**Graphie — DÉCIDÉ (créateur, 8 décembre 2026, carte blanche) : :** le nom s'écrit **Tharz'ul**, avec l'apostrophe. Les fiches v0.2 de la partie II écrivent encore « Tharzul » : c'est l'ancienne graphie, conservée pour l'historique. Le code DR-03 est conservé.

**Langage de combat :** la **mémoire de la foudre**. Là où la foudre est tombée, elle laisse un paratonnerre, qui protège pendant un temps. Le joueur qui reste immobile attire la foudre. Tharz'ul ne vise jamais là où le joueur va (prédiction réservée à Kragh), ni là où il était (positions passées réservées à l'Oracle enfoui, ORA-04). Il frappe **là où le joueur reste**, et autour de lui.

**Introduction (PROPOSITION v1.2) :** sur l'île noire au-dessus des nuages, le vent d'Aether hurle. La tempête qui coupe les routes aériennes (Bible 16.24), c'est lui. Un éclair frappe un pont naturel et y laisse une tige lumineuse qui grésille : un paratonnerre. Tharz'ul sort des nuages, se pose sur un piton et rugit vers le ciel, encore et encore, sans raison visible. Sa folie.

## Mécanique signature : paratonnerres et charge statique (document des dragons, développé en v1.2, À ARBITRER)

- **Paratonnerres :** chaque foudre tombée laisse un paratonnerre temporaire (14 s dans le document des dragons, valeur à régler). Il est visible et grésille. Près de lui, le joueur est protégé du **Jugement** (P06 variante). Attention : le **Cœur d'orage** (P09) vise justement le paratonnerre le plus proche du joueur.
- **Charge statique :** un joueur immobile plus de 2 s (valeur du document des dragons, à régler) se charge. Des étincelles montent sur son personnage, puis un éclair annoncé tombe sur lui.
- **Conséquence :** le joueur doit **bouger, mais pas n'importe où**. Il se déplace d'un paratonnerre à l'autre, en évitant les marques de foudre encore actives.
- **Le vent tournant** (phase 3 du document des dragons) pousse le joueur, toujours moins fort que la marche, et jamais dans le vide (v0.2).

Implémentation : des acteurs `Paratonnerre` avec une durée de vie et un rayon de protection. Une jauge `charge_statique` du joueur, qui monte à l'arrêt et redescend en mouvement.

## Patterns

### DR-03-P01 — Foudre de poursuite
1. **Identité :** trois marques au sol autour du joueur, frappées dans l'ordre.
2. **Déclenchement :** joueur en mouvement.
3. **Comportement :** trois marques sont posées autour de la position du joueur au moment de l'annonce, puis frappées dans l'ordre (v0.2 : les marques restent jusqu'à l'impact).
4. **Télégraphie :** les marques au sol. Annonce bleue.
5. **Zone :** trois cercles.
6. **Conséquences :** dégâts élevés. Chaque impact laisse un paratonnerre.
7. **Contre-jeu :** continuer en courbe, sans revenir sur une marque (v0.2).
8. **Variantes :** il remplace l'idée d'éclairs « qui visent là où le héros va », réservée à Kragh (D0.4). Les impacts laissent trois paratonnerres : le joueur sait où il sera protégé ensuite.
9. **Enchaînements :** premier temps de P10.
10. **Implémentation UE5 :** trois volumes `point_differe` posés à l'annonce, sans prédiction ni historique.

### DR-03-P02 — Nuée basse *(nouveau ; remplace « Rafale de rupture », qui doublait le couloir de vent de Skald)*

**DÉCISION DU CRÉATEUR, 8 décembre 2026 :** mécanique en double remplacée par une création nouvelle. L'ancien texte reste dans la partie II, pour l'historique.

1. **Identité :** un nuage d'orage descend et se pose sur une plateforme.
2. **Déclenchement :** joueur sur une plateforme, phase I et au-delà.
3. **Comportement :** le nuage descend sur la plateforme du joueur ou sur une plateforme voisine, et reste un moment.
4. **Télégraphie :** l'ombre du nuage s'étend sur la plateforme, puis des grondements internes.
5. **Zone :** la plateforme recouverte.
6. **Conséquences :** dans le nuage, la visibilité baisse et la **charge statique monte deux fois plus vite**. Ni dégâts ni poussée.
7. **Contre-jeu :** quitter la plateforme par un pont, ou se tenir près d'un paratonnerre dans le nuage (la charge ne monte pas près de lui).
8. **Variantes :** en phase III, le nuage se déplace lentement d'une plateforme à l'autre, sur un trajet tracé dans le ciel.
9. **Enchaînements :** deuxième temps de P10.
10. **Implémentation UE5 :** volume de nuage avec un multiplicateur de `charge_statique` et un brouillard local qui laisse toujours visibles les télégraphes.

### DR-03-P03 — Charge des nuées
1. **Identité :** trois passages aériens, haut, bas, haut.
2. **Déclenchement :** milieu de cycle.
3. **Comportement :** trois passages (v0.2).
4. **Télégraphie :** l'angle des ailes et une traînée (v0.2).
5. **Zone :** trois bandes.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** se placer entre les trajectoires, puis punir l'atterrissage après le troisième (v0.2).
8. **Variantes :** le passage bas se saute, les passages hauts se passent en dessous.
9. **Enchaînements :** troisième temps de P10.
10. **Implémentation UE5 :** trois trajectoires figées.

### DR-03-P04 — Orage suspendu
1. **Identité :** deux plateformes se chargent, et des arcs relient leurs bords.
2. **Déclenchement :** phase II.
3. **Comportement :** charge de deux plateformes (v0.2).
4. **Télégraphie :** les arcs entre les bords (v0.2).
5. **Zone :** les plateformes chargées.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** quitter la plateforme, ou gagner une zone non conductrice (v0.2).
8. **Variantes :** un paratonnerre sur une plateforme chargée la **décharge**.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** état de plateforme `chargee`, annulé par la présence d'un paratonnerre.

### DR-03-P05 — Serres du tonnerre
1. **Identité :** en vol stationnaire, il plonge une serre sur une plateforme.
2. **Déclenchement :** joueur sur une petite plateforme.
3. **Comportement :** il plonge une serre sur une zone marquée par une ombre (v0.2).
4. **Télégraphie :** l'ombre. Annonce jaune.
5. **Zone :** cercle.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir du cercle, puis punir la serre coincée (v0.2).
8. **Variantes :** aucune.
9. **Enchaînements :** grande fenêtre de punition.
10. **Implémentation UE5 :** volume `cercle`, état `serre_coincee`.

### DR-03-P06 — Éclair en chaîne
1. **Identité :** un éclair frappe un paratonnerre puis rebondit vers deux ancres.
2. **Déclenchement :** au moins un paratonnerre est actif.
3. **Comportement :** frappe, puis rebonds successifs (v0.2).
4. **Télégraphie :** les ancres s'allument l'une après l'autre (v0.2).
5. **Zone :** des lignes entre les ancres.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** éviter la ligne entre les ancres, ou détourner la chaîne par le placement (v0.2).
8. **Variantes :** **Jugement** (document des dragons), en phase II : la foudre tombe partout, **sauf** près des paratonnerres. Si aucun n'est à portée, elle en plante un près du héros. L'abri reste atteignable à pied.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** graphe des ancres actives. La variante Jugement exclut les rayons de protection.

### DR-03-P07 — Anneau de cisaillement *(différencié)*
1. **Identité :** il tourne autour de l'île et crée un anneau de vent.
2. **Déclenchement :** phase II.
3. **Comportement :** anneau avec une brèche (v0.2).
4. **Télégraphie :** la brèche **s'ouvre sur le paratonnerre le plus récent**, et pas sur un point fixe (D0.4).
5. **Zone :** anneau.
6. **Conséquences :** dégâts élevés. Le vent ne pousse jamais automatiquement dans le vide (v0.2).
7. **Contre-jeu :** retenir où la foudre est tombée en dernier, et y aller.
8. **Variantes :** c'est ce qui le distingue de l'anneau à brèche fixe de Varkharys.
9. **Enchaînements :** après P01.
10. **Implémentation UE5 :** volume `anneau` avec une brèche placée sur le dernier paratonnerre.

### DR-03-P08 — Plongeon de nuage
1. **Identité :** il disparaît dans un nuage, et une ombre électrique trace sa sortie.
2. **Déclenchement :** après une fenêtre de punition subie.
3. **Comportement :** disparition, puis sortie en diagonale (v0.2).
4. **Télégraphie :** l'ombre électrique (v0.2).
5. **Zone :** ligne diagonale.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** suivre l'ombre et esquiver perpendiculairement (v0.2).
8. **Variantes :** c'est le « piqué » du document des dragons.
9. **Enchaînements :** pendant le vent tournant, en phase III.
10. **Implémentation UE5 :** trajectoire figée.

### DR-03-P09 — Cœur d'orage *(nouveau déroulé ; l'ancien était identique à celui de DR-01-P09)*

**DÉCISION DU CRÉATEUR, 8 décembre 2026 :** mécanique en double remplacée par une création nouvelle. L'ancien texte reste dans la partie II, pour l'historique.

1. **Identité :** il crache une boule de foudre lente, qui choisit un paratonnerre et le fait exploser. L'abri devient le danger.
2. **Déclenchement :** après P10, avec au moins deux paratonnerres actifs.
3. **Comportement :** les arcs convergent vers son torse, il crache la boule, et celle-ci file vers le **paratonnerre le plus proche du joueur**, qu'elle fait exploser. Son torse reste exposé ensuite.
4. **Télégraphie :** le paratonnerre visé devient rouge au moment du crachat, et la boule suit une trajectoire lente et visible.
5. **Zone :** un cercle autour du paratonnerre visé.
6. **Conséquences :** dégâts très élevés près du paratonnerre visé, qui disparaît.
7. **Contre-jeu :** quitter le paratonnerre rouge pour un **autre**, puis frapper le torse exposé.
8. **Variantes :** s'il ne reste qu'un paratonnerre, la boule va vers lui et l'arène garde une zone sûre éloignée.
9. **Enchaînements :** grande fenêtre de punition.
10. **Implémentation UE5 :** projectile lent dont la cible est choisie au crachat (le paratonnerre le plus proche du joueur à cet instant), puis volume `cercle` et retrait du paratonnerre.

### DR-03-P10 — Briseur des cieux
1. **Identité :** trois marques de foudre, une nuée basse, puis la charge des nuées.
2. **Déclenchement :** phase III.
3. **Comportement :** P01, P02, puis P03 (v0.2).
4. **Télégraphie :** ordre fixe.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** planifier une route avant le premier impact, puis punir l'atterrissage final (v0.2).
8. **Variantes :** il se termine par un moment de lucidité (D0.3).
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## Structure

- **I (100–66 %) :** P01, P02, P03, P05, et la charge statique. Le joueur apprend à bouger.
- **II (66–33 %) :** P04, P06 (avec le Jugement), P07. Il apprend à retenir où la foudre est tombée.
- **III (33–0 %) :** P08, P09, P10, le vent tournant, et des moments de lucidité.

**Fin (canon) :** l'orage se calme. Tharz'ul se pose, reprend ses esprits, se retire et remercie (texte à écrire par la narration). **Conséquence :** le vent d'Aether retombe.

**À ARBITRER :**
- les marques de P01 qui deviennent des paratonnerres ;
- la brèche de P07 placée sur le dernier paratonnerre.
