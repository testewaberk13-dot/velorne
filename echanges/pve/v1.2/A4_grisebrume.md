# LOT A — BOSS 004 : MÈRE GRISEBRUME, REINE DU MARAIS — CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.1. Les neuf patterns MGR-01 à MGR-09 sont conservés.

**Langage de combat :** des gestes médicaux détournés en attaques. Chaque pattern est un geste de soin reconnaissable : examiner, recoudre, doser, cueillir, palper, ausculter, prescrire, administrer. La v1.2 renforce ce lien dans les télégraphes, sans renommer aucun pattern.

**Ce qui la distingue :**
- elle ne bondit pas comme Kragh, ne crée pas de doubles comme Zahrak, ne bloque pas comme Grakhul (v0.1, section 7) ;
- Ignaroth se lit par l'**outil** qu'il tient ; elle se lit par le **temps du geste**. Sa grammaire est un rythme, pas un objet.

## A4.1 Introduction et mise en scène (PROPOSITION v1.2)

Au bout des pilotis, la Cour des pilotis effondrés. Mère Grisebrume est penchée sur l'eau, de dos. Elle « soigne » quelque chose qu'on ne voit pas, en tordant un linge. Elle se retourne lentement, essuie ses mains sur ses tissus et incline la tête vers le joueur : c'est déjà le geste du Diagnostic (MGR-01), joué sans attaque. Le joueur comprend sans texte qu'elle **regarde avant d'agir**. Aucune réplique sur le remède ni sur le sceau.

## A4.2 Mécanique transverse : le geste en trois temps (PROPOSITION v1.2)

Toutes ses préparations longues suivent le même rythme de soin.

1. **Examiner** : elle regarde, palpe ou mesure. Ce temps n'est pas interruptible.
2. **Préparer** : elle mélange, trace ou noue. C'est le **geste fragile**. Un seuil de dégâts raisonnable l'interrompt et la fait chanceler.
3. **Administrer** : l'effet se produit. Il n'est plus interruptible.

**Règles de lecture :**
- l'interruption est **toujours** possible au deuxième temps et **jamais** ailleurs. Le joueur apprend une seule règle, valable pour MGR-04, MGR-07, MGR-08 et MGR-09 ;
- le deuxième temps a son propre son (verre ou fil qui grince) et sa propre posture (mains rapprochées du corps).

**Récompense :** une interruption au deuxième temps renverse la préparation à ses pieds. Une petite flaque **inoffensive pour le joueur** l'oblige à se déplacer, et elle chancelle. C'est la meilleure fenêtre de punition du combat.

Implémentation : un sous-temps nommé `preparer`, avec le drapeau `interruptible=true` et `seuil_interruption`. La règle du noyau interdit le drapeau sur tout autre sous-temps de ces patterns.

## A4.3 Patterns approfondis

### MGR-01 — Le diagnostic

1. **Identité :** la guérisseuse qui examine son patient. Tête inclinée, regard qui suit le joueur.
2. **Déclenchement :** début de combat (sans réponse), puis régulièrement entre deux préparations. C'est aussi le temps de respiration de ce boss.
3. **Comportement :** immobilisation et observation. Elle choisit ensuite **une seule** réponse selon la distance du joueur à la fin de l'observation : fiole lancée si le joueur est loin, poussée de son instrument s'il est proche (v0.1).
4. **Télégraphie :** tête inclinée et main levée comme pour prendre un pouls à distance, puis la main se ferme. Le choix est lisible avant la réponse : main vers la ceinture (fiole) ou vers l'instrument (poussée).
5. **Zone :**
   - fiole : petite zone d'impact au point visé au moment du lancer ;
   - poussée : courte ligne frontale.
6. **Conséquences :** dégâts faibles à moyens. La fiole laisse une petite flaque brève, qui compte dans le plafond de zones.
7. **Contre-jeu :** changer de distance pendant l'observation pour choisir la réponse qu'on préfère esquiver, puis esquiver.
8. **Variantes :** en phase 2, l'observation est plus courte, mais la main indique toujours le choix.
9. **Enchaînements :** peut précéder n'importe quelle préparation. Une seule réponse par diagnostic (v0.1).
10. **Implémentation UE5 :** sous-temps `observer`, choix au `Commit` selon la distance, deux branches nommées. Coût de pression bas : il sert de respiration active.

### MGR-02 — La suture rompue

1. **Identité :** le fil de suture tendu entre deux racines, qui coupe comme une lame.
2. **Déclenchement :** joueur à portée moyenne entre deux racines d'ancrage de l'arène.
3. **Comportement :** elle pique l'aiguille dans une racine, tire le fil, le fixe à une seconde racine, puis tend d'un coup sec. Le fil traverse sa ligne étroite (v0.1).
4. **Télégraphie :** le geste de couture (aiguille piquée, fil tiré) est très lisible. Le fil reste visible et brillant entre les deux points avant de se tendre. Son : grincement du fil.
5. **Zone :** ligne étroite entre deux points fixes. Aucun suivi.
6. **Conséquences :** impact et brève traction vers la ligne, sans immobilisation longue (v0.1).
7. **Contre-jeu :** sortir de la ligne sur le côté, la sauter si elle est basse, ou passer derrière elle pendant la préparation. Le fil rompu ouvre une fenêtre de punition.
8. **Variantes :** en phase 2, elle peut tendre **deux fils** en V depuis une racine commune. L'angle entre les fils laisse toujours une sortie, vérifiée par la route de sortie.
9. **Enchaînements :** peut suivre MGR-01. Jamais en même temps que MGR-07 : les lignes se croiseraient.
10. **Implémentation UE5 :** volume `ligne` entre deux points d'ancrage nommés de l'arène (`Ancre_Racine_*`). Variante V par `nb_fils=2` avec vérification de l'angle minimal. Statut `traction_breve`.

### MGR-03 — La décantation

1. **Identité :** la mesure goutte à goutte d'une préparation. Trois gouttes épaisses en arc.
2. **Déclenchement :** joueur à portée moyenne ou longue, peu de zones actives.
3. **Comportement :** elle débouche une fiole, compte trois gouttes en arc. Chaque goutte tombe à un point annoncé et forme une flaque temporaire.
4. **Télégraphie :** les points de chute s'assombrissent sur l'eau avant chaque goutte. Le compte est visible à son doigt : un, deux, trois.
5. **Zone :** trois petites flaques temporaires. Jamais sur tous les îlots (v0.1).
6. **Conséquences :** un léger statut de toxine, court, indiqué, qui disparaît en quittant la flaque.
7. **Contre-jeu :** lire les points, se déplacer avant l'impact, utiliser les espaces libres. Les flaques s'éteignent (v0.1).
8. **Variantes :** en phase 2, les gouttes peuvent tomber dans un ordre différent (gauche-droite ou droite-gauche), toujours annoncé par le doigt.
9. **Enchaînements :** jamais enchaînée avec MGR-04 d'une manière qui enferme (v0.1). Le directeur vérifie la route de sortie avant la troisième goutte.
10. **Implémentation UE5 :** trois volumes `point_differe` avec un décalage. Chaque flaque coûte une unité dans le plafond de zones. Si la troisième goutte casserait la route de sortie, elle est déplacée vers le point valide le plus proche.

### MGR-04 — La cueillette inversée

1. **Identité :** la cueilleuse qui plante au lieu de récolter : une capsule d'herbe qui éclot en plante griffue.
2. **Déclenchement :** joueur loin d'elle, ou joueur qui vient de détruire une capsule précédente (elle « replante »).
3. **Comportement :** selon le geste en trois temps :
   - **examiner :** elle tâte la terre d'un îlot ;
   - **préparer :** elle enfonce la capsule. C'est le geste fragile, interruptible ;
   - **administrer :** la capsule éclot plus tard et la plante balaie un secteur une seule fois.
4. **Télégraphie :** la capsule gonfle et palpite avant d'éclore. Un bourgeon visible indique le secteur du balayage.
5. **Zone :** petit secteur d'arc depuis la capsule, une seule fois.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :**
   - l'interrompre au deuxième temps ;
   - détruire la capsule avant l'éclosion (quelques coups) ;
   - ou quitter le secteur.
   - Choix de priorité : frapper le boss ou la capsule (v0.1).
8. **Variantes :** en phase 2, il peut y avoir deux capsules, mais jamais plus de deux à la fois. Aucune capsule sur l'îlot où se trouve le joueur.
9. **Enchaînements :** pas en même temps que MGR-03 sur le même îlot.
10. **Implémentation UE5 :** acteur `Capsule` avec des points de vie, une durée d'éclosion et un volume `arc` à l'éclosion. Plafond de deux capsules. Interruption au sous-temps `preparer`.

### MGR-05 — La main sous l'eau

1. **Identité :** la palpation détournée. Elle plonge la main dans l'eau comme pour prendre le pouls du marais, et une main racinaire surgit sous le joueur.
2. **Déclenchement :** joueur dans l'eau peu profonde ou au bord d'un îlot.
3. **Comportement :** main plongée, ride circulaire à la position du joueur **au moment du signal**, puis surgissement après un court délai (v0.1).
4. **Télégraphie :** son geste (deux doigts posés, comme pour un pouls) et la ride circulaire. Son : bulle grave.
5. **Zone :** cercle au point de la ride. Aucune correction.
6. **Conséquences :** dégâts moyens et petite projection.
7. **Contre-jeu :** se déplacer dès que la ride apparaît. Une esquive bien timée permet de frapper la main racinaire pendant son retrait.
8. **Variantes :** en phase 2, deux rides successives : la seconde se forme à la position du joueur au moment du **premier** surgissement. Le rythme est lisible : déplacement, puis encore déplacement.
9. **Enchaînements :** peut suivre MGR-03, en dehors des flaques.
10. **Implémentation UE5 :** volume `point_differe` posé au `Telegraph_Start` sur la position du joueur. La main racinaire est un acteur frappable pendant le retrait (petite récompense). En phase 2, `nb_rides=2`.

### MGR-06 — La cloche des noyés

1. **Identité :** l'auscultation détournée. Deux battements lents, puis un troisième, le cœur qui frappe trop fort.
2. **Déclenchement :** joueur à courte ou moyenne portée autour d'elle, ou plusieurs zones actives (elle « écoute » le marais).
3. **Comportement :** elle frappe la petite cloche à ses vêtements. Deux pulsations sans dégâts, puis une troisième plus forte qui lance une onde circulaire basse (v0.1).
4. **Télégraphie :** le rythme lui-même, deux battements de cœur, plus une vibration de manette en rythme. La troisième frappe est annoncée par sa main levée plus haut.
5. **Zone :** anneau bas qui s'élargit depuis elle.
6. **Conséquences :** dégâts moyens et déséquilibre.
7. **Contre-jeu :** sauter l'anneau au troisième battement, ou sortir du rayon. La parade parfaite annule, mais n'est jamais obligatoire (v0.1).
8. **Variantes :** en phase 2, le battement peut accélérer légèrement (rythme cardiaque qui s'emballe), en restant sur trois battements et dans un intervalle fixe et répétable.
9. **Enchaînements :** peut précéder MGR-07, la cloche servant de rythme au tracé.
10. **Implémentation UE5 :** volume `anneau` en expansion. Les trois temps sont dans le JSON. Variante d'accélération : bornée, avec le minimum de lecture vérifié pour l'intervalle du troisième battement.

### MGR-07 — L'ordonnance inachevée

1. **Identité :** l'ordonnance tracée au doigt sur l'eau. Trois marques qui, une fois signées, déclenchent une vague.
2. **Déclenchement :** joueur à distance. Pas plus d'une zone active.
3. **Comportement :** selon le geste en trois temps :
   - **examiner :** elle regarde le bassin ;
   - **préparer :** elle trace trois marques successives, chacune allumant un symbole au bord. Interruptible pendant tout le tracé ;
   - **administrer :** la vague relie les marques dans l'ordre de tracé (v0.1).
4. **Télégraphie :** chaque marque s'allume au bord du bassin, et le chemin de la vague se dessine en pointillés entre les marques. Le joueur voit la forme avant l'effet.
5. **Zone :** ligne brisée reliant trois points. Jamais toute l'arène (v0.1).
6. **Conséquences :** dégâts moyens et poussée le long de la vague.
7. **Contre-jeu :**
   - interrompre pendant le tracé (grande ouverture) ;
   - quitter le tracé ;
   - sauter la vague à un point bas.
8. **Variantes :**
   - en phase 2, elle peut tracer les marques dans un ordre inattendu, toujours visible ;
   - si elle est interrompue après deux marques, une vague courte relie seulement ces deux marques, avec dégâts réduits, puis elle chancelle.
9. **Enchaînements :** peut suivre MGR-06. Jamais en même temps que MGR-02.
10. **Implémentation UE5 :** trois sous-temps de tracé, tous dans `preparer`. Volume composite de segments entre les marques. Interruption partielle gérée par `marques_posees`.

### MGR-08 — L'échange de dose

1. **Identité :** la soignante qui change de dose entre deux patients. Elle pose un récipient et en va chercher un autre.
2. **Déclenchement :** joueur loin ou en retrait. Moins d'une zone active.
3. **Comportement :** elle pose un récipient sur un îlot et marche lentement vers un autre point. Elle ne peut pas attaquer pendant ce trajet (v0.1). Le trajet compte comme deuxième temps : si elle est interceptée, elle abandonne et fait une courte frappe défensive. Sinon elle obtient une préparation plus rapide pour sa prochaine fiole (v0.1).
4. **Télégraphie :** le récipient posé, sa marche lente et le regard fixé sur la destination.
5. **Zone :** la frappe défensive en cas d'interception : courte, frontale.
6. **Conséquences :** si elle réussit, sa prochaine attaque de fiole (MGR-01 fiole ou MGR-03) a une anticipation **plus courte, mais toujours au-dessus du minimum de lecture**.
7. **Contre-jeu :** l'intercepter, la frapper pendant le trajet, ou prendre position (v0.1).
8. **Variantes :** en phase 2, le récipient posé laisse une petite flaque à son départ, qui compte dans le plafond.
9. **Enchaînements :** après une réussite, MGR-03 a plus de chances de suivre. Après un échec, elle chancelle.
10. **Implémentation UE5 :**
    - déplacement suivant une spline entre deux points nommés ;
    - événement `intercepte` (joueur à portée de mêlée ou dégâts au-dessus du seuil) ;
    - statut interne `dose_preparee`, qui réduit l'anticipation, avec un plancher.

### MGR-09 — La dernière préparation

1. **Identité :** le dernier remède. Recueillir l'eau, y verser sa substance, refermer la main sur le sceau.
2. **Déclenchement :** phase 2 uniquement, au plus une fois par cycle de pression.
3. **Comportement :** les trois gestes du v0.1 correspondent exactement au geste en trois temps :
   - **recueillir** (examiner) ;
   - **ajouter** (préparer, interruptible) ;
   - **refermer la main** (administrer) : une poussée frontale si le joueur est proche, ou trois petites zones s'il est loin.
4. **Télégraphie :** l'eau recueillie dans la paume, le récipient incliné, la main qui se ferme. La conclusion est choisie au troisième geste selon la distance. Sa posture l'annonce : buste en avant pour la poussée, bras en arc pour les zones.
5. **Zone :**
   - poussée : ligne frontale moyenne ;
   - zones : trois petits cercles séparés, sans enfermer le joueur.
6. **Conséquences :** dégâts élevés pour la poussée, moyens par zone.
7. **Contre-jeu :** interrompre le deuxième geste, ou choisir sa distance pour choisir la conclusion à esquiver. Jamais de quatrième attaque (v0.1).
8. **Variantes :** si elle est interrompue, la substance se renverse : la plus longue fenêtre de punition du combat.
9. **Enchaînements :** fin de séquence, respiration forcée. Elle reste penchée, essoufflée.
10. **Implémentation UE5 :** sous-temps `recueillir`, `ajouter` (interruptible), `refermer`. Branche choisie au `Commit` du troisième sous-temps. Zones posées avec vérification de la route de sortie.

## A4.4 Structure du combat

### Phase I — Les gestes de l'ancienne guérisseuse (environ 100 à 65 %, v0.1)

- **Pool :** MGR-01 à MGR-08, avec une seule variante simple par pattern.
- **Plafond :** deux zones toxiques.
- **Rythme :** préparation, puis attaque directe, puis Diagnostic (respiration).
- **Leçon :** le deuxième temps est fragile.

### Transition — Le récipient se brise (v0.1 conservée)

Une fiole se brise et le liquide forme une figure lisible. Arrêt, aucun pouvoir du sceau n'est affirmé. **PROPOSITION v1.2 :** la figure au sol est un ancien symbole de guérisseuse (une main ouverte), qui reste tout le combat comme décor, sans effet.

### Phase II — Le remède retourné (environ 65 à 0 %, v0.1)

- **Pool :** tout le kit, avec les variantes de phase 2.
- **Plafond :** trois zones et deux capsules, avec toujours une route sûre continue.
- **MGR-09 :** devient la signature.

### Combinaisons proposées

| Combinaison | Chaîne | Ce qu'elle teste | Fenêtre de punition |
|---|---|---|---|
| L'examen | MGR-01 → réponse | Choisir sa distance | Après la réponse |
| Le pouls | MGR-06 → MGR-07 | Rythme, puis interruption | Pendant le tracé |
| Le dosage | MGR-08 réussi → MGR-03 | Intercepter, ou subir une fiole rapide | Après l'échec de MGR-08 |
| La palpation | MGR-03 → MGR-05 | Se déplacer hors des flaques | Retrait de la main |
| Le remède | MGR-09 | Le geste fragile | Très longue si interrompu |

**Interdits :**
- MGR-03 et MGR-04 sur le même îlot ;
- MGR-02 et MGR-07 en même temps ;
- plus de trois zones ;
- une préparation qui démarre quand le joueur se relève.

### Pression et respiration

Le Diagnostic est la respiration. Après chaque préparation interrompue, elle chancelle : c'est une respiration offerte par le joueur lui-même.

### Conclusion (PROPOSITION v1.2)

Elle s'assoit dans l'eau, lentement, comme une soignante épuisée au chevet d'un malade. Elle repose ses instruments un à un. Le remède inachevé et l'étiquette « pour moi » restent sur sa dépouille. Rien n'est dit sur ce qu'il devait guérir. Les feux pâles s'éloignent, sans affirmation sur leur nature au-delà des paroles de Mère Odile.

## A4.5 Contrôle qualité

- Chaque pattern est un geste de soin lisible et a une forme de zone différente : réponse choisie, ligne, points, secteur, cercle sous le joueur, anneau, ligne brisée, déplacement, conclusion double.
- La règle unique du deuxième temps rend l'interruption apprenable.
- **À ARBITRER :** le « geste en trois temps » généralise une règle déjà présente dans MGR-07 et MGR-09 à MGR-04 et MGR-08. Il ne change aucun pattern, mais il devient une règle de lecture du boss.
