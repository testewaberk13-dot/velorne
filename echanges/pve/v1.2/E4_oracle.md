# 021 — L'ORACLE ENFOUI

**Frontière de l'Arc final (v1.0, conservée) :** ce dossier traite **uniquement du combat**. Aucune scène, révélation, identité du Sans-Nom, décision finale ni épilogue. Le créateur doit être averti explicitement avant toute entrée dans l'Arc 17. La phrase exacte reste : « Le Sans-Nom m'a demandé l'avenir. Je le lui ai donné. »

**Langage de combat :** **les trois voix** (Soleil, Croissant, Cercle brisé). Chaque voix a sa règle de réponse, et le joueur doit décoder laquelle parle (v1.0). Sa signature est la **prévision bornée** : des motifs préparés à partir de **séquences prédéfinies**, jamais d'une lecture des touches (v1.0).

**Doublons — VALIDÉ par le créateur le 8 décembre 2026, refonte appliquée :**
1. **ORA-11 « Futur borné »** observe une habitude répétée du joueur et choisit une contre-mesure. C'est **l'identité exclusive de Malvorak** (mémoire longue d'habitudes). Proposition : recentrer ORA-11 sur ce que dit l'identité v1.0 de l'Oracle, à savoir des séquences prédéfinies. L'Oracle **montre l'avenir du combat** : il annonce à l'avance ses trois prochains motifs. Il n'observe pas le joueur.
2. **ORA-05 « Double témoignage »** distingue la vraie silhouette par son **ombre**. C'est l'indice déjà utilisé par Zahrak (ZAH-07). Proposition : chez l'Oracle, la vraie silhouette est **reliée par un fil de lumière à la cavité de la voix qui parle**.

**Introduction (PROPOSITION v1.2) :** devant la porte des trois voix, les trois cavités sont éteintes. Le joueur entre dans l'anneau central. Une à une, les cavités s'allument (soleil, croissant, cercle brisé) et chacune émet un son différent. L'Oracle se soulève lentement du sol, à moitié pris dans la pierre. Rien n'est dit. Le joueur a entendu les trois voix, une fois chacune, sans danger.

## Module `TroisVoix` (précision UE5)

- Chaque pattern appartient à une **voix**. La cavité correspondante s'allume avant le pattern (v1.0, ORA-10).
- **Règles de réponse, une par voix :**
  - **Soleil :** sortir de l'**axe** ou se mettre à couvert (géométrie frontale) ;
  - **Croissant :** **attendre le bon signal** et ne pas croire la première image (perception, rythme) ;
  - **Cercle :** **changer de route** avant la rupture (espace).
- **Prévision bornée :** l'Oracle tire ses séquences d'une **bibliothèque fixe** de motifs. Le hasard se limite au choix entre plusieurs motifs, toujours annoncé. Le noyau utilise une graine : il est déterministe et testable.

## Patterns

### ORA-01 — Voix du Soleil, rayon axial
1. **Identité :** l'autel solaire et une ligne lumineuse à travers l'anneau.
2. **Déclenchement :** voix du Soleil active, joueur dans un axe.
3. **Comportement :** longue montée sonore, puis la ligne (v1.0).
4. **Télégraphie :** la cavité du soleil, puis l'autel qui s'allume.
5. **Zone :** ligne fixe après verrouillage (v1.0).
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir de l'axe, ou se mettre derrière un pilier (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** premier temps de ORA-14.
10. **Implémentation UE5 :** volume `ligne`.

### ORA-02 — Voix du Soleil, pilier tombant
1. **Identité :** un membre de pierre se lève et frappe un secteur.
2. **Déclenchement :** voix du Soleil, joueur dans un secteur.
3. **Comportement :** frappe verticale (v1.0).
4. **Télégraphie :** l'ombre et les fissures (v1.0).
5. **Zone :** disque.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** quitter le disque, puis punir le membre engagé (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** volume `cercle`, puis un point faible temporaire sur le membre.

### ORA-03 — Voix du Soleil, vague de fondation
1. **Identité :** une onde part du centre et suit les anneaux.
2. **Déclenchement :** voix du Soleil, joueur au centre.
3. **Comportement :** propagation d'anneau en anneau (v1.0).
4. **Télégraphie :** les joints de pierre s'éclairent dans l'ordre (v1.0).
5. **Zone :** anneaux successifs.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** sauter, ou franchir entre deux impulsions. Le centre n'est pas sûr (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** volumes `anneau` successifs.

### ORA-04 — Voix du Croissant, mémoire décalée
1. **Identité :** une image du joueur rejoue son action récente, et une zone se déclenche à son ancienne position.
2. **Déclenchement :** voix du Croissant.
3. **Comportement :** reproduction avec un retard fixe (v1.0).
4. **Télégraphie :** l'image translucide.
5. **Zone :** l'ancienne position du joueur.
6. **Conséquences :** l'image n'inflige rien directement (v1.0).
7. **Contre-jeu :** ne pas retourner sur son ancienne position (v1.0).
8. **Variantes :** cette mécanique (frapper les positions passées) **lui est réservée**. Elle a été retirée de Tharz'ul au lot D.
9. **Enchaînements :** deuxième temps possible de ORA-10.
10. **Implémentation UE5 :** enregistrement de la trajectoire du joueur sur une durée courte (positions observables, pas les touches).

### ORA-05 — Voix du Croissant, double témoignage *(indice recentré)*
1. **Identité :** deux silhouettes de l'Oracle, une réelle et une décalée.
2. **Déclenchement :** voix du Croissant, phase II.
3. **Comportement :** la vraie attaque, et le leurre ne fait pas de dégâts (v1.0).
4. **Télégraphie :** **PROPOSITION :** un fil de lumière relie la vraie silhouette à la cavité du croissant (à la place de l'ombre, déjà utilisée par Zahrak).
5. **Zone :** celle de l'attaque réelle.
6. **Conséquences :** celles de l'attaque.
7. **Contre-jeu :** identifier la vraie, et se placer hors de son attaque (v1.0).
8. **Variantes :** un seul leurre.
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** leurre sans volume de dégâts.

### ORA-06 — Voix du Croissant, silence de mesure
1. **Identité :** le son tombe, trois flashs, et le dernier marque le départ réel.
2. **Déclenchement :** voix du Croissant.
3. **Comportement :** trois pulsations, puis l'attaque retardée (v1.0).
4. **Télégraphie :** les flashs, dont le troisième est le vrai (v1.0).
5. **Zone :** celle de l'attaque.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** répondre au troisième signal (v1.0).
8. **Variantes :** le délai est reproductible (v1.0).
9. **Enchaînements :** deuxième temps de ORA-14.
10. **Implémentation UE5 :** trois sous-temps de signal, puis l'actif.

### ORA-07 — Voix du Cercle, rupture d'anneau
1. **Identité :** un segment d'anneau se soulève et ouvre une brèche, puis une onde traverse le segment opposé.
2. **Déclenchement :** voix du Cercle.
3. **Comportement :** brèche, puis onde (v1.0).
4. **Télégraphie :** le segment qui se soulève.
5. **Zone :** le segment opposé.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** passer par la brèche, ou aller sur l'anneau intérieur (v1.0).
8. **Variantes :** la brèche ne bouge pas (v1.0).
9. **Enchaînements :** troisième temps de ORA-14.
10. **Implémentation UE5 :** acteur segment et volume.

### ORA-08 — Voix du Cercle, décalage de plateforme
1. **Identité :** un secteur de plateforme se translate.
2. **Déclenchement :** voix du Cercle, phase II.
3. **Comportement :** translation d'une largeur fixe (v1.0).
4. **Télégraphie :** les joints qui brillent.
5. **Zone :** aucune.
6. **Conséquences :** les angles d'accès changent. Le joueur n'est pas emporté (v1.0).
7. **Contre-jeu :** se repositionner avant (v1.0).
8. **Variantes :** une route centrale reste toujours libre (v1.0).
9. **Enchaînements :** il précède ORA-09.
10. **Implémentation UE5 :** acteur plateforme. Vérification de connexité.

### ORA-09 — Voix du Cercle, fracture radiale
1. **Identité :** trois fissures partent d'un autel vers le centre.
2. **Déclenchement :** voix du Cercle.
3. **Comportement :** fissures successives, dans un ordre fixé au début (v1.0).
4. **Télégraphie :** l'autel, puis chaque fissure.
5. **Zone :** trois lignes radiales.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** se déplacer dans l'intervalle (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** trois volumes `ligne`.

### ORA-10 — Les trois voix, séquence gravée
1. **Identité :** les trois cavités s'allument dans un ordre, et chaque voix joue un pattern déjà appris.
2. **Déclenchement :** phase II et après.
3. **Comportement :** l'ordre des cavités, puis les patterns (v1.0).
4. **Télégraphie :** l'ordre lumineux.
5. **Zone :** celles des patterns.
6. **Conséquences :** celles des patterns.
7. **Contre-jeu :** répondre à chaque voix selon sa règle (v1.0).
8. **Variantes :** aucune troisième attaque avant la résolution de la deuxième (v1.0).
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** module `TroisVoix`.

### ORA-11 — Futur borné *(recentré, validé le 8 décembre)*
1. **Identité :** l'Oracle **donne l'avenir**. Il montre au-dessus des cavités les trois motifs qu'il va jouer.
2. **Déclenchement :** phase III, au début de chaque grand cycle.
3. **Comportement :** trois glyphes (un par motif) apparaissent dans l'ordre, puis l'Oracle joue exactement ces trois motifs.
4. **Télégraphie :** les glyphes restent visibles jusqu'à l'exécution de chaque motif.
5. **Zone :** celles des motifs annoncés.
6. **Conséquences :** celles des motifs.
7. **Contre-jeu :** planifier la route d'après l'avenir annoncé.
8. **Variantes :** il **n'observe pas le joueur**. C'est la différence avec Malvorak, qui s'adapte aux habitudes. L'Oracle annonce, il ne s'adapte pas. **Aucun sens narratif** n'est donné à ce geste, au-delà du combat.
9. **Enchaînements :** il précède ORA-13 ou ORA-14.
10. **Implémentation UE5 :** tirage de trois motifs dans la bibliothèque, affiché d'avance, puis exécution stricte.

### ORA-12 — La galerie des noms
1. **Identité :** les inscriptions s'illuminent par groupes, et une impulsion traverse les dalles éclairées.
2. **Déclenchement :** joueur dans la galerie.
3. **Comportement :** groupes, puis impulsion (v1.0).
4. **Télégraphie :** les noms éclairés.
5. **Zone :** dalles actives.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** se placer sur une dalle non active (v1.0).
8. **Variantes :** le nom d'Orvann reste visible, et aucun nouveau nom n'apparaît (v1.0).
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** groupes de dalles en données.

### ORA-13 — Sanctuaire condamné
1. **Identité :** deux anneaux menacés successivement, un troisième itinéraire libre.
2. **Déclenchement :** phase III.
3. **Comportement :** deux menaces successives (v1.0).
4. **Télégraphie :** les voix des deux menaces.
5. **Zone :** deux anneaux.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** choisir l'itinéraire sûr avant la première impulsion (v1.0).
8. **Variantes :** jamais les trois anneaux à la fois (v1.0).
9. **Enchaînements :** après ORA-11.
10. **Implémentation UE5 :** route libre vérifiée.

### ORA-14 — L'avenir dévoré
1. **Identité :** rayon, silence, rupture, puis une pause où l'Oracle baisse ses membres.
2. **Déclenchement :** phase III.
3. **Comportement :** le cycle ultime (v1.0).
4. **Télégraphie :** l'ordre annoncé.
5. **Zone :** celles des éléments.
6. **Conséquences :** celles des éléments.
7. **Contre-jeu :** survivre, puis punir pendant la pause (v1.0).
8. **Variantes :** **aucune révélation narrative** (v1.0).
9. **Enchaînements :** grande fenêtre de punition.
10. **Implémentation UE5 :** séquence composée.

## Structure (v1.0 conservée)

- **I, la présence enfouie (100–75 %) :** une voix à la fois.
- **II, les trois voix (75–42 %) :** deux voix enchaînées.
- **III, l'avenir dévoré (42–0 %) :** ORA-11 (recentré), 13, 14.
- **Respiration :** les cavités s'éteignent toutes ensemble, et l'Oracle redescend à moitié dans la pierre.
- **Fin :** **hors périmètre** (Arc 17).
