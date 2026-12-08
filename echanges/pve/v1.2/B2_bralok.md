# LOT B — BOSS 008 : BRALOK, ROI DES BRIGANDS — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix patterns BRA-01 à BRA-10 sont conservés.

**Langage de combat :** l'embuscade et l'opportunisme. Bralok ne gagne pas un duel : il gagne quand le joueur regarde ailleurs. Il fuit vers ses pièges, siffle ses hommes, fait semblant de se rendre. Son pouvoir **s'effrite à mesure que sa bande tombe**.

**Ce qui le distingue :**
- c'est le seul boss dont la puissance **baisse** quand le joueur élimine les renforts ;
- Grakhul feinte par commandement (une feinte lisible, contrôlée). Bralok feinte par **lâcheté** : une fausse peur, une fausse reddition. La télégraphie est différente : chez Bralok, c'est le **pied ancré** malgré le corps qui recule.

## B2.1 Introduction (PROPOSITION v1.2)

Le camp semble désert. Une charrette renversée, un feu éteint. Le joueur entend un sifflement, et Bralok apparaît debout sur la charrette, couronne de paille sur la tête, entouré de deux brigands qui ne bougent pas. Il réclame un « péage ». Si le joueur avance, Bralok saute derrière la charrette et le combat commence. Le joueur a vu en silence le chef, ses hommes, le terrain de couverture.

## B2.2 Mécanique transverse : la bande (PROPOSITION v1.2, À ARBITRER)

La bande de Bralok est un **quota visible** : une rangée de silhouettes de brigands et de loups autour du camp (v0.2 : le quota existe déjà). Chaque renfort éliminé est retiré de cette rangée, et le joueur voit sa progression.

- **Avec sa bande :** Bralok joue l'embuscade (pièges, sifflet, feintes longues).
- **Quand le quota baisse sous un seuil :** il perd ses outils un par un, d'abord le sifflet, puis les feintes longues.
- **Quand la bande est vide :** BRA-10. Il attaque franchement et devient plus dangereux de près, mais aussi plus prévisible.

**Choix laissé au joueur :** tuer les hommes d'abord (combat plus long, Bralok affaibli) ou foncer sur Bralok (combat plus court, avec davantage de pièges). Les deux routes sont viables.

Implémentation : un compteur `quota_bande`, avec des seuils qui désactivent des patterns. Une rangée de silhouettes de l'arène, mise à jour par l'événement `allie_elimine`.

## B2.3 Patterns approfondis

### BRA-01 — Taille du coupe-bourse

1. **Identité :** le coup bas et rapide du voleur.
2. **Déclenchement :** joueur qui approche sans observer (approche directe et rapide).
3. **Comportement :** épaule abaissée, arme à la hanche, coupe courte.
4. **Télégraphie :** l'épaule qui plonge.
5. **Zone :** arc court.
6. **Conséquences :** dégâts faibles, récupération courte mais réelle (v0.2).
7. **Contre-jeu :** pas latéral, garde.
8. **Variantes :** sans bande, il devient le premier coup de BRA-10.
9. **Enchaînements :** peut précéder BRA-03.
10. **Implémentation UE5 :** volume `arc` court.

### BRA-02 — Couteau de fuite

1. **Identité :** le couteau lancé en reculant.
2. **Déclenchement :** le joueur le poursuit ou se trouve à moyenne portée.
3. **Comportement :** il recule et lance (v0.2).
4. **Télégraphie :** la main passe derrière l'épaule.
5. **Zone :** projectile droit, sans correction (v0.2).
6. **Conséquences :** dégâts faibles à moyens. Le couteau planté reste au sol : c'est un indice de sa trajectoire de fuite.
7. **Contre-jeu :** esquiver, bloquer, ou se rapprocher pendant le lancer (v0.2).
8. **Variantes :** deux couteaux d'affilée au plus (il manque de couteaux, et on voit sa ceinture se vider).
9. **Enchaînements :** souvent pendant une fuite vers un piège.
10. **Implémentation UE5 :** projectile linéaire. Compteur `couteaux` visible sur le modèle, avec une recharge au camp.

### BRA-03 — Feinte du lâche

1. **Identité :** le recul paniqué… qui revient en coup latéral.
2. **Déclenchement :** le joueur enchaîne des attaques de mêlée. Bande au-dessus du seuil.
3. **Comportement :** faux recul, puis coup latéral (v0.2).
4. **Télégraphie :** le regard qui revient vers le joueur, et surtout le **pied ancré** (v0.2).
5. **Zone :** arc latéral.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** regarder ses pieds. Un vrai recul a les deux pieds qui partent. Ne pas poursuivre.
8. **Variantes :** n'annule jamais une esquive déjà déclenchée (v0.2).
9. **Enchaînements :** peut suivre BRA-01.
10. **Implémentation UE5 :** pattern à deux sous-temps. Animation de recul avec le pied `foot_l` verrouillé (indice).

### BRA-04 — Corde basse

1. **Identité :** le piège de corde entre deux piquets.
2. **Déclenchement :** Bralok fuit, et la trajectoire du joueur pour le suivre passe par une bande de piège possible.
3. **Comportement :** la corde se tend (v0.2).
4. **Télégraphie :** piquets et corde visibles (v0.2). Bralok passe lui-même **par-dessus** en sautillant : une indication pour le joueur attentif.
5. **Zone :** bande basse.
6. **Conséquences :** ralentissement bref (v0.2).
7. **Contre-jeu :** sauter, contourner, détruire le mécanisme.
8. **Variantes :** en phase 2, les pièges déjà posés restent actifs (v0.2).
9. **Enchaînements :** souvent précédé de BRA-02.
10. **Implémentation UE5 :** acteur `Piege` avec les états `arme`, `annonce`, `declenche`, `desactive`.

### BRA-05 — Herbes piégées

1. **Identité :** l'éclat métallique dans les herbes, puis le piège à ressort.
2. **Déclenchement :** joueur près d'une parcelle d'herbes hautes.
3. **Comportement :** Bralok désigne la parcelle du doigt. Après un délai, le piège frappe (v0.2).
4. **Télégraphie :** le doigt tendu et l'éclat métallique.
5. **Zone :** zone limitée.
6. **Conséquences :** dégâts moyens. La parcelle redevient sûre (v0.2).
7. **Contre-jeu :** se déplacer.
8. **Variantes :** **PROPOSITION :** un renfort qui passe dans la parcelle déclenche aussi le piège. Le joueur peut attirer un brigand dessus.
9. **Enchaînements :** pendant un sifflet.
10. **Implémentation UE5 :** le volume de piège affecte tous les acteurs. L'IA des brigands évite les parcelles, sauf quand ils sont poussés.

### BRA-06 — Sifflet du meneur

1. **Identité :** le sifflement qui rappelle la bande.
2. **Déclenchement :** quota disponible et aucun renfort en route (v0.2).
3. **Comportement :** sifflement, entrée d'un brigand ou d'un loup doré par une entrée repérable (v0.2).
4. **Télégraphie :** deux doigts à la bouche. Deux sifflements différents : grave pour un brigand, aigu pour un loup.
5. **Zone :** aucune.
6. **Conséquences :** un renfort.
7. **Contre-jeu :** interrompre pendant la courte fenêtre (v0.2).
8. **Variantes :** désactivé sous le seuil de bande (B2.2).
9. **Enchaînements :** peut précéder BRA-07 (si c'est un loup) ou BRA-09 (si c'est un brigand).
10. **Implémentation UE5 :** sous-temps interruptible. Le type de renfort est choisi au départ et annoncé par le son.

### BRA-07 — Croc de meute

1. **Identité :** le loup doré qui charge en arc pendant que Bralok cherche le coup bas.
2. **Déclenchement :** un loup est actif (v0.2).
3. **Comportement :** charge du loup en arc, et Bralok se décale pour un coup opportuniste.
4. **Télégraphie :** posture basse et grondement du loup (v0.2). Bralok tourne autour dans le sens opposé.
5. **Zone :** arc de charge du loup, puis petit arc de Bralok.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sortir de l'arc du loup **vers Bralok**, ce qui annule son coup opportuniste puisqu'il est déjà devant vous.
8. **Variantes :** impossible sans loup (v0.2).
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** pattern coordonné : le directeur de Bralok envoie un ordre à l'IA de meute (`PackUnitAI`).

### BRA-08 — Fausse reddition

1. **Identité :** l'arme baissée, les mains levées… puis la riposte.
2. **Déclenchement :** Bralok est bas en vie dans le cycle de pression, ou il vient de perdre un renfort.
3. **Comportement :** arme baissée et recul. S'il est attaqué tout de suite, il pare court. S'il est observé, il lance un couteau ou reprend l'offensive (v0.2).
4. **Télégraphie :** les mains levées, mais l'arme garde **la pointe vers le joueur**. Le pied ancré, comme pour BRA-03.
5. **Zone :** parade, puis riposte courte, ou couteau.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** attaquer à distance (il ne pare pas les tirs de façon arbitraire, v0.2), ou attendre et esquiver le couteau.
8. **Variantes :** désactivé quand la bande est vide (il n'a plus de public).
9. **Enchaînements :** peut précéder BRA-02.
10. **Implémentation UE5 :** état de garde courte, avec une branche selon `joueur_attaque_pendant`.

### BRA-09 — Le camp se disperse

1. **Identité :** un brigand gagne une couverture et tire, pendant que Bralok attaque de face.
2. **Déclenchement :** phase 2, un brigand actif, au plus un tireur (v0.2).
3. **Comportement :** le brigand se met à couvert et tire depuis un angle annoncé. Bralok attaque de face.
4. **Télégraphie :** ligne de tir visible (v0.2). Le brigand crie « En place ! ».
5. **Zone :** tir en ligne et attaque frontale.
6. **Conséquences :** une pression croisée.
7. **Contre-jeu :** placer Bralok **entre soi et le tireur** pour que le tir le gêne, ou éliminer le tireur.
8. **Variantes :** **PROPOSITION :** le tir peut toucher Bralok s'il est dans la ligne.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** les projectiles des renforts ont la règle `touche_allies=true`. Lignes de tir visibles en debug.

### BRA-10 — Le roi sans couronne

1. **Identité :** sans ses hommes, Bralok se bat enfin : trois coups courts, puis un lancer désespéré.
2. **Déclenchement :** bande vide (v0.2).
3. **Comportement :** trois coups courts dans un ordre stable, un lancer, puis une récupération (v0.2).
4. **Télégraphie :** il jette sa couronne de paille au sol. Le premier coup suit, toujours le même.
5. **Zone :** trois arcs courts, puis un projectile.
6. **Conséquences :** dégâts moyens à élevés.
7. **Contre-jeu :** l'ordre est stable : apprendre le rythme, esquiver, punir la récupération finale.
8. **Variantes :** il devient son mode principal quand la bande est vide.
9. **Enchaînements :** répété avec des respirations (il souffle, vacille).
10. **Implémentation UE5 :** séquence de quatre sous-temps. Événement `couronne_jetee` (un accessoire au sol reste visible).

## B2.4 Structure du combat

- **Phase I, le péage (100–60 %) :** BRA-01 à BRA-06, un renfort au plus (v0.2).
- **Transition :** les hommes regardent leur chef. Aucune vague gratuite (v0.2).
- **Phase II, le règne s'effrite (60–0 %) :** BRA-07 à BRA-10, déclenchés selon le quota.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| La fuite | BRA-02 → BRA-04 | Ne pas suivre aveuglément | Piège détruit |
| La parcelle | BRA-05 + renfort | Retourner le piège | Renfort piégé |
| La meute | BRA-06 (loup) → BRA-07 | Sortir vers Bralok | Après le coup |
| Le spectacle | BRA-08 | Ne pas croire | Couteau esquivé |
| Le dernier | BRA-10 | Rythme stable | Récupération finale |

**Conclusion (PROPOSITION v1.2) :** Bralok tombe assis contre la charrette. Il ramasse sa couronne de paille… qui se défait dans sa main et laisse voir la petite couronne de métal fendue, sans explication. Les loups survivants s'enfuient dans les herbes.

**À ARBITRER :**
- la rangée visible de la bande ;
- les pièges qui touchent les renforts ;
- les tirs qui touchent Bralok ;
- le nombre limité de couteaux.
