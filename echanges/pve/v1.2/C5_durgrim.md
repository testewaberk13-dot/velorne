# LOT C — BOSS 019 : DURGRIM, ROI DES MINES DE MITHRAL — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Les dix codes 019-P01 à P10 sont conservés.

**Langage de combat :** le terrain et la pression minérale. Durgrim fracture la galerie, fait remonter le mithral et commande la montagne. Ses attaques **courent dans les veines de mithral** du sol. C'est sa signature exclusive (voir la note de Lumenor au lot B).

**Ce qui le distingue (v0.2) :** il ne fabrique pas d'armée et ne copie pas Gorvak.

**Garde-fous (v0.2) :** ne pas affirmer qu'il a forgé la Couronne d'Aube, ni donner une cause à la malédiction.

## C5.1 Introduction (PROPOSITION v1.2)

La galerie à deux niveaux est silencieuse. Le filon du sud-ouest luit faiblement. Un grondement : une partie de la paroi se détache, et c'est Durgrim qui se lève, poing de pierre fermé sur quelque chose de noir. Il pose la main à plat au sol. Les veines de mithral s'allument une à une, de lui jusqu'aux piliers. Le joueur voit en silence que **la mine est son corps**.

## C5.2 Mécanique transverse : le réseau de veines (PROPOSITION v1.2, À ARBITRER)

- **Signal :** des veines de mithral visibles au sol forment un réseau, avec des **nœuds** aux croisements.
- **Ses attaques de terrain** (P02, P04, P09) **suivent le réseau**, à vitesse fixe. Hors des veines, le sol est sûr pour ces patterns.
- **Briser un nœud :** une attaque lourde ou un sort de choc éteint un nœud pendant un moment. Les ondes s'arrêtent à ce nœud, et le joueur se crée une **zone protégée**.
- **Le filon le plus pur (sud-ouest)** est le nœud racine. Durgrim y retourne pour le recharger (P09). Cela crée une fenêtre de punition.

Implémentation : le réseau est un graphe de segments et de nœuds (données de la carte). La propagation se fait dans le graphe. Les nœuds ont un état `actif` ou `eteint`, avec une durée.

## C5.3 Patterns approfondis

### 019-P01 — Poing de fondation

1. **Identité :** le poing enfoncé dans le sol, un choc qui traverse la roche en ligne droite.
2. **Déclenchement :** joueur devant lui, aligné.
3. **Comportement :** poing enfoncé, puis choc en ligne droite (v0.2).
4. **Télégraphie :** le poing levé, et une fissure qui part du point d'impact.
5. **Zone :** ligne droite au sol, **indépendante des veines**. C'est son attaque « brute ».
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir de la fissure, puis se placer près du bras après l'impact (v0.2).
8. **Variantes :** si la ligne croise un nœud, ce nœud s'allume plus fort pour la prochaine attaque.
9. **Enchaînements :** premier temps de P10.
10. **Implémentation UE5 :** volume `ligne`.

### 019-P02 — Veine ascendante

1. **Identité :** une ligne de mithral qui se soulève en pointes successives.
2. **Déclenchement :** joueur sur une veine ou près d'une veine.
3. **Comportement :** pointes successives le long de la veine (v0.2).
4. **Télégraphie :** la veine lumineuse trace la séquence (v0.2).
5. **Zone :** points successifs sur un segment du réseau.
6. **Conséquences :** dégâts moyens et petite projection.
7. **Contre-jeu :** quitter la veine. Un nœud éteint arrête les pointes.
8. **Variantes :** en phase 3, deux branches du réseau à la fois, jamais plus.
9. **Enchaînements :** deuxième temps de P10.
10. **Implémentation UE5 :** propagation dans le graphe. Volumes `point_differe` le long du segment.

### 019-P03 — Pilier de soutènement

1. **Identité :** il frappe un pilier de soutènement, et la voûte s'effondre localement.
2. **Déclenchement :** joueur près d'un pilier marqué.
3. **Comportement :** frappe, craquements visibles, effondrement (v0.2).
4. **Télégraphie :** les craquements, et la poussière qui tombe de la voûte.
5. **Zone :** zone de chute autour du pilier.
6. **Conséquences :** dégâts élevés. Les débris deviennent un couvert bas (v0.2).
7. **Contre-jeu :** s'éloigner du pilier.
8. **Variantes :** il y a trois piliers. Une fois les trois tombés, la voûte reste stable : pas d'effondrement total, l'arène n'est jamais fermée.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** acteur `Pilier` destructible. Le noyau vérifie la connexité de l'arène après la chute.

### 019-P04 — Poids sous la montagne

1. **Identité :** deux poings au sol. L'onde part vers les murs, puis revient.
2. **Déclenchement :** joueur à mi-distance des murs.
3. **Comportement :** onde vers les murs, puis retour (v0.2).
4. **Télégraphie :** les deux poings levés ensemble. L'onde suit les veines, aller puis retour.
5. **Zone :** le réseau, à l'aller puis au retour.
6. **Conséquences :** dégâts moyens par passage.
7. **Contre-jeu :** franchir l'onde au retour (v0.2), ou se tenir sur un nœud éteint.
8. **Variantes :** le retour est toujours plus lent que l'aller.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** propagation aller-retour dans le graphe.

### 019-P05 — Mineurs maudits

1. **Identité :** une fissure qui libère deux mineurs maudits.
2. **Déclenchement :** phase 2, aucun mineur actif.
3. **Comportement :** deux mineurs sortent et attaquent en arcs courts (v0.2).
4. **Télégraphie :** la fissure, et des lanternes de mineurs qui s'allument dans la roche.
5. **Zone :** arcs courts.
6. **Conséquences :** pression. Deux au maximum (v0.2).
7. **Contre-jeu :** isoler un mineur, ou disperser le groupe.
8. **Variantes :** **PROPOSITION :** les mineurs suivent les veines comme lui. Un nœud éteint les ralentit.
9. **Enchaînements :** pendant P02.
10. **Implémentation UE5 :** IA simple de mineur.

### 019-P06 — Golem de mithral

1. **Identité :** une silhouette se forme dans le filon et lance un projectile minéral lent.
2. **Déclenchement :** phase 2, joueur à distance.
3. **Comportement :** formation dans le filon, puis projectile lent (v0.2).
4. **Télégraphie :** la silhouette qui sort de la paroi.
5. **Zone :** projectile.
6. **Conséquences :** dégâts moyens. Un seul auxiliaire (v0.2).
7. **Contre-jeu :** esquiver, ou détruire le golem.
8. **Variantes :** le golem est fixe dans le filon. Le détruire **éteint le filon** pendant un moment, ce qui retarde P09.
9. **Enchaînements :** pendant une respiration.
10. **Implémentation UE5 :** tourelle fixe. Sa destruction éteint le nœud racine.

### 019-P07 — Éboulement contrôlé

1. **Identité :** des fissures au plafond, puis trois chutes espacées.
2. **Déclenchement :** joueur à découvert.
3. **Comportement :** trois chutes successives (v0.2).
4. **Télégraphie :** les ombres marquent les points (v0.2).
5. **Zone :** trois cercles.
6. **Conséquences :** dégâts élevés. Aucun bloc sans télégraphe (v0.2).
7. **Contre-jeu :** se déplacer entre les ombres.
8. **Variantes :** les blocs tombés deviennent des couverts.
9. **Enchaînements :** troisième temps de P10.
10. **Implémentation UE5 :** trois volumes `point_differe`.

### 019-P08 — Poing scellé

1. **Identité :** le poing se referme sur le sceau, puis une frappe directe et un balayage court.
2. **Déclenchement :** joueur au contact.
3. **Comportement :** le poing se resserre, frappe directe, balayage court. Son flanc est ouvert ensuite (v0.2).
4. **Télégraphie :** le poing qui se ferme lentement, avec un bruit de pierre qui grince.
5. **Zone :** ligne courte, puis arc court.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** esquiver les deux, puis punir le flanc (v0.2).
8. **Variantes :** aucun pouvoir n'est attribué au sceau. Le geste est seulement celui d'un poing serré.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** deux sous-temps actifs.

### 019-P09 — Filon le plus pur

1. **Identité :** il retourne au filon du sud-ouest, le frappe, et toute la mine résonne.
2. **Déclenchement :** au plus une fois par cycle, quand le filon est actif.
3. **Comportement :** il marche jusqu'au filon et le frappe. L'onde suit **tout** le réseau visible. Le boss reste accroupi (v0.2).
4. **Télégraphie :** sa marche vers le filon, puis le filon qui s'embrase.
5. **Zone :** l'ensemble du réseau actif. Les nœuds éteints coupent leurs branches.
6. **Conséquences :** dégâts moyens partout sur les veines.
7. **Contre-jeu :** se tenir hors des veines, ou sur une branche coupée par un nœud éteint. Punir pendant qu'il est accroupi (v0.2).
8. **Variantes :** si le golem du filon a été détruit, le pattern est indisponible pendant un moment.
9. **Enchaînements :** suivi d'une longue récupération.
10. **Implémentation UE5 :** propagation globale dans le graphe. Nœuds éteints exclus.

### 019-P10 — Roi sous la montagne

1. **Identité :** poing, veine, éboulement, dans un ordre fixe.
2. **Déclenchement :** phase 3.
3. **Comportement :** P01, puis P02, puis P07 (v0.2).
4. **Télégraphie :** l'ordre fixe.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** anticiper chaque impact, puis punir après le troisième (v0.2).
8. **Variantes :** aucune.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## C5.4 Structure du combat (phases v0.2 précisées)

- **I, la roche (100–70 %) :** P01 à P04, P07, P08. Le joueur apprend le réseau et les nœuds.
- **II, la mine maudite (70–35 %) :** P05, P06, puis P09. Priorités : renforts, filon, nœuds.
- **III, le roi (35–0 %) :** P10, avec deux branches de réseau à la fois.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| Le choc | P01 → P02 | Brut contre veine | Près du bras |
| La voûte | P03 → P07 | Couvert créé | Après les chutes |
| Le filon | P06 → P09 | Détruire le golem | Accroupi |
| La montagne | P10 | Ordre fixe | Après le troisième impact |

**Conclusion (PROPOSITION v1.2) :** Durgrim retourne contre la paroi et s'y fige, comme au début. Les veines s'éteignent. Son poing de pierre s'entrouvre, et le sceau noir est visible. Rien n'est dit de la Couronne d'Aube.

**À ARBITRER :**
- les nœuds qu'on peut briser ;
- le golem qui éteint le filon ;
- les mineurs qui suivent les veines.
