# 018 — NYRATHOS, REJETON DE NYX

**Langage de combat :** un écosystème hostile. Des **foyers** de corruption naissent, grandissent et se répondent selon des cycles de pulsation (v1.0). Le joueur choisit **quel foyer tuer** et quand.

**Mystères (v1.0) :**
- ne pas réduire Nyx à un mal absolu ;
- ne pas expliquer sa nature ;
- ne pas identifier les noms effacés ;
- le sceau-graine reste une **image**, pas une biologie littérale.

**Différence avec Durgrim :** Durgrim **propage** ses attaques dans un réseau fixe de veines. Les foyers de Nyrathos **naissent et grandissent**, et leur carte change pendant le combat. Pas de réseau fixe.

**Introduction (PROPOSITION v1.2) :** dans les Terres Corrompues, au pied de l'arbre qui saigne, rien ne pousse. Une seule tache noire au sol, le premier foyer, bat lentement. Le joueur approche : la tache pulse plus vite, la terre se soulève, et Nyrathos sort du sol comme une racine qui prendrait forme. Autour, la terre est encore saine. Le joueur voit en silence **ce qu'il faut protéger**.

## Module `Foyers` (précision UE5, PROPOSITION v1.2, À ARBITRER)

- **Foyer :** un point de corruption, avec un **rayon** qui grandit par paliers à chaque pulsation (NYR-09, v1.0).
- **Plafond :** trois foyers en phase I, quatre en II, cinq en III. Une **zone saine** continue d'une surface minimale est garantie.
- **Ce qu'un foyer apporte :** il nourrit les patterns qui partent de lui (racines, sève). Plus il est grand, plus la zone de ses attaques est large.
- **Détruire un foyer** (NYR-08, nœud) réduit la prochaine zone et coupe ses racines. L'**ignorer** permet de garder ses dégâts pour le boss (v1.0 : c'est un choix, jamais une obligation).
- **Bassin de purge** (v1.0, NYR-03) : il nettoie temporairement le statut de ralentissement.
- **Respiration :** entre deux cycles, les foyers « respirent » (ils pulsent sans grandir), et Nyrathos se replie.
- **Tests du noyau :** croissance par paliers bornée ; surface saine minimale ; plafond du nombre de foyers.

## Patterns

### NYR-01 — Racine chercheuse
1. **Identité :** une racine sort d'un point fixe et balaie une ligne.
2. **Déclenchement :** joueur dans l'axe d'un foyer.
3. **Comportement :** émergence, puis balayage en ligne (v1.0).
4. **Télégraphie :** le sol qui se soulève.
5. **Zone :** ligne depuis le foyer.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sortir de la ligne, ou couper la racine pendant sa sortie (v1.0).
8. **Variantes :** la longueur dépend de la taille du foyer.
9. **Enchaînements :** pendant les pulsations.
10. **Implémentation UE5 :** volume `ligne` depuis un foyer.

### NYR-02 — Pulsation du sceau
1. **Identité :** le sceau enfoui pulse, et trois fronts concentriques se propagent.
2. **Déclenchement :** il rythme le cycle. C'est l'horloge des foyers.
3. **Comportement :** trois fronts concentriques (v1.0).
4. **Télégraphie :** le battement visible au sol. Rythme constant (v1.0).
5. **Zone :** trois anneaux.
6. **Conséquences :** dégâts moyens. Chaque pulsation fait aussi grandir les foyers d'un palier.
7. **Contre-jeu :** traverser entre deux fronts, ou rejoindre une dalle sèche (v1.0).
8. **Variantes :** les fronts partent du sceau, au centre, et non des foyers. C'est plus lisible.
9. **Enchaînements :** premier temps de NYR-12.
10. **Implémentation UE5 :** volumes `anneau`. Événement `pulsation` qui fait grandir les foyers.

**Note anti-doublon :** les anneaux de Nérissa sont limités par l'eau, et la cloche de Grisebrume suit un rythme de trois battements. La pulsation de Nyrathos **fait grandir le terrain** : ses anneaux changent la carte.

### NYR-03 — Terre affamée
1. **Identité :** le sol se déforme et ralentit.
2. **Déclenchement :** joueur immobile près d'un foyer.
3. **Comportement :** fissure, puis zone de ralentissement à périmètre fixe (v1.0).
4. **Télégraphie :** la fissure.
5. **Zone :** zone fixe.
6. **Conséquences :** ralentissement, sans jamais supprimer l'esquive (v1.0).
7. **Contre-jeu :** quitter avant la fermeture, ou utiliser le bassin de purge (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** prépare NYR-04.
10. **Implémentation UE5 :** zone de ralentissement, qui laisse l'esquive possible.

### NYR-04 — Racines en arche
1. **Identité :** deux racines dressées en arche, qui claquent vers le centre.
2. **Déclenchement :** joueur au centre d'un espace entre deux foyers.
3. **Comportement :** deux impacts décalés (v1.0).
4. **Télégraphie :** l'arche qui se forme.
5. **Zone :** deux impacts successifs.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** passer derrière la première après son impact, ou sortir (v1.0).
8. **Variantes :** les impacts ne sont jamais simultanés (v1.0).
9. **Enchaînements :** deuxième temps de NYR-12.
10. **Implémentation UE5 :** deux volumes successifs.

### NYR-05 — Sève noire
1. **Identité :** l'arbre qui saigne projette trois gouttes de sève.
2. **Déclenchement :** joueur à distance.
3. **Comportement :** trois gouttes sur des points marqués, puis des flaques temporaires (v1.0).
4. **Télégraphie :** les marques au sol.
5. **Zone :** trois flaques.
6. **Conséquences :** dégâts sur la durée, de durée fixe (v1.0).
7. **Contre-jeu :** éviter (v1.0).
8. **Variantes :** **PROPOSITION :** une flaque qui touche un foyer le fait grandir d'un palier. Le joueur peut placer les gouttes loin des foyers en se plaçant lui-même.
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** volumes `point_differe`.

### NYR-06 — Cultistes du bastion
1. **Identité :** deux cultistes canalisent une pulsation qui renforce une racine.
2. **Déclenchement :** phase II.
3. **Comportement :** canalisation depuis des points visibles (v1.0).
4. **Télégraphie :** un fil de lumière noire entre les cultistes et la racine.
5. **Zone :** celle de la racine renforcée.
6. **Conséquences :** une racine plus forte. Un seul binôme (v1.0).
7. **Contre-jeu :** interrompre un canaliseur, ou détruire la racine (v1.0).
8. **Variantes :** ils ne sont jamais présentés comme mauvais par nature (garde-fou sur Nyx). Ce sont des fidèles, sans jugement du texte.
9. **Enchaînements :** pendant une respiration.
10. **Implémentation UE5 :** deux PNJ qui canalisent, avec un lien vers un acteur racine.

### NYR-07 — Horreur corrompue
1. **Identité :** une horreur surgit d'une fissure et charge.
2. **Déclenchement :** phase II, jamais pendant une pulsation majeure (v1.0).
3. **Comportement :** fissure, rugissement, charge courte (v1.0).
4. **Télégraphie :** la fissure et le rugissement.
5. **Zone :** ligne.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir de l'axe, puis punir l'arrêt (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** troisième temps de NYR-12.
10. **Implémentation UE5 :** IA à une seule charge.

### NYR-08 — Nœud de corruption
1. **Identité :** une excroissance destructible sur un foyer.
2. **Déclenchement :** un foyer atteint sa taille maximale.
3. **Comportement :** condensation, puis l'excroissance devient destructible après deux battements (v1.0).
4. **Télégraphie :** l'excroissance qui gonfle.
5. **Zone :** aucune.
6. **Conséquences :** détruite, elle **élimine le foyer** (v1.2) et réduit la prochaine zone (v1.0).
7. **Contre-jeu :** la détruire, ou l'ignorer et garder ses dégâts pour le boss (v1.0).
8. **Variantes :** c'est **le choix central** du combat.
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** acteur nœud. Sa destruction retire le foyer.

### NYR-09 — Cercle qui s'agrandit
1. **Identité :** un foyer qui s'étend par paliers, comme le cercle que mesure Nyra.
2. **Déclenchement :** à chaque pulsation.
3. **Comportement :** le bord avance par paliers visibles (v1.0).
4. **Télégraphie :** les paliers marqués au sol.
5. **Zone :** le disque du foyer.
6. **Conséquences :** zone dangereuse persistante.
7. **Contre-jeu :** désactiver le foyer, ou franchir le bord avant le palier suivant (v1.0).
8. **Variantes :** la croissance est bornée (v1.0).
9. **Enchaînements :** il découle de NYR-02.
10. **Implémentation UE5 :** module `Foyers`.

### NYR-10 — Noyau sous la terre
1. **Identité :** il s'enfonce, et ses racines dessinent son trajet sous le sol.
2. **Déclenchement :** joueur loin de lui.
3. **Comportement :** enfoncement, puis sortie dans une zone ciblée (v1.0).
4. **Télégraphie :** la ligne de racines. La trajectoire est verrouillée au début (v1.0).
5. **Zone :** point de sortie.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** suivre la ligne et quitter le point de sortie (v1.0).
8. **Variantes :** il ressort de préférence près d'un foyer.
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** trajectoire figée.

### NYR-11 — Graine noire
1. **Identité :** le sceau au cœur pulse, et les racines convergent vers lui.
2. **Déclenchement :** fin de cycle.
3. **Comportement :** trois contractions, puis le noyau est exposé (v1.0).
4. **Télégraphie :** les racines qui convergent.
5. **Zone :** des lignes convergentes.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** éviter les racines, puis frapper après la troisième contraction (v1.0).
8. **Variantes :** moins il reste de foyers, plus l'exposition est longue. C'est la récompense du choix de NYR-08.
9. **Enchaînements :** grande fenêtre de punition.
10. **Implémentation UE5 :** durée d'exposition qui dépend du nombre de foyers.

### NYR-12 — La terre se souvient
1. **Identité :** pulsation, arche, horreur, noyau.
2. **Déclenchement :** phase III.
3. **Comportement :** le cycle final, avec des points fixes pour chaque cycle (v1.0).
4. **Télégraphie :** celle de chaque élément.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** viser l'horreur seulement si elle bloque la route sûre (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** noyau.
10. **Implémentation UE5 :** séquence composée.

## Structure (v1.0 précisée)

- **I, la graine noire (100–70 %) :** NYR-01, 02, 03, 05, 09. Trois foyers au plus, une grande zone saine (v1.0).
- **II, la terre affamée (70–38 %) :** NYR-04, 06, 07, 08. Quatre foyers au plus.
- **III, le rejeton s'éveille (38–0 %) :** NYR-10, 11, 12. Cinq foyers au plus. La purge n'est jamais obligatoire (v1.0).
- **Fin :** la quête Q052 progresse. Les foyers s'éteignent. Nyra mesurera la semaine suivante… le texte est à écrire par la narration. Rien n'est dit sur la nature de Nyx.

**À ARBITRER :**
- le module `Foyers` et ses plafonds ;
- la sève qui nourrit un foyer ;
- l'exposition qui dépend du nombre de foyers.
