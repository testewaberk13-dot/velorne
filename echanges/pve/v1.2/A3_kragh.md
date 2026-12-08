# LOT A — BOSS 003 : KRAGH, L'ALPHA BLANC — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.1. Les neuf patterns KRG-01 à KRG-09 sont conservés.

**Langage de combat :** un prédateur quadrupède qui **lit les déplacements** du joueur. Les autres boss frappent l'endroit où le joueur se trouve. Kragh vise l'endroit **où le joueur va être**. C'est sa signature exclusive : la mémoire courte de trajectoire (IV.1.7).

**Frontière avec Malvorak :** Kragh ne retient rien au-delà de la dernière seconde de mouvement. Il chasse l'élan du joueur, pas ses habitudes. L'adaptation aux habitudes sur toute la rencontre reste réservée à Malvorak.

## A3.1 Introduction et mise en scène (PROPOSITION v1.2)

Le joueur arrive sur le replat. Les traces de pattes sont fraîches, mais Kragh n'est pas là. Un premier hurlement lointain, puis Kragh **descend d'un rocher sur le côté**, toujours dans le champ de la caméra, sans attaque à l'atterrissage. Il tourne une fois autour du joueur à distance en reniflant, puis s'arrête face à lui. Ce tour sert de tutoriel muet : il montre ses quatre appuis, sa tête et sa queue. Le collier de cuir est visible sur le poitrail.

## A3.2 Mécanique transverse : la lecture de fuite (PROPOSITION v1.2, À ARBITRER)

Kragh calcule une **position prédite** du joueur à partir de sa vitesse pendant la dernière seconde, avec un horizon réglable.

- **Patterns concernés :** KRG-03 (charge), KRG-04 (bond) et KRG-08 (dérapage) visent la position prédite.
- **Elle est télégraphiée :** pendant l'anticipation, sa **tête et son regard pointent visiblement devant le joueur**, dans le sens de sa course, et non sur lui. Une option d'accessibilité affiche une petite trace de neige à l'endroit visé.
- **Elle est figée à l'engagement**, comme toutes les trajectoires.
- **Contre-jeu naturel :** s'arrêter, ou changer de cap juste avant l'engagement. Un joueur immobile est visé là où il est. Un joueur qui court en ligne droite se fait couper la route.
- **Plafond :** la prédiction ne dépasse jamais une distance maximale. Elle ignore une esquive déjà en cours : elle ne lit pas l'esquive, seulement la course.

Ce que le joueur apprend : **devant un prédateur, on ne fuit pas en ligne droite.** C'est la leçon de Kragh et elle ne se retrouve chez aucun autre boss.

## A3.3 Patterns approfondis

### KRG-01 — Morsure d'arrêt

1. **Identité :** la mâchoire qui claque devant le museau. Le prédateur qui fixe sa proie.
2. **Déclenchement :** joueur immobile, ou presque, devant le museau à courte portée.
3. **Comportement :** il fixe, baisse un peu la tête, entrouvre la mâchoire, et mord droit devant.
4. **Télégraphie :** tête basse et mâchoire entrouverte, avec un grondement court et bas. Ses yeux sont fixés sur le joueur, pas devant lui : c'est l'inverse de la lecture de fuite, donc une attaque « sur place ».
5. **Zone :** petit cône court devant la gueule. Pas de suivi pendant l'actif.
6. **Conséquences :** dégâts moyens et petit arrêt du déplacement du joueur (ralentissement bref, pas d'immobilisation).
7. **Contre-jeu :** esquive latérale, parade si le système le permet. Reculer droit est peu fiable, car la morsure gagne un peu de portée.
8. **Variantes :** en phase 2, elle sert de fin à KRG-09 quand le joueur a évité la charge du bon côté.
9. **Enchaînements :** peut suivre KRG-02. Jamais deux morsures de suite.
10. **Implémentation UE5 :** volume `cone` court sur l'os `Jaw`. Condition `vitesse_joueur_faible`. Statut `ralenti_bref` appliqué par `ApplyStatus`.

### KRG-02 — Balayage des griffes

1. **Identité :** une patte avant qui fauche au ras du sol.
2. **Déclenchement :** joueur collé au flanc avant (épaule), à courte portée.
3. **Comportement :** poids sur l'arrière, épaule avant soulevée, balayage latéral, patte plantée.
4. **Télégraphie :** épaule qui se soulève, griffes qui crissent sur la glace ou la roche au départ.
5. **Zone :** arc horizontal bas du côté de la patte, hauteur des chevilles aux genoux.
6. **Conséquences :** dégâts moyens et déséquilibre (petit recul).
7. **Contre-jeu :** **saut** (le balayage est bas), recul hors de l'arc, ou passage derrière l'épaule opposée.
8. **Variantes :**
   - en phase 2, c'est la branche « mauvais côté » de KRG-09 ;
   - sur la glace, la patte glisse après le coup : un peu plus de portée, mais une récupération plus longue.
9. **Enchaînements :** peut précéder KRG-01, ou KRG-05 si le joueur passe derrière.
10. **Implémentation UE5 :** volume `arc` bas sur `Paw_FL` ou `Paw_FR`, selon le côté du joueur. Requête `ArenaSurfaceQuery` au `Commit`, qui modifie `recuperation`.

### KRG-03 — Charge du blizzard

1. **Identité :** la course poitrail en avant, qui coupe la route de la proie.
2. **Déclenchement :** joueur à longue portée, surtout s'il court.
3. **Comportement :** recul de deux appuis, poitrail abaissé, grattement du sol, puis charge rectiligne vers la **position prédite** (A3.2), figée à l'engagement. Glissade et demi-tour lent à la fin.
4. **Télégraphie :** grattement du sol, et regard **en avant** du joueur s'il court. Bruit de neige projetée.
5. **Zone :** capsule de la largeur du corps, sur une ligne de longueur limitée.
6. **Conséquences :** dégâts élevés et renversement.
7. **Contre-jeu :** changer de cap ou s'arrêter juste avant l'engagement, puis esquive perpendiculaire. Utiliser un rocher choisi volontairement. Punir le flanc pendant la glissade.
8. **Variantes :**
   - **sur la glace :** glissade plus longue, plus de temps pour punir, mais la charge n'est pas plus rapide (v0.1) ;
   - **en phase 2 :** elle sert d'ouverture à KRG-09.
9. **Enchaînements :** suivie d'une récupération obligatoire, ou de KRG-09 en phase 2. Jamais de KRG-04 juste après.
10. **Implémentation UE5 :**
    - cible = `PredictPosition(vitesse_1s, horizon, distance_max)` au `Commit`, puis aucune correction ;
    - test du noyau : un joueur immobile est visé à sa position exacte, et la prédiction ne dépasse jamais la distance maximale.

### KRG-04 — Bond du prédateur

1. **Identité :** l'arrière-train qui s'abaisse et le saut en cloche sur la proie qui se croyait loin.
2. **Déclenchement :** joueur à portée moyenne qui s'éloigne, en particulier juste après une attaque courte de Kragh.
3. **Comportement :** arrière-train abaissé, tête alignée, bref grognement, bond en cloche vers la position prédite, puis réception lourde.
4. **Télégraphie :** l'ombre au sol et une projection de neige marquent la zone d'atterrissage dès l'engagement. Le grognement est bref et aigu, différent de celui de la morsure.
5. **Zone :** cercle d'impact limité à l'atterrissage. Aucun dégât pendant la trajectoire en l'air (v0.1).
6. **Conséquences :** dégâts élevés et petit souffle de neige autour de l'impact (recul sans dégâts au bord du cercle).
7. **Contre-jeu :** sortir de la zone d'ombre, puis revenir punir la réception. Changer de cap avant l'engagement fait tomber le bond à côté.
8. **Variantes :** en phase 2, il peut rebondir **une fois** vers le joueur si le premier bond a raté de loin. Le second bond a la même télégraphie complète. Jamais trois bonds.
9. **Enchaînements :** peut suivre KRG-01 ou KRG-02. Jamais suivi immédiat de KRG-03.
10. **Implémentation UE5 :** trajectoire balistique calculée au `Commit`. Volume `cercle` actif à l'atterrissage seulement. Décalque d'ombre posé dès le `Commit`. Rebond limité par le compteur `rebonds_max=1`.

### KRG-05 — Revers de queue

1. **Identité :** la queue lourde qui balaie l'arrière : on ne reste pas dans le dos de l'Alpha.
2. **Déclenchement :** joueur derrière les hanches pendant un court moment.
3. **Comportement :** bassin qui pivote, queue tendue du côté opposé, puis demi-cercle arrière.
4. **Télégraphie :** la queue qui se raidit et se lève. Le bassin bascule. Fouet de neige.
5. **Zone :** demi-cercle arrière bas.
6. **Conséquences :** dégâts moyens et forte poussée vers l'extérieur.
7. **Contre-jeu :** reculer hors du rayon, sauter, ou passer sur le flanc **opposé** au sens du coup. Ne pas esquiver vers la queue.
8. **Variantes :** en phase 2, il peut être suivi d'un demi-tour face au joueur, sans attaque.
9. **Enchaînements :** suit KRG-02 si le joueur est passé derrière. Jamais deux revers de suite.
10. **Implémentation UE5 :** volume `arc` arrière sur la chaîne d'os `Tail`. Condition `joueur_dans_cone_arriere` pendant `t_dos`.

### KRG-06 — Feinte de retraite

1. **Identité :** le loup qui recule en gardant les yeux sur toi… et revient d'un bond oblique quand tu t'engages.
2. **Déclenchement :** joueur qui enchaîne des attaques de mêlée de face. Cooldown et condition de distance (v0.1). Débloquée en phase 2.
3. **Comportement :** recul de quelques pas, poids bas. Si le joueur s'engage à portée, bond oblique et morsure de retour. Sinon il reprend sa position.
4. **Télégraphie :** **le poids reste bas**, ce qui distingue la feinte d'une vraie retraite (poids haut, tête tournée). Les oreilles restent dressées vers le joueur.
5. **Zone :** morsure de retour : petit cône depuis le côté du bond.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** ne pas poursuivre, attendre la morsure ou utiliser une attaque rapide à distance. Arc et sorts : la retraite est une fenêtre de tir.
8. **Variantes :** elle a un cooldown et ne s'applique jamais à toutes les attaques du joueur.
9. **Enchaînements :** après une morsure ratée, récupération longue.
10. **Implémentation UE5 :** pattern conditionnel sur l'événement `joueur_engage_melee_a_portee` pendant le recul. Deux branches : `bond_morsure` ou `reprise`. Le cooldown est inscrit dans le JSON.

### KRG-07 — Hurlement de territoire

1. **Identité :** l'Alpha relève le museau et réclame son territoire.
2. **Déclenchement :**
   - à la transition de phase (forcé) ;
   - ensuite, rarement, quand le joueur reste longtemps à distance ;
   - jamais deux fois par cycle de pression.
3. **Comportement :** immobilisation, museau relevé, inspiration, hurlement.
4. **Télégraphie :** le son monte avant le hurlement (v0.1), le poitrail se gonfle.
5. **Zone :** cercle de rayon moyen centré sur Kragh.
6. **Conséquences :** vacillement léger du joueur proche (perte de stabilité brève, pas d'étourdissement long), puis immunité temporaire au vacillement (v0.1). **PROPOSITION v1.2 :** pendant le hurlement, la neige se soulève sur une ligne de vent qui révèle la direction de sa prochaine charge.
7. **Contre-jeu :** sortir du rayon pendant l'inspiration, ou utiliser une défense adaptée. **Punir la longue respiration qui suit** : c'est la fenêtre la plus généreuse du combat.
8. **Variantes :** à la transition, pas de vacillement, seulement l'effet d'ambiance.
9. **Enchaînements :** peut précéder KRG-03, dont la direction est annoncée par la neige.
10. **Implémentation UE5 :** volume `cercle`, statut `vacille` avec une immunité ensuite. Paramètre `direction_charge_suivante` calculé au hurlement et utilisé si KRG-03 suit.

### KRG-08 — Dérapage des crocs

1. **Identité :** la glissade oblique qui finit sur un coup de crocs latéral. Le prédateur qui coupe l'angle.
2. **Déclenchement :** joueur qui se déplace latéralement autour de lui à portée moyenne (il tourne autour de Kragh).
3. **Comportement :** épaule tournée, patte plantée, glissade oblique vers la **position prédite** du joueur, puis morsure latérale.
4. **Télégraphie :** regard porté sur le côté visé (dans le sens de la course du joueur). La patte plantée fait jaillir la neige.
5. **Zone :** courbe limitée, puis petit cône latéral.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** inverser le sens de rotation juste avant l'engagement (la courbe tombe à vide), ou esquiver vers l'intérieur du virage.
8. **Variantes :** sur la glace, la glissade est plus longue, jamais plus rapide (v0.1).
9. **Enchaînements :** peut précéder KRG-05 si le joueur se retrouve derrière.
10. **Implémentation UE5 :** trajectoire courbe définie par trois points calculés au `Commit`. Prédiction plafonnée. Courbure maximale déclarée dans le JSON.

### KRG-09 — Chasse de l'Alpha

1. **Identité :** l'Alpha tourne autour de sa proie, s'arrête, puis fond sur elle.
2. **Déclenchement :** phase 2, pattern signature, fréquence plafonnée.
3. **Comportement :**
   - cercle autour du joueur, puis courte pause ;
   - charge courte vers la position prédite ;
   - si le joueur évite du mauvais côté (vers les pattes avant), KRG-02 ;
   - sinon, KRG-01.
   - **Trois actions au maximum** (v0.1).
4. **Télégraphie :**
   - pause et épaules abaissées avant la charge ;
   - avant la troisième action, sa tête se tourne vers la branche choisie : vers le joueur pour la morsure, vers l'épaule pour les griffes.
5. **Zone :** celles des patterns réutilisés.
6. **Conséquences :** celles des patterns réutilisés.
7. **Contre-jeu :** pendant le cercle, ne pas courir dans le même sens que lui (sinon la prédiction le favorise). S'arrêter, puis esquiver la charge vers l'arrière de son corps. Ne pas attaquer avant la fin.
8. **Variantes :** si le joueur reste parfaitement immobile pendant le cercle, la charge le vise exactement et il peut l'éviter d'une esquive simple. C'est la réponse « froide » au prédateur.
9. **Enchaînements :** fin de séquence, puis respiration forcée (souffle visible). Il reste punissable.
10. **Implémentation UE5 :**
    - séquence à états `Cercle → Pause → Charge → Branche` ;
    - branche choisie au `Hit_Close` de la charge selon le côté du joueur par rapport au corps ;
    - test du noyau : au plus trois actions, et la branche est annoncée au moins au minimum de lecture.

## A3.4 Structure du combat

### Phase 1 — Le territoire de l'Alpha (environ 100 à 60 %)

- **Pool :** KRG-01, 02, 03, 04, 05.
- **Lecture de fuite :** active, avec un horizon court.
- **Leçon :** lire les appuis, et découvrir que courir droit est puni.
- **Respiration :** il tourne à distance en reniflant.

### Transition — Le hurlement (v0.1 conservée)

Il recule au centre, regarde le collier, hurle (KRG-07 sans vacillement). Aucun effet surnaturel du sceau n'est affirmé.

### Phase 2 — La chasse sans retraite (environ 60 à 0 %)

- **Pool :** tout le kit.
- **Lecture de fuite :** horizon un peu plus long, mais avec le même plafond.
- **Rythme :** les temps morts raccourcissent, les récupérations restent.
- **Météo :** rafales plus fortes. Elles ne masquent jamais les télégraphes.

### Combinaisons proposées

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| L'arrêt | KRG-02 → KRG-01 | Ne pas rester au flanc avant | Après la morsure |
| Le contournement puni | KRG-02 → KRG-05 | Ne pas finir derrière lui | Après le revers |
| La route coupée | KRG-07 → KRG-03 | Lire la ligne de neige | Pendant la glissade |
| La retraite piégée | KRG-06 → morsure | Ne pas poursuivre | Après une morsure ratée |
| La chasse | KRG-09 | Rester froid, s'arrêter | Respiration finale |

**Interdits :**
- KRG-03 → KRG-04 ;
- plus d'un rebond ;
- deux hurlements par cycle de pression ;
- une charge déclenchée pendant que le joueur se relève.

### Sbires

La v0.1 recommande un duel seul. La v1.2 le confirme pour la lisibilité de la lecture de fuite. **À ARBITRER après prototype.**

### Conclusion (PROPOSITION v1.2)

Kragh tombe sur le flanc, haletant, et sa respiration ralentit. Le collier glisse sur la neige. Il ne se relève pas. Le joueur peut ramasser le collier : un sceau noir semblable à une médaille offerte. Rien n'est révélé sur celui qui l'a offert.

## A3.5 Contrôle qualité

- Lecture de fuite **télégraphiée** (regard en avant), **figée** à l'engagement, **plafonnée**, et sans lecture des touches.
- Elle est distincte de Malvorak : aucune mémoire au-delà d'une seconde.
- **À ARBITRER :** la lecture de fuite modifie la cible de trois patterns existants. C'est une nouvelle règle de système pour Kragh.
