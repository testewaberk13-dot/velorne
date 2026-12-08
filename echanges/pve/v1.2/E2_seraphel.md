# 017 — SÉRAPHEL, GARDIEN DES ÎLES D'AETHER

**Langage de combat :** la géométrie verticale et le temps visible. Le **cadran** est le chef d'orchestre du combat : son aiguille inversée annonce l'ordre des séquences (v1.0), sans que son origine soit expliquée.

**Mystères (v1.0) :**
- la nature d'Aether ;
- le rôle de l'île noire ;
- le sens du cadran ;
- la fonction de la Couronne d'Aube.

Séraphel n'est pas omniscient. Son indice final désigne **une direction**, pas une révélation.

**Introduction (PROPOSITION v1.2) :** le cadran monumental est arrêté. Séraphel est immobile au-dessus, ailes repliées, comme une statue de veille. Le joueur pose le pied sur la plateforme centrale. L'aiguille inversée avance d'un cran **à rebours**, avec un son de mécanisme. Séraphel ouvre les ailes. Le joueur a appris en silence que **le cadran bouge avant le gardien**.

## Module `Cadran` (précision UE5, PROPOSITION v1.2)

- Le cadran a des **secteurs** et une **aiguille**. Chaque cran de l'aiguille (en sens inverse) annonce l'étape suivante : quel secteur, quelle ancre, quelle passerelle.
- **Règle de lecture : l'aiguille montre toujours l'étape suivante, jamais l'étape en cours.** Le joueur a donc toujours un temps d'avance.
- **Option d'accessibilité :** le secteur annoncé est répété en surbrillance au sol.
- **Trois hauteurs :** plateformes haute, médiane et basse. Une route de retour vers la plateforme centrale existe toujours (v1.0).
- **Test du noyau :** chaque étape est annoncée au moins un cran avant son exécution.

## Patterns

### SER-01 — Descente du gardien
1. **Identité :** il s'élève, replie les ailes et plonge.
2. **Déclenchement :** joueur seul sur une plateforme.
3. **Comportement :** il s'élève, plonge, et son ombre fixe la zone d'arrivée (v1.0).
4. **Télégraphie :** l'ombre.
5. **Zone :** cercle d'ombre.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir du cercle, puis punir l'atterrissage et les ailes (v1.0).
8. **Variantes :** désactivé pendant SER-06 (v1.0).
9. **Enchaînements :** premier temps de SER-12.
10. **Implémentation UE5 :** trajectoire figée et volume `cercle`.

### SER-02 — Pendule du cadran *(nouveau ; remplace « Onde de parvis », qui doublait MOR-03)*

**DÉCISION DU CRÉATEUR, 8 décembre 2026 :** mécanique en double remplacée par une création nouvelle. L'ancien texte reste dans la partie II, pour l'historique.

1. **Identité :** le grand pendule de l'horloge arrêtée se libère et balaie le parvis à période constante.
2. **Déclenchement :** phase I et au-delà, quand Séraphel est en vol, hors du contact.
3. **Comportement :** le pendule se lève, puis balaie un arc qui traverse deux plateformes, aller et retour, pendant un nombre fixe d'oscillations. Ensuite il s'arrête.
4. **Télégraphie :** le pendule qui remonte et l'arc dessiné à l'avance sur le dallage. Un tic-tac régulier donne la période, et l'aiguille inversée avance d'un cran avant la libération.
5. **Zone :** l'arc du pendule, à hauteur du torse.
6. **Conséquences :** dégâts élevés et forte poussée, jamais hors de l'arène.
7. **Contre-jeu :** compter la période et traverser juste après un passage, se tenir hors de l'arc, ou changer de hauteur.
8. **Variantes :** en phase III, la période raccourcit, mais elle reste constante pendant tout le balayage.
9. **Enchaînements :** pendant le pendule, Séraphel ne fait que SER-07 ou une respiration. Jamais deux attaques de zone en même temps.
10. **Implémentation UE5 :** acteur pendule avec une oscillation déterministe (période dans le JSON) et un volume `capsule` attaché à la lentille.

### SER-03 — Aiguille inversée
1. **Identité :** le cadran tourne d'un cran, et trois secteurs s'allument dans l'ordre de l'impulsion.
2. **Déclenchement :** milieu de cycle.
3. **Comportement :** trois secteurs successifs (v1.0).
4. **Télégraphie :** l'aiguille. L'ordre ne change plus après le signal (v1.0).
5. **Zone :** trois secteurs.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** se placer sur un secteur déjà traversé, ou sur la plateforme centrale protégée (v1.0).
8. **Variantes :** en phase III, la plateforme centrale n'est plus protégée qu'au premier secteur.
9. **Enchaînements :** deuxième temps de SER-12.
10. **Implémentation UE5 :** module `Cadran`, trois volumes de secteur.

### SER-04 — Passerelle orbitale
1. **Identité :** une passerelle pivote autour du cadran.
2. **Déclenchement :** phase II.
3. **Comportement :** pivot, et l'accès change (v1.0).
4. **Télégraphie :** le rail s'illumine (v1.0).
5. **Zone :** aucune.
6. **Conséquences :** des routes changent. Le joueur n'est jamais emporté de force (v1.0).
7. **Contre-jeu :** anticiper et garder une route de repli (v1.0).
8. **Variantes :** son pivot est annoncé par l'aiguille un cran à l'avance.
9. **Enchaînements :** troisième temps de SER-12.
10. **Implémentation UE5 :** acteur passerelle. Le noyau vérifie la connexité.

### SER-05 — Gardien éveillé
1. **Identité :** une ancre s'allume et un gardien d'Aether se matérialise lentement.
2. **Déclenchement :** phase II, aucun gardien actif.
3. **Comportement :** longue stabilisation (v1.0).
4. **Télégraphie :** l'ancre qui s'allume.
5. **Zone :** celle du gardien.
6. **Conséquences :** un gardien au plus (v1.0).
7. **Contre-jeu :** interrompre l'ancre, ou neutraliser le gardien (v1.0).
8. **Variantes :** l'ancre interrompue reste éteinte jusqu'au prochain cycle.
9. **Enchaînements :** pendant une récupération de Séraphel.
10. **Implémentation UE5 :** acteur ancre interruptible.

### SER-06 — Golem céleste, rempart
1. **Identité :** un golem projette un bouclier en ligne sur une plateforme.
2. **Déclenchement :** phase II.
3. **Comportement :** bouclier en ligne, sans poursuite (v1.0).
4. **Télégraphie :** le golem qui se plante.
5. **Zone :** ligne de bouclier qui bloque.
6. **Conséquences :** une route bloquée.
7. **Contre-jeu :** contourner, ou détruire le noyau dorsal (v1.0).
8. **Variantes :** pas de SER-01 pendant ce temps (v1.0).
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** acteur golem avec un volume de blocage et un point faible dorsal.

### SER-07 — Trois hauteurs
1. **Identité :** trois frappes verticales : haute, médiane, basse.
2. **Déclenchement :** joueur sur une plateforme de niveau.
3. **Comportement :** trois frappes successives (v1.0).
4. **Télégraphie :** l'orientation des ailes et la lueur de la plateforme (v1.0).
5. **Zone :** une plateforme par frappe.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** rester sur un niveau non annoncé, et se déplacer après chaque frappe (v1.0).
8. **Variantes :** la troisième frappe laisse une longue récupération (v1.0).
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** trois volumes de plateforme.

### SER-08 — Horloge arrêtée
1. **Identité :** le cadran se fige, et seul le secteur encore mobile est dangereux.
2. **Déclenchement :** phase II ou III.
3. **Comportement :** deux secteurs figés, et une impulsion sur le secteur restant (v1.0).
4. **Télégraphie :** l'arrêt du cadran **est** le télégraphe (v1.0). Le son du mécanisme s'arrête.
5. **Zone :** un secteur.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** se placer hors de la ligne du secteur mobile (v1.0).
8. **Variantes :** c'est la seule exception à la règle « l'aiguille montre l'étape suivante » : ici, **l'absence de mouvement** annonce l'attaque.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** module `Cadran` en état `arrete`.

### SER-09 — Chute des dalles
1. **Identité :** deux dalles se détachent et tombent, puis deviennent des rampes.
2. **Déclenchement :** phase III.
3. **Comportement :** fissure, chute sur des zones fixes (v1.0).
4. **Télégraphie :** la fissure lumineuse.
5. **Zone :** deux zones.
6. **Conséquences :** dégâts élevés. Les dalles deviennent de nouvelles routes (v1.0).
7. **Contre-jeu :** quitter les marques.
8. **Variantes :** aucun piège de progression (v1.0).
9. **Enchaînements :** il ouvre de nouvelles routes pour SER-12.
10. **Implémentation UE5 :** acteurs rampes créés.

### SER-10 — Ordre des quatre ancres
1. **Identité :** quatre ancres s'activent tour à tour, chacune libère une onde courte.
2. **Déclenchement :** phase III.
3. **Comportement :** activation successive (v1.0).
4. **Télégraphie :** l'ordre lumineux, plus l'aiguille un cran à l'avance.
5. **Zone :** quatre ondes courtes.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** suivre l'ordre, se placer près de la dernière ancre, puis punir (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** quatre volumes `anneau`.

### SER-11 — Garde céleste
1. **Identité :** en vol stationnaire, il dresse un bouclier directionnel.
2. **Déclenchement :** il a subi beaucoup de dégâts d'un même côté.
3. **Comportement :** bouclier directionnel (v1.0).
4. **Télégraphie :** le cadran indique le côté protégé (v1.0).
5. **Zone :** aucune.
6. **Conséquences :** un côté est protégé.
7. **Contre-jeu :** changer d'angle, interrompre l'ancre correspondante, ou attendre (v1.0).
8. **Variantes :** il ne couvre jamais tout le corps (v1.0).
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** arc de protection.

### SER-12 — Dernière veille
1. **Identité :** descente, aiguille, passerelle, ancre.
2. **Déclenchement :** phase III.
3. **Comportement :** les quatre étapes (v1.0).
4. **Télégraphie :** chaque étape est annoncée avant la précédente (v1.0), ce qui correspond exactement à la règle du `Cadran`.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** planifier la route, puis interrompre l'ancre ou survivre à la dernière onde (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** grande fenêtre de punition.
10. **Implémentation UE5 :** séquence pilotée par le `Cadran`.

## Structure (v1.0 conservée, précisée)

- **I, la veille immobile (100–70 %) :** SER-01, 02, 03, 07. Les plateformes sont fixes. Le joueur apprend le cadran.
- **II, les aiguilles s'éveillent (70–36 %) :** SER-04, 05, 06, 08.
- **III, le dernier gardien (36–0 %) :** SER-09, 10, 11, 12. Séraphel revient au contact après chaque cycle (v1.0).
- **Respiration :** le cadran revient à sa position d'origine, avec un son de remontoir, et Séraphel plane sans attaquer.
- **Fin (v1.0) :** le dernier gardien désigne l'île noire au sud-est. C'est une direction, pas une explication.
