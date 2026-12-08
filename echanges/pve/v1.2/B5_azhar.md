# LOT B — BOSS 011 : AZHAR, DJINN DES MIRAGES — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.2. Ses codes AZH-01 à AZH-10 et ses mécaniques de base (lampe, vrai corps, eau illusoire, doubles) sont conservés.

**Doublon avec Zahrak — VALIDÉ par le créateur le 8 décembre 2026, refonte appliquée :** huit patterns d'Azhar portent exactement les noms de patterns de Zahrak (ZAH-01 à ZAH-08), et plusieurs ont le même principe : courbe de sable, double coupe, pas de mirage, estoc de scorpion, voile, lame du sol, faux horizon, sentence. La consigne du créateur interdit de donner les mêmes mécaniques à plusieurs boss sous des noms différents. *A fortiori*, c'est aussi interdit sous les **mêmes** noms.

**Proposition :** garder les codes AZH-xx, remplacer les huit noms en double et recentrer chaque pattern sur l'identité propre d'Azhar. Le texte v0.2 reste dans la partie II du dossier (historique conservé) ; rien n'est effacé. **Refonte validée par le créateur le 8 décembre 2026.**

| Code | Nom v0.2 (doublon de Zahrak) | Nom proposé v1.2 |
|---|---|---|
| AZH-01 | Croissant de dune | Souffle de la lampe |
| AZH-02 | Double entaille des caravanes | Parole double |
| AZH-03 | Pas du mirage | Retour à la lampe |
| AZH-04 | Piqûre du scorpion | Le scorpion qu'il raconte |
| AZH-05 | Voile de sable | Rideau de sel |
| AZH-06 | Lame enfouie | Sillon menteur |
| AZH-07 | Faux horizon | L'eau qu'il offre |
| AZH-08 | Sentence du Sultan | Jugement de la lampe |
| AZH-09 | Les témoins de sable | *(nom conservé)* |
| AZH-10 | Le désert sans horizon | *(nom conservé)* |

**Langage de combat :** le djinn **qui ment** (titre de la quête Q028). Zahrak trompe sur sa **position**, avec un seul leurre inoffensif et sans jamais mentir dans un télégraphe. Azhar ment dans ses **télégraphes** eux-mêmes : certaines zones annoncées sont fausses. **La lampe ne ment jamais** : c'est la règle du combat.

## B5.1 Introduction (PROPOSITION v1.2)

Au bord du bassin de sel asséché, un voyageur boit à une flaque trop régulière, puis s'effondre doucement : l'eau était un mirage, il n'est qu'endormi (à arbitrer avec la narration). Azhar apparaît, assis dans l'air, la lampe de cuivre à la main. Il offre de l'eau au joueur d'un geste. Une flaque apparaît devant le joueur, et son reflet ne bouge pas. Puis le djinn rit et le combat commence. Le joueur a appris en silence le premier indice : **un reflet immobile est un mensonge**.

## B5.2 Mécanique transverse : le mensonge et la lampe (PROPOSITION v1.2, À ARBITRER)

- **Phase 1 :** Azhar ne ment pas. Chaque télégraphe est vrai. Le joueur apprend les formes.
- **Phase 2 :** une partie des télégraphes sont des **mensonges**. Ce sont des zones ou des trajectoires dessinées qui ne font aucun dégât.
- **La lampe dit la vérité :** sa flamme **penche vers les vraies zones** et prend leur couleur (option d'accessibilité : un symbole). La flamme ne se dédouble jamais (v0.2).
- **Règles d'équité :**
  - toujours au moins **un vrai télégraphe** visible ;
  - les mensonges ne masquent jamais une vraie zone ;
  - un mensonge et une vérité ne se superposent jamais au même endroit ;
  - aucune vraie zone n'est sans télégraphe.
- **Récompense :** un joueur qui ignore les mensonges garde sa position et son rythme d'attaque. Un joueur qui esquive tout reste en sécurité, mais perd du temps.
- **Puits de sel (PROPOSITION, À ARBITRER avec la narration) :** verser une poignée de sel dans le puits du bord de l'arène, selon la coutume des caravaniers (source), dissipe les mensonges pendant un moment. Ce n'est jamais obligatoire.

Implémentation : chaque volume a le drapeau `vrai` ou `mensonge`. Un mensonge n'a pas de collision de dégâts. L'orientation de la lampe est calculée vers le barycentre des volumes vrais. Le noyau vérifie qu'il y a au moins un vrai volume par télégraphe à mensonges.

## B5.3 Patterns approfondis

### AZH-01 — Souffle de la lampe *(nom proposé ; v0.2 : Croissant de dune)*

1. **Identité :** il souffle sur la lampe, et une lame de sable courbe en sort.
2. **Déclenchement :** joueur à distance moyenne.
3. **Comportement :** souffle, puis projectile courbe qui ne corrige pas sa trajectoire (v0.2).
4. **Télégraphie :** la ligne de grains en suspension dessine la courbe (v0.2). La flamme de la lampe s'étire dans le sens du lancer.
5. **Zone :** trajectoire courbe.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** esquiver hors de la courbe.
8. **Variantes :** en phase 2, deux courbes sont dessinées, et la lampe penche vers la vraie.
9. **Enchaînements :** début possible de AZH-10.
10. **Implémentation UE5 :** projectile sur courbe de Bézier fixée au `Commit`. Une seconde courbe `mensonge` en phase 2.

### AZH-02 — Parole double *(nom proposé ; v0.2 : Double entaille des caravanes)*

1. **Identité :** deux lames successives, venant d'angles différents (v0.2). La seconde peut être un mensonge.
2. **Déclenchement :** joueur qui a esquivé AZH-01.
3. **Comportement :** une première lame, rotation des épaules, une seconde lame d'un autre angle (v0.2).
4. **Télégraphie :** la rotation des épaules, et la flamme qui confirme ou non la seconde.
5. **Zone :** deux trajectoires.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** réévaluer la direction (v0.2) et regarder la lampe.
8. **Variantes :** en phase 1, les deux lames sont vraies.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** deux projectiles. Drapeau `mensonge` possible sur le second en phase 2.

### AZH-03 — Retour à la lampe *(nom proposé ; v0.2 : Pas du mirage)*

1. **Identité :** le djinn se dissout et réapparaît là où sa lampe l'appelle.
2. **Déclenchement :** joueur au contact pendant un moment, ou au début d'une séquence.
3. **Comportement :** déplacement instantané vers un point marqué par un tourbillon (v0.2), toujours un des points de lampe fixes de l'arène.
4. **Télégraphie :** le tourbillon d'arrivée est visible avant le départ (v0.2). Jamais derrière le joueur sans signal directionnel (v0.2).
5. **Zone :** aucune.
6. **Conséquences :** il change de position.
7. **Contre-jeu :** apprendre les points de lampe fixes (trois à cinq dans l'arène), et s'y rendre à l'avance.
8. **Variantes :** c'est **le seul boss du lot à se téléporter**. Zahrak, lui, se déplace toujours de façon continue.
9. **Enchaînements :** précède la plupart des attaques à distance.
10. **Implémentation UE5 :** points nommés `Lampe_Point_*`. Téléportation précédée d'un effet visuel d'arrivée pendant au moins le minimum de lecture.

### AZH-04 — Le scorpion qu'il raconte *(nom proposé ; v0.2 : Piqûre du scorpion)*

1. **Identité :** il raconte une histoire de scorpion, et le scorpion de sable surgit.
2. **Déclenchement :** joueur loin d'Azhar.
3. **Comportement :** une forme de scorpion frappe en ligne depuis un point marqué, puis se dissipe (v0.2).
4. **Télégraphie :** la queue qui se redresse (v0.2). Azhar mime le geste avec la main.
5. **Zone :** ligne depuis le point marqué.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sortir de la ligne, ou frapper le scorpion avant la piqûre (il se dissipe en un coup).
8. **Variantes :** en phase 2, deux scorpions, dont un ment (la lampe tranche).
9. **Enchaînements :** pendant que le joueur poursuit Azhar.
10. **Implémentation UE5 :** acteur temporaire avec un seul volume `ligne`, une durée de vie, et un drapeau `mensonge`.

### AZH-05 — Rideau de sel *(nom proposé ; v0.2 : Voile de sable)*

1. **Identité :** un rideau de sel blanc qui coupe la vue, sauf sur la lampe.
2. **Déclenchement :** phase 2, ou quand le joueur est très proche.
3. **Comportement :** le rideau traverse une partie de l'arène (v0.2).
4. **Télégraphie :** le rideau se lève depuis le bassin de sel.
5. **Zone :** aucune. Le rideau ne masque jamais un télégraphe (v0.2).
6. **Conséquences :** visibilité réduite. La lampe reste visible à travers.
7. **Contre-jeu :** se placer derrière un pilier, ou suivre la lampe.
8. **Variantes :** **PROPOSITION :** pendant le rideau, les mensonges sont plus nombreux, mais toujours au moins un vrai télégraphe.
9. **Enchaînements :** il prépare AZH-09.
10. **Implémentation UE5 :** particules. La lampe a un matériau toujours visible à travers.

### AZH-06 — Sillon menteur *(nom proposé ; v0.2 : Lame enfouie)*

1. **Identité :** des sillons se creusent dans le sol, et une lame remonte de l'un d'eux.
2. **Déclenchement :** joueur immobile.
3. **Comportement :** un sillon annoncé, délai fixe, une lame remonte (v0.2).
4. **Télégraphie :** le sillon (v0.2).
5. **Zone :** ligne au sol.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** déplacement latéral.
8. **Variantes :** en phase 2, trois sillons, dont un ou deux vrais. La lampe penche.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** volumes `ligne` différés, avec un drapeau `mensonge`.

### AZH-07 — L'eau qu'il offre *(nom proposé ; v0.2 : Faux horizon)*

1. **Identité :** des points d'eau illusoires. Un seul secteur devient dangereux.
2. **Déclenchement :** moitié de cycle de pression.
3. **Comportement :** deux ou trois points d'eau apparaissent, et un seul secteur devient dangereux (v0.2).
4. **Télégraphie :** les faux points ont un reflet immobile et pas de vaguelettes (v0.2).
5. **Zone :** le secteur réel.
6. **Conséquences :** dégâts moyens. Le joueur n'est jamais obligé de boire ni de s'approcher (v0.2).
7. **Contre-jeu :** lire les reflets.
8. **Variantes :** c'est la forme « eau » du mensonge, cohérente avec la source (« il fait boire l'eau de ses mirages »).
9. **Enchaînements :** pendant AZH-10.
10. **Implémentation UE5 :** points d'eau sur des emplacements prédéfinis. Matériau de reflet animé seulement pour le vrai.

### AZH-08 — Jugement de la lampe *(nom proposé ; v0.2 : Sentence du Sultan)*

1. **Identité :** la lampe immobile se charge, puis frappe un secteur d'une colonne de sable.
2. **Déclenchement :** joueur à distance, après un mensonge déjoué. Le djinn est vexé.
3. **Comportement :** immobilisation de la lampe, puis rayon ou colonne sur un secteur (v0.2).
4. **Télégraphie :** la lampe charge et le secteur est marqué (v0.2). Ce pattern ne ment **jamais**, car c'est la lampe elle-même qui frappe.
5. **Zone :** secteur.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir du secteur, ou interrompre la charge (non obligatoire, v0.2).
8. **Variantes :** si la charge est interrompue, la lampe tombe un instant et Azhar est exposé.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** sous-temps de charge interruptible. Le volume est toujours `vrai` (règle du noyau).

### AZH-09 — Les témoins de sable

1. **Identité :** des doubles rejouent une attaque déjà vue, avec un léger décalage (v0.2).
2. **Déclenchement :** phase 2.
3. **Comportement :** deux doubles au plus, plus le vrai Azhar. Chacun rejoue une attaque connue (v0.2).
4. **Télégraphie :** seul le vrai Azhar porte la lampe stable (v0.2).
5. **Zone :** celles des attaques rejouées.
6. **Conséquences :** **PROPOSITION :** les attaques des doubles sont des mensonges (sans dégâts). Seule celle du vrai Azhar blesse. Cela rend la règle unique : **tout ce qui ne vient pas de la lampe ment**.
7. **Contre-jeu :** trouver la lampe et esquiver seulement son attaque.
8. **Variantes :** si le créateur préfère des doubles qui blessent (v0.2), leurs volumes restent séparés et nommés (v0.2).
9. **Enchaînements :** fin de AZH-10.
10. **Implémentation UE5 :** acteurs doubles qui partagent les patterns, avec le drapeau `mensonge` par défaut.

### AZH-10 — Le désert sans horizon

1. **Identité :** la grande illusion : réapparition, lame, puis eau ou témoins (v0.2).
2. **Déclenchement :** phase 2, au plus une fois par cycle de pression.
3. **Comportement :** AZH-03, puis AZH-01 ou AZH-02, puis AZH-07 ou AZH-09 (v0.2).
4. **Télégraphie :** celle de chaque élément.
5. **Zone :** celles des éléments.
6. **Conséquences :** une seule séquence de doubles à la fois (v0.2).
7. **Contre-jeu :** suivre la lampe du début à la fin.
8. **Variantes :** à la fin, il **rappelle sa lampe** et s'expose (v0.2). C'est la grande fenêtre de punition.
9. **Enchaînements :** fin.
10. **Implémentation UE5 :** séquence composée.

## B5.4 Structure du combat

- **Phase I, le maître des routes (100–65 %) :** AZH-01 à AZH-08, **sans mensonge** et sans doubles offensifs (v0.2). Le joueur apprend les points de lampe.
- **Transition, la lampe s'éveille (v0.2) :** la flamme devient plus intense. **PROPOSITION :** la flamme penche pour la première fois vers le joueur, puis se redresse. C'est le tutoriel muet de la règle de la lampe.
- **Phase II, le désert sans horizon (65–0 %) :** mensonges, AZH-09 et AZH-10.

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| La conversation | AZH-01 → AZH-02 | Regarder la lampe | Après la parole double |
| L'histoire | AZH-03 → AZH-04 | Points de lampe | Scorpion dissipé |
| Le jugement | Mensonge déjoué → AZH-08 | Interrompre la charge | Lampe tombée |
| La grande illusion | AZH-10 | Tout | Lampe rappelée |

**Conclusion (PROPOSITION v1.2) :** Azhar se dissipe en sable. La lampe tombe et roule, toujours scellée de cire noire au cercle brisé. Elle n'est **pas** confondue avec la lampe vide à demi enterrée, ni expliquée (v0.2, mystères). L'inscription « prisonnier d'Aether, libéré par Nyx » reste sans commentaire.

**À ARBITRER :**
- les **noms** proposés à la place des doublons ;
- le système du mensonge et de la lampe ;
- les doubles sans dégâts ;
- le puits de sel.
