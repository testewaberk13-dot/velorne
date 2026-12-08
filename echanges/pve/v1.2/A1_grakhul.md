# LOT A — BOSS 001 : GRAKHUL, CONCEPTION APPROFONDIE v1.2

**Base :** fiche v0.3. La sélection des neuf patterns a été validée par le créateur le 2 décembre 2026. Aucun pattern n'est remplacé, renommé ou retiré. Cette section ajoute ce qui manquait : déclenchement, variantes, enchaînements, implémentation UE5, structure complète du combat.

**Langage de combat :** contrôle tactique, bouclier, domination de l'espace. Grakhul ne poursuit pas : il **prend du terrain**. Chaque pattern sert soit à tenir l'axe (bouclier), soit à déplacer le joueur vers un mauvais endroit (bord, piquets), soit à punir l'impatience.

**Ce qui le distingue des autres boss :** il est le seul à avoir une **garde frontale persistante**, qui protège une surface réelle de son corps. Aucun autre boss ne bloque passivement les coups de face.

## A1.1 Introduction et mise en scène (PROPOSITION v1.2)

Le joueur entre dans la clairière par le côté du camp brûlé. Grakhul ne charge pas. Il est debout au centre, bouclier planté dans la terre, et il le relève quand le joueur franchit la limite. Ce geste est un tutoriel muet : le bouclier est l'objet du combat. Pas de réplique sur la fiole ni sur le donneur. Une seule ligne possible, à arbitrer : « Encore un. » La caméra reste libre pendant toute la scène : pas de verrou de caméra, pas de perte de contrôle de plus de deux secondes.

**Délai de grâce :** pendant les premiers instants, Grakhul ne joue que GRK-05 (Pas d'écartement) ou une avance en garde. Le joueur a le temps de voir la silhouette avant le premier coup.

## A1.2 Mécanique transverse : la garde du rempart

**Rappel de la v0.3 :** les coups frontaux dans le bouclier sont bloqués. GRK-08 punit l'insistance.

**Précision v1.2, PROPOSITION :** la garde couvre un **arc frontal** attaché au bras du bouclier. Elle ne protège pas tout le corps.
- **Ce que la garde bloque :** les coups de mêlée qui frappent l'arc.
- **Ce qu'elle laisse passer :** les projectiles qui arrivent de flanc, les sorts de zone qui touchent les pieds, les attaques de dos.
- **Compteur `coups_dans_garde` :** il monte à chaque coup bloqué et redescend avec le temps. Il sert à deux choses : déclencher GRK-08, et montrer un retour visuel progressif (le bouclier tremble, Grakhul recule d'un demi-pas). Le joueur voit ainsi monter le danger avant le contre.
- **Garde ouverte :** pendant toute récupération de GRK-03, GRK-04, GRK-06 et GRK-09, le bouclier s'écarte du centre. La garde est fermée tant que l'animation ne l'a pas visiblement remise en place.

## A1.3 Patterns approfondis

### GRK-01 — Frappe de garde

1. **Identité :** le coup sec du bord du bouclier, celui d'un chef qui repousse un soldat trop proche.
2. **Déclenchement :** le joueur est à courte portée, dans l'arc frontal, depuis un court moment. Il est prioritaire si le joueur vient d'atterrir d'une esquive devant lui.
3. **Comportement :** coude resserré, glissement du bord du bouclier, impact court. Grakhul ne se déplace pas.
4. **Télégraphie :** coude qui rentre, bord du bouclier qui avance. Son de cuir tendu. Anticipation courte, la plus rapide du kit, mais toujours au-dessus du minimum de lecture.
5. **Zone :** arc frontal étroit à courte portée, attaché au bouclier. Suivi faible pendant l'anticipation, nul pendant l'actif.
6. **Conséquences :** dégâts faibles, petit recul du joueur. Le joueur perd sa position collée, rien de plus.
7. **Contre-jeu :** pas latéral vers le flanc armé, recul d'un pas, parade si l'arme le permet. La garde du joueur absorbe le coup, avec le coût normal de garde.
8. **Variantes :** en phase 2, GRK-01 peut ouvrir la Séquence A ou se changer en GRK-07 (voir plus bas). Contre un joueur qui reste collé au flanc, il ne se répète pas : GRK-05 prend le relais.
9. **Enchaînements :** suivi possible de GRK-02 (Séquence A) si le joueur reste dans l'axe. Il ne peut jamais suivre GRK-03 sans une récupération complète.
10. **Implémentation UE5 :** pattern `GRK-01`, un volume `arc` sur l'os `Shield_Edge`. Une condition de distance courte, une condition d'angle frontal, et une condition `vient_d_esquiver_devant` (dans les deux dernières secondes) qui augmente son poids. Fin à `Recovery_Start` + `recuperation_min`.

### GRK-02 — Taille du chef

1. **Identité :** le grand balayage horizontal à hauteur de torse, l'attaque de base du chef.
2. **Déclenchement :** portée moyenne, joueur dans un demi-plan frontal large. Pattern le plus fréquent de la phase 1.
3. **Comportement :** le bassin tourne, puis l'épaule, puis le bras. Le coup passe en un seul arc et l'arme finit basse.
4. **Télégraphie :** rotation du bassin visible de loin, regard sur l'axe. Raclement de l'arme contre le bord du bouclier au départ. Cette signature sonore est propre à GRK-02.
5. **Zone :** arc horizontal de largeur moyenne, côté arme. Jamais à 360 degrés : le côté bouclier reste sûr derrière la hanche.
6. **Conséquences :** dégâts standard.
7. **Contre-jeu :** esquive à travers l'arc vers le côté bouclier (le chemin le plus sûr), sortie de portée, parade si le système le permet. Saut : non, l'arc est à hauteur de torse.
8. **Variantes :**
   - **Phase 2, PROPOSITION :** l'élan peut se prolonger en un pas d'avance avant le coup, ce qui allonge la portée. Le signal est un pied avant qui se décolle avant la rotation.
   - **En feinte :** GRK-02 est l'amorce de GRK-07.
9. **Enchaînements :** fin de la Séquence A. Il peut précéder GRK-05 si le joueur est passé derrière la hanche.
10. **Implémentation UE5 :** volume `arc` sur `Weapon_R`. Variante d'avance par le drapeau `avance_phase2`, avec un sous-temps `pas`. Le noyau vérifie que l'arc n'excède pas l'angle déclaré.

### GRK-03 — Coup de bouclier

1. **Identité :** la poussée de rempart, le chef qui avance d'un pas en écrasant tout ce qui est devant.
2. **Déclenchement :** joueur à courte portée qui attaque de face, ou qui vient de lancer une attaque à longue récupération devant lui.
3. **Comportement :** pied avant planté, bouclier contre le torse, tête baissée, puis poussée en ligne avec un vrai déplacement du corps.
4. **Télégraphie :** pied qui se plante, bouclier qui rentre contre la poitrine. Grondement bref. Le geste « se ferme » avant de s'ouvrir.
5. **Zone :** ligne courte devant lui. La largeur est celle du bouclier, plus une marge minime.
6. **Conséquences :** dégâts moyens, recul marqué. Si le joueur est repoussé contre un obstacle, il prend un petit dégât d'impact supplémentaire, mais il n'est jamais immobilisé.
7. **Contre-jeu :** esquive latérale tardive (la meilleure), sortie de l'axe, ou provocation : attaquer pour l'attirer, puis esquiver et punir le raté. La garde du joueur bloque, au prix d'une récupération plus courte pour Grakhul.
8. **Variantes :**
   - Raté : longue récupération, bouclier écarté, grosse fenêtre de punition.
   - Bloqué : récupération courte, mais pas de suite instantanée.
   - **Phase 2 :** il sert de troisième temps à GRK-09.
9. **Enchaînements :** suit la Séquence E. Il ne peut pas enchaîner directement sur GRK-04 : deux coups lourds sans réponse réaliste sont interdits.
10. **Implémentation UE5 :** volume `capsule` attaché au bouclier, avec un déplacement réel du boss par root motion (en mode prototype, courbe du JSON). Deux valeurs de récupération, `recup_rate` et `recup_bloque`, choisies au `Hit_Close` selon le résultat. Condition de déclenchement : `joueur_attaque_de_face`.

### GRK-04 — Enfoncement du sol

1. **Identité :** l'arme levée haut et abattue dans la terre. Le seul coup vertical du kit.
2. **Déclenchement :** joueur à portée moyenne, immobile ou en train de soigner, ou bien joueur qui garde depuis longtemps. Ce coup vertical brise la passivité.
3. **Comportement :** arme au-dessus de l'épaule, arrêt bref, pied arrière ancré, impact au sol.
4. **Télégraphie :** l'arrêt en haut du geste est le signal principal. Le cuir du bras se tend. Une poussière visuelle peut souligner l'impact, mais jamais l'annoncer seule.
5. **Zone :** zone frontale réduite au point d'impact réel. Pas d'onde de choc magique.
6. **Conséquences :** dégâts élevés et une **brèche** dans la garde du joueur s'il bloque : la garde est cassée et ne se rouvre qu'après un court délai.
7. **Contre-jeu :**
   - esquive latérale, ou vers l'avant à travers le bras au bon moment (elle place le joueur dans le dos du bouclier) ;
   - sortie de zone ;
   - pas de parade conseillée, car c'est un coup lourd.
8. **Variantes :**
   - **Phase 2 :** Grakhul peut retenir l'arrêt un peu plus longtemps quand le joueur vient d'esquiver trop tôt une fois. Ce retard reste dans une fourchette bornée et répétable. Ce n'est pas un retard aléatoire.
   - **Après un raté :** la plus grande fenêtre de punition de la phase 1.
9. **Enchaînements :** il peut suivre GRK-05, si le joueur est revenu en face. Il ne peut jamais suivre GRK-03 ni GRK-06.
10. **Implémentation UE5 :** volume `cercle` réduit, posé à la position de l'os `Weapon_R` au `Commit`. Statut `brise_garde` appliqué via `CombatWorld::ApplyStatus`. Variante de retard par `retard_lecture`, borné.

### GRK-05 — Pas d'écartement

1. **Identité :** le chef refuse qu'on lui tourne autour. Un pas de côté, et le bouclier revient devant.
2. **Déclenchement :** joueur derrière le plan des épaules (flanc ou dos) depuis plus d'un court instant, ou joueur qui tourne en cercle autour de lui.
3. **Comportement :** poids sur la jambe arrière, pas latéral, petite poussée du bouclier vers le flanc menacé. Aucune rotation instantanée.
4. **Télégraphie :** transfert de poids et bouclier qui pivote, avec un frottement de pieds au sol.
5. **Zone :** petite capsule sur le flanc côté bouclier, dégâts minimes.
6. **Conséquences :** surtout géométriques : le joueur se retrouve en face, ou à portée moyenne.
7. **Contre-jeu :** ne pas suivre aveuglément. Attendre la fin du pas, puis reprendre l'angle. Un joueur patient retrouve le flanc juste après.
8. **Variantes :** en phase 2, il ouvre la Séquence E.
9. **Enchaînements :** il peut précéder GRK-04 ou GRK-09. Ce n'est jamais une attaque à part entière qui finit une séquence : c'est un repositionnement.
10. **Implémentation UE5 :** condition `joueur_hors_cone_frontal` maintenue pendant `t_flanc`. Rotation du boss limitée à l'angle du pas. Coût de pression faible : il compte comme respiration partielle.

### GRK-06 — Charge de rupture

1. **Identité :** le bouclier en avant, la course lourde du chef qui reprend son terrain.
2. **Déclenchement :** joueur à longue portée, dans l'axe, depuis un certain temps (archer, mage qui recharge). C'est la réponse aux builds à distance qui restent immobiles.
3. **Comportement :** pied qui recule, torse incliné, bouclier abaissé. La trajectoire est fixée à l'engagement, puis il accélère, freine visiblement et glisse.
4. **Télégraphie :** posture de départ très lisible, terre qui gicle sous le pied arrière, cri bref. Un trait au sol, quand il est activé, suit la **trajectoire réelle fixée** et pas la position actuelle du joueur.
5. **Zone :** capsule large comme son corps, sur une ligne de longueur limitée.
6. **Conséquences :** dégâts élevés et renversement léger. Un obstacle rencontré arrête la charge et augmente sa récupération.
7. **Contre-jeu :**
   - esquive latérale ;
   - placer un piquet entre lui et soi (la charge s'arrête dessus et il est longuement exposé) ;
   - sortie de l'axe en avance.
8. **Variantes :**
   - **Contre un obstacle :** récupération longue, bouclier coincé. C'est la meilleure punition du combat.
   - **Phase 2 :** la charge peut s'arrêter volontairement à mi-course quand le joueur s'est écarté très tôt. Grakhul se replace alors en garde, sans attaque surprise. C'est une prise de terrain, pas un piège.
9. **Enchaînements :** Séquence B. Aucune deuxième attaque automatique à la fin.
10. **Implémentation UE5 :**
    - trajectoire figée au `Commit` (aucune correction ensuite) ;
    - détection de collision avec les obstacles de l'arène, qui fait passer à l'état `Récupération` avec `recup_obstacle` ;
    - arrêt volontaire par la condition `joueur_ecarte_avant_commit` ;
    - le noyau teste l'absence de virage pendant l'actif.

### GRK-07 — Feinte de commandement

1. **Identité :** le chef qui amorce le grand balayage, s'arrête… et punit celui qui a esquivé trop tôt.
2. **Déclenchement :** il faut deux conditions. GRK-02 a déjà été vu au moins une fois dans la tentative, et le joueur a esquivé tôt au moins une fois devant GRK-02. Phase 2 uniquement.
3. **Comportement :** amorce de GRK-02, arrêt bref, puis choix : soit GRK-02 continue, soit GRK-01.
4. **Télégraphie :** c'est **l'épaule du bouclier** qui décide. Si elle reste basse, le balayage continue. Si elle remonte, GRK-01 suit. Cet indice est donné **avant** le choix et reste lisible avec les effets réduits.
5. **Zone :** celle de la branche choisie.
6. **Conséquences :** celles de la branche choisie, jamais plus.
7. **Contre-jeu :** retarder l'esquive d'un temps, lire l'épaule, ou reculer hors de portée des deux branches.
8. **Variantes :** son poids augmente avec le nombre d'esquives précoces récentes, et baisse quand le joueur a déjà bien lu la feinte deux fois. Ce n'est pas un apprentissage de longue durée : le compteur retombe vite (voir IV.1.7, réservé à Malvorak).
9. **Enchaînements :** Séquence C. Après la branche GRK-01, Grakhul revient en garde. Pas de troisième coup.
10. **Implémentation UE5 :**
    - pattern à embranchement `branche_A=GRK-02_suite`, `branche_B=GRK-01` ;
    - choix fait au `Telegraph_Start` + `t_indice`, et l'animation de l'épaule est jouée **avant** l'exécution de la branche ;
    - compteur `esquives_precoces` à décroissance rapide ;
    - test du noyau : l'indice précède toujours la branche d'au moins le minimum de lecture.

### GRK-08 — Contre du rempart

1. **Identité :** le chef encaisse, recule d'un demi-pas, et renvoie la pression.
2. **Déclenchement :** le compteur `coups_dans_garde` atteint son seuil (A1.2). Phase 2 uniquement, car en phase 1 la garde ne fait que se renforcer.
3. **Comportement :** absorption, demi-pas en arrière, poussée du bouclier vers l'avant.
4. **Télégraphie :** le demi-pas en arrière, avec un bouclier qui tremble, est l'avertissement. Les coups qui le précèdent ont déjà montré le tremblement progressif.
5. **Zone :** ligne courte frontale.
6. **Conséquences :** dégâts modérés et recul. Le compteur est remis à zéro.
7. **Contre-jeu :**
   - cesser de frapper la garde dès qu'elle tremble ;
   - esquive latérale pendant le demi-pas ;
   - attaquer de flanc ou utiliser une compétence qui passe la garde.
8. **Variantes :** si le joueur a interrompu sa série avant le seuil, GRK-08 n'est pas joué. Le compteur redescend simplement.
9. **Enchaînements :** Séquence D, puis garde rétablie. Pas de suite offensive immédiate.
10. **Implémentation UE5 :** il est déclenché par un événement du compteur, pas par le directeur. Il est prioritaire sur le choix normal mais soumis au délai de grâce. Retour visuel lié au compteur, avec un paramètre `tremblement` envoyé à l'animation.

### GRK-09 — Dernière poussée

1. **Identité :** le chef plante son bouclier, relève la tête, et avance. La volonté de reprendre le centre.
2. **Déclenchement :** phase 2 uniquement, fréquence plafonnée. Joueur hors du centre de la clairière, ou Grakhul repoussé loin du centre.
3. **Comportement :** bouclier planté un instant, deux pas lourds sans accélération, puis un coup de bouclier frontal (troisième temps).
4. **Télégraphie :** le bouclier planté et le regard levé sont uniques à GRK-09. Chaque pas fait vibrer le sol (son et vibration de manette). Le troisième temps est toujours annoncé par l'arrêt du pied.
5. **Zone :**
   - les deux pas : petite capsule sur son corps, simple poussée ;
   - le troisième temps : ligne frontale de GRK-03, un peu plus large.
6. **Conséquences :** les pas repoussent sans gros dégâts. Le troisième temps fait mal.
7. **Contre-jeu :** ne pas réagir au premier pas, sortir latéralement avant le troisième temps, puis punir la longue récupération.
8. **Variantes :** si le joueur sort de l'axe dès le premier pas, Grakhul ajuste sa direction **entre** les pas, jamais pendant le troisième temps. Ce suivi est déclaré et lisible : il tourne la tête et les épaules avant chaque pas.
9. **Enchaînements :** fin de la Séquence E, suivie d'une longue récupération. C'est la principale fenêtre de punition de la phase 2.
10. **Implémentation UE5 :**
    - séquence de trois sous-temps (`pas1`, `pas2`, `poussee`) ;
    - réorientation autorisée uniquement aux bornes `pas1→pas2` et `pas2→poussee`, avec un plafond d'angle (`suivi_actif_declare` limité à ces bornes) ;
    - coût de pression élevé, qui force une respiration ensuite.

## A1.4 Structure du combat

### Phase 1 — Le chef tient la ligne (environ 100 à 60 %)

- **Pool :** GRK-01, 02, 03, 04, 06, plus GRK-05 en repositionnement léger.
- **Rythme :** suite de deux actions au maximum, puis une respiration (avance en garde, observation).
- **Garde :** elle se renforce, sans GRK-08.
- **Leçon :** lire le bassin (GRK-02), l'arrêt en haut du geste (GRK-04), la posture de charge (GRK-06), et comprendre que le bouclier est un mur.

### Transition — Le souffle repris (v0.3 conservée)

Deux pas en arrière, bouclier endommagé réajusté, observation. Aucune invulnérabilité longue, aucune attaque pendant la transition, puis le délai de grâce.

**PROPOSITION v1.2 :** le bouclier garde une **entaille visible** pendant toute la phase 2. Elle est purement visuelle et rappelle au joueur que la garde est plus fragile. Mécaniquement, le seuil de GRK-08 est atteint plus vite, mais la garde est plus souvent ouverte entre les attaques.

### Phase 2 — La ligne se brise (environ 60 à 0 %)

- **Pool :** les patterns de la phase 1, plus GRK-05 complet, 07, 08 et 09.
- **Rythme :** jusqu'à trois actions avant une respiration, mais jamais deux coups lourds sans réponse.
- **Fatigue (v0.3) :** des moments de garde basse visibles, qui donnent des fenêtres naturelles en plus des récupérations.

### Enchaînements (v0.3 conservés, précisés)

| Séquence | Chaîne | Condition de suite | Fenêtre de punition |
|---|---|---|---|
| A, pression de base | GRK-01 → pas → GRK-02 | Le joueur reste dans l'axe à portée | Après GRK-02 |
| B, punition de distance | Avance en garde → GRK-06 | Le joueur reste loin dans l'axe | Après la charge, longue contre un obstacle |
| C, anti-roulade | Amorce GRK-02 → GRK-07 → GRK-01 | Feinte débloquée | Après la branche jouée |
| D, punition du bouclier | Absorption → GRK-08 | Seuil de `coups_dans_garde` | Courte, après la poussée |
| E, pression finale | GRK-05 → GRK-09 | Phase 2, hors du centre | Longue, après le troisième temps |

**Interdits :**
- GRK-03 → GRK-04 ;
- GRK-06 → n'importe quelle attaque sans récupération ;
- GRK-04 → GRK-04 ;
- un pattern à impact immédiat au moment où le joueur se relève.

### Pression et respiration

Phase 1 : une respiration toutes les deux actions environ. Phase 2 : une respiration toutes les trois actions environ, et toujours après GRK-09. Pendant une respiration, Grakhul avance en garde ou recule vers le centre : c'est un moment pour soigner ou recharger, mais pas pour frapper gratuitement de face (la garde est fermée).

### Conclusion (v0.3 conservée)

Effondrement ou chute à genoux, pas d'explosion. Le joueur peut examiner le bouclier (cercle brisé, fiole vide). Aucune réplique ne révèle le donneur.

**PROPOSITION v1.2 :** le bouclier tombe face contre terre, et le joueur doit le retourner pour voir le cercle. Le dernier geste du combat est ainsi un geste du joueur.

## A1.5 Contrôle qualité de la fiche

- Lisibilité : chaque pattern a un signal corporel unique (coude, bassin, pied planté, arrêt haut, transfert de poids, posture de charge, épaule du bouclier, demi-pas, bouclier planté).
- Évitable avec les outils normaux : oui. Aucun pattern n'exige la parade.
- Distinct des autres boss : garde frontale persistante exclusive. Les charges de Kragh et de Bralok ont des règles différentes (voir leurs fiches).
- Faisable dans UE5 : neuf patterns pilotés par données, un seul pattern à embranchement, un seul compteur.
- **À ARBITRER :** la brèche de garde de GRK-04 suppose un statut `brise_garde` dans le système de garde du joueur. À confirmer quand ce système sera défini dans UE5.
