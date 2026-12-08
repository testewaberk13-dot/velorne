# LOT B — BOSS 009 : LUMENOR, COLOSSE DE CRISTAL — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix patterns LUM-01 à LUM-10 sont conservés. Le terme source « né de la Couronne brisée » est conservé intact.

**Langage de combat :** la lumière qui se **réfléchit** et la vibration qui **se transmet de cristal en cristal**. Lumenor est lent. Sa vraie portée vient des cristaux de l'arène, qui prolongent ses gestes.

**Frontière avec Nérissa (016), Mère Grisebrume et Durgrim (019) :** plusieurs boss utilisent le son, le rythme ou des lignes au sol. La règle proposée est la suivante :
- **Lumenor :** la **résonance**. Une onde courte qui **rallume les cristaux qu'elle touche**, et chacun réémet une petite onde : une réaction en chaîne visible ;
- **Nérissa :** la voix et l'écho (lot C) ;
- **Grisebrume :** un rythme cardiaque à trois battements ;
- **Durgrim :** les **veines de mithral au sol** (019-P02 et P09). Elles lui restent réservées. Une première version de cette fiche donnait des « veines » à Lumenor : c'est corrigé.

La Note grave (LUM-06) n'est donc pas un simple anneau comme la cloche de Grisebrume. C'est une onde courte qui se propage **par rebonds de cristal en cristal**.

## B3.1 Introduction (PROPOSITION v1.2)

La clairière réfractive est silencieuse. Le vent passe dans le cercle des sylphes et joue ses quatre notes. Le « rocher » au centre se redresse, articulation par articulation : c'est Lumenor. Chaque cristal fixe de la clairière s'allume à son tour, en répondant au précédent, jusqu'à lui. Le joueur voit avant le premier coup que **les cristaux se répondent**.

## B3.2 Mécanique transverse : la résonance et les angles (PROPOSITION v1.2, À ARBITRER)

- **Résonance :** une onde de Lumenor ne va pas loin. Mais un cristal fixe qu'elle touche **se charge** (il s'allume et vibre), puis réémet après un court délai une petite onde autour de lui. La chaîne suit l'ordre de distance et elle est visible à l'avance : les cristaux chargés brillent avant de réémettre. Une zone loin de tout cristal est sûre.
- **Angles :** les rayons (LUM-04, LUM-05) se réfléchissent sur les cristaux fixes selon la règle du miroir : angle d'entrée égal à l'angle de sortie. Le joueur peut prévoir le trajet. Les cristaux ne bougent jamais (v0.2).
- **Retourner le rayon :** un cristal **fêlé** par une attaque lourde du joueur renvoie le prochain rayon vers Lumenor. Le colosse se met alors en LUM-09 (cœur exposé). C'est la façon « lecture » d'ouvrir le cœur.

Implémentation : les cristaux (position, normale, rayon de réémission) sont des données de la carte. La propagation est une file d'événements de recharge, à délais fixes. Les rayons sont calculés par réflexion géométrique dans le noyau, ce qui les rend testables. Un cristal a un état `intact` ou `fele` (après dégâts au-dessus d'un seuil).

## B3.3 Patterns approfondis

### LUM-01 — Poing de quartz

1. **Identité :** un poing de cristal qui tombe comme un rocher.
2. **Déclenchement :** joueur à courte portée devant lui.
3. **Comportement :** l'épaule monte, le coude se replie, le bras descend. Impact circulaire étroit (v0.2).
4. **Télégraphie :** l'arête de l'épaule s'allume. Craquement minéral.
5. **Zone :** cercle étroit au point d'impact.
6. **Conséquences :** dégâts élevés. Si le poing tombe près d'un cristal, ce cristal se charge et réémet une petite onde.
7. **Contre-jeu :** sortir par le bord, puis punir la main au sol (récupération lente, v0.2).
8. **Variantes :** en phase 2, deux poings successifs (gauche, puis droit), chacun avec sa propre télégraphie d'épaule.
9. **Enchaînements :** peut précéder LUM-06.
10. **Implémentation UE5 :** volume `cercle`. Un cristal dans un rayon donné autour de l'impact passe à l'état `charge`.

### LUM-02 — Balayage de prisme

1. **Identité :** le bras de cristal qui balaie à hauteur du torse et laisse une traînée de lumière.
2. **Déclenchement :** joueur sur le flanc à portée moyenne.
3. **Comportement :** le bassin pivote avant le bras, puis l'arc horizontal (v0.2).
4. **Télégraphie :** rotation du bassin, et lumière qui court le long du bras.
5. **Zone :** arc horizontal sans rotation après le départ (v0.2).
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** passer derrière lui, ou esquiver dans le sens opposé.
8. **Variantes :** la traînée de lumière dure un instant et éblouit seulement visuellement, sans dégâts.
9. **Enchaînements :** ouverture de LUM-10.
10. **Implémentation UE5 :** volume `arc`.

### LUM-03 — Éclats détachés

1. **Identité :** il arrache une plaque de son épaule et la jette en trois fragments.
2. **Déclenchement :** joueur à distance.
3. **Comportement :** arrachement, puis éventail de trois fragments (v0.2).
4. **Télégraphie :** la plaque se fend en trois avant le lancer, ce qui annonce les trajectoires.
5. **Zone :** trois lignes séparées et fixes.
6. **Conséquences :** dégâts moyens. **PROPOSITION :** l'épaule reste à nu après le lancer, et elle est plus vulnérable jusqu'à ce qu'elle repousse.
7. **Contre-jeu :** courir latéralement, bloquer, esquiver (v0.2).
8. **Variantes :** les fragments ne ricochent pas plusieurs fois (v0.2).
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** trois projectiles linéaires. Statut d'épaule `a_nu` pour une durée donnée (dégâts reçus accrus).

### LUM-04 — Rayon incident

1. **Identité :** un cristal de l'arène s'allume et trace un rayon.
2. **Déclenchement :** joueur aligné avec un cristal, et la réflexion peut l'atteindre.
3. **Comportement :** allumage du cristal source, puis rayon sur une ligne (v0.2).
4. **Télégraphie :** le cristal source, le trajet et le point d'arrivée sont visibles (v0.2).
5. **Zone :** ligne. Elle ne traverse pas les murs opaques ni les piliers.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** se déplacer, se mettre derrière un pilier (LUM-08), ou utiliser un cristal fêlé pour retourner le rayon (B3.2).
8. **Variantes :** si le trajet passe par un cristal fêlé, le rayon revient sur Lumenor.
9. **Enchaînements :** peut précéder LUM-05.
10. **Implémentation UE5 :** tracé par le noyau, avec réflexion sur les cristaux. Volume `ligne` par segment.

### LUM-05 — Réfraction croisée

1. **Identité :** deux cristaux en cascade, un rayon en deux segments.
2. **Déclenchement :** joueur dans une zone couverte par deux réflexions.
3. **Comportement :** activation successive des segments (v0.2).
4. **Télégraphie :** chaque segment apparaît avant son activation (v0.2).
5. **Zone :** deux lignes successives.
6. **Conséquences :** dégâts moyens par segment.
7. **Contre-jeu :** interrompre le cristal source par une attaque ciblée, ou quitter les deux bandes (v0.2).
8. **Variantes :** en phase 2, l'ordre des segments peut s'inverser, et il reste annoncé.
9. **Enchaînements :** une seule fois dans LUM-10.
10. **Implémentation UE5 :** chaîne de réflexions. Le cristal source est un acteur qui accepte l'interruption.

### LUM-06 — Note grave

1. **Identité :** il frappe sa poitrine, et les cristaux de la clairière répondent l'un après l'autre.
2. **Déclenchement :** joueur près d'un cristal fixe.
3. **Comportement :** frappe sur la poitrine. Une onde courte part de lui, puis rebondit de cristal en cristal (B3.2).
4. **Télégraphie :** son qui monte et poussière qui vibre (v0.2). Chaque cristal brille **avant** de réémettre.
5. **Zone :** un petit anneau autour de Lumenor, puis un petit anneau autour de chaque cristal chargé, dans l'ordre.
6. **Conséquences :** dégâts moyens et déséquilibre.
7. **Contre-jeu :** se tenir loin des cristaux qui brillent, ou sauter l'anneau. Le timing se lit aussi à l'œil (v0.2). Frapper un cristal chargé le décharge (pas de réémission).
8. **Variantes :** en phase 2, un cristal déjà chargé par un poing (LUM-01) réémet plus tôt, toujours après sa lueur.
9. **Enchaînements :** après LUM-01, partie de LUM-10.
10. **Implémentation UE5 :** file d'événements de recharge. Volume `anneau` par cristal. Un cristal frappé pendant sa lueur annule son événement.

### LUM-07 — Quatre notes

1. **Identité :** le cercle des sylphes rejoue ses quatre notes, et chaque note fait vibrer un secteur.
2. **Déclenchement :** joueur en périphérie.
3. **Comportement :** quatre cristaux périphériques résonnent dans un ordre stable (v0.2). Chacun lance une petite onde dans son secteur.
4. **Télégraphie :** la pulsation de chaque cristal **et la note du cercle des sylphes**, toujours la même mélodie, dans le même ordre.
5. **Zone :** quatre secteurs successifs.
6. **Conséquences :** dégâts faibles à moyens par note.
7. **Contre-jeu :** se déplacer en rythme, ou interrompre le cristal qui va jouer (v0.2).
8. **Variantes :** l'ordre ne change jamais entre les essais (v0.2). Un joueur qui a appris la mélodie lit l'attaque d'avance.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** l'ordre est une donnée fixe de l'arène. Quatre volumes de secteur.

### LUM-08 — Pilier de croissance

1. **Identité :** un pilier de cristal qui surgit sur une fissure.
2. **Déclenchement :** phase 2, nombre de piliers sous le plafond.
3. **Comportement :** une fissure lumineuse dessine la ligne, puis le pilier surgit et reste (v0.2).
4. **Télégraphie :** la fissure.
5. **Zone :** ligne de surgissement.
6. **Conséquences :** dégâts moyens au surgissement. Le pilier devient un obstacle.
7. **Contre-jeu :** quitter la fissure. **PROPOSITION :** le pilier bloque aussi les rayons et sert de couvert contre LUM-04 et LUM-05.
8. **Variantes :** plafonné, jamais d'arène fermée (v0.2).
9. **Enchaînements :** il change la géométrie des réflexions suivantes.
10. **Implémentation UE5 :** acteur pilier. Le noyau recalcule les trajets de rayon et vérifie la connexité.

### LUM-09 — Cœur exposé

1. **Identité :** le torse qui s'ouvre et le cœur qui pulse.
2. **Déclenchement :** après une combinaison lourde, une résonance interrompue (v0.2), ou un rayon retourné (B3.2).
3. **Comportement :** ouverture du torse, avec une courte fenêtre (v0.2).
4. **Télégraphie :** plaques du torse écartées, lumière douce.
5. **Zone :** aucune.
6. **Conséquences :** dégâts accrus sur le cœur.
7. **Contre-jeu :** frapper, en mêlée ou à distance (v0.2).
8. **Variantes :** après un rayon retourné, la fenêtre est plus longue (récompense de lecture).
9. **Enchaînements :** suivi d'une respiration : il se referme lentement.
10. **Implémentation UE5 :** point faible avec un multiplicateur, et une durée qui dépend de la cause.

### LUM-10 — Chant du colosse

1. **Identité :** la séquence complète : balayage, note, réfraction, cœur.
2. **Déclenchement :** phase 2, au plus une fois par cycle de pression.
3. **Comportement :** LUM-02, LUM-06, une LUM-05, puis le cœur exposé (v0.2).
4. **Télégraphie :** celle de chaque élément. La lumière s'intensifie sans changer le contraste (v0.2).
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** enchaîner les bonnes réponses, puis punir le cœur.
8. **Variantes :** si un cristal est fêlé, la réfraction peut revenir sur lui et le cœur s'ouvre plus tôt.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## B3.4 Structure du combat

- **Phase I, gardien immobile (100–65 %) :** LUM-01 à LUM-07 (v0.2). Il apprend la résonance et les angles.
- **Transition, la forêt répond (v0.2) :** quatre notes, deux cristaux se réveillent.
- **Phase II, résonance brisée (65–0 %) :** LUM-08 à LUM-10. Au plus deux familles de menace à la fois (v0.2).

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| Le poing et l'écho | LUM-01 → LUM-06 | Lire la chaîne des cristaux | Main au sol |
| Le miroir | LUM-04 → LUM-05 | Prévoir l'angle | Rayon retourné |
| La mélodie | LUM-07 | Mémoriser l'ordre | Cristal interrompu |
| Le chant | LUM-10 | Tout lire | Cœur |

**Conclusion (PROPOSITION v1.2) :** Lumenor s'agenouille. Les cristaux s'éteignent un à un, dans l'ordre inverse de l'introduction, jusqu'à son cœur, qui garde l'éclat. Le cercle des sylphes rejoue ses quatre notes, plus lentement. Il « chante parfois » : aucune explication de l'onde ni du ciel reflété.

**À ARBITRER :**
- la résonance de cristal en cristal ;
- le cristal fêlé qui retourne le rayon ;
- le pilier qui sert de couvert.
