# 014 — VAELOR LE DÉCHU

**Langage de combat :** un duel de postures. Ensuite, une **ombre** rejoue le dernier mouvement d'épée **après un retard constant**, depuis un **point fixe** (v1.0). Le joueur lit deux temps : le coup, puis son écho.

**Mystères (v1.0, intouchables) :**
- son nom d'origine ;
- l'identité de « il » ;
- la promesse exacte ;
- la cause de sa chute ;
- le lien entre Nyx, l'Éclipse et le cercle brisé.

Sa phrase de mort reste exactement : « Il m'a promis de me rendre mon nom... ».

**Introduction (PROPOSITION v1.2) :** sur le parvis de la Borne du Voile, Vaelor est agenouillé devant une borne et passe les doigts sur un nom gravé. Ce n'est pas forcément le sien, et rien ne le dit. Il se lève, salue le joueur lame verticale devant le visage, puis se met en garde. Le salut est le signal de VAE-10 plus tard. Le joueur l'a vu une première fois sans danger.

## Module `OmbreRetard` (précision UE5)

- L'ombre enregistre le **dernier pattern d'épée** de Vaelor : volumes, positions, orientation.
- Elle le rejoue depuis son point fixe, après un retard constant `retard_ombre`.
- Elle ne choisit jamais : elle ne fait que **rejouer** (v1.0).
- **Tests du noyau :**
  - le retard est constant ;
  - le rejeu est identique à l'original ;
  - les volumes de l'ombre et de l'original ne sont **jamais actifs en même temps** (v1.0, VAE-07).

## Patterns

### VAE-01 — Estoc du chevalier
1. **Identité :** l'estoc droit du chevalier, en un pas unique.
2. **Déclenchement :** joueur à moyenne portée, en face.
3. **Comportement :** garde fermée, pointe alignée, un pas, estoc verrouillé (v1.0).
4. **Télégraphie :** la pointe alignée vers le torse.
5. **Zone :** ligne étroite.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** esquive perpendiculaire ou parade, puis punir le bras tendu (v1.0).
8. **Variantes :** en phase II, l'ombre le rejoue. Il faut donc une seconde esquive, dans l'axe du point fixe.
9. **Enchaînements :** il peut précéder VAE-02.
10. **Implémentation UE5 :** volume `ligne`, enregistré par `OmbreRetard`.

### VAE-02 — Taille de retour
1. **Identité :** une taille haute, puis une coupe inverse.
2. **Déclenchement :** joueur qui vient d'esquiver une première coupe.
3. **Comportement :** taille haute, puis retour (v1.0).
4. **Télégraphie :** un déplacement d'épaule distinct annonce le retour (v1.0).
5. **Zone :** deux arcs.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** ne pas croire le pattern fini après la première coupe (v1.0).
8. **Variantes :** l'ombre rejoue seulement le **retour**, et non les deux coupes. C'est plus lisible.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** deux sous-temps. Seul le second est enregistré.

### VAE-03 — Garde du déchu
1. **Identité :** la garde croisée qui attend.
2. **Déclenchement :** le joueur attaque de face de façon répétée.
3. **Comportement :** garde croisée, puis une riposte courte après un coup reçu (v1.0).
4. **Télégraphie :** les lames croisées devant le torse.
5. **Zone :** arc court.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** feinter, attaquer de côté, ou attendre (v1.0).
8. **Variantes :** différente de la garde persistante de Grakhul : c'est une **posture ponctuelle**, comme chez Ignaroth, mais elle se termine par une **inclinaison de tête**, propre à Vaelor.
9. **Enchaînements :** suivie de VAE-04 si le joueur attend.
10. **Implémentation UE5 :** état de garde, puis une branche de riposte.

### VAE-04 — Pas sans nom
1. **Identité :** un faux pas de récupération, puis une diagonale au flanc.
2. **Déclenchement :** le joueur s'engage après une de ses récupérations.
3. **Comportement :** recul feint, puis avancée diagonale et frappe (v1.0).
4. **Télégraphie :** le pied arrière reste visible (v1.0).
5. **Zone :** arc de flanc.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** attendre la vraie poussée, puis esquiver tard (v1.0).
8. **Variantes :** si le joueur ne mord pas, Vaelor ne poursuit pas (v1.0).
9. **Enchaînements :** l'ombre la rejoue en phase II.
10. **Implémentation UE5 :** deux sous-temps, avec une condition `joueur_engage`.

### VAE-05 — Contre de l'épaule
1. **Identité :** il dévie de l'épaule, pivote et frappe.
2. **Déclenchement :** coup lourd du joueur au contact.
3. **Comportement :** déviation, pivot, frappe rapprochée (v1.0).
4. **Télégraphie :** l'animation de déviation est spécifique (v1.0).
5. **Zone :** arc court.
6. **Conséquences :** dégâts moyens.
7. **Contre-jeu :** pas de coup lourd dans sa garde. Attaquer après le pivot (v1.0).
8. **Variantes :** il ne dévie jamais les coups légers. Le joueur garde un outil sûr.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** réaction à l'événement `coup_lourd_recu_de_face`.

### VAE-06 — Ombre en retard
1. **Identité :** l'ombre au point fixe qui rejoue le dernier coup.
2. **Déclenchement :** à partir de la phase II, après chaque pattern d'épée.
3. **Comportement :** rejeu après un retard constant (v1.0).
4. **Télégraphie :** le vrai Vaelor a un reflet clair sur la garde (v1.0). L'ombre se met dans la posture de départ **avant** de rejouer.
5. **Zone :** celle du coup rejoué, depuis le point fixe.
6. **Conséquences :** celles du coup rejoué.
7. **Contre-jeu :** lire le reflet, et choisir une zone hors des deux trajectoires (v1.0).
8. **Variantes :** le point fixe change seulement aux transitions de phase.
9. **Enchaînements :** base de VAE-07 et VAE-12.
10. **Implémentation UE5 :** module `OmbreRetard`.

### VAE-07 — Croisement des deux lames
1. **Identité :** Vaelor et son ombre coupent sur deux diagonales opposées.
2. **Déclenchement :** phase II ou III, joueur entre Vaelor et le point fixe.
3. **Comportement :** deux coupes, avec un intervalle lisible (v1.0).
4. **Télégraphie :** les deux postures de départ sont visibles ensemble.
5. **Zone :** deux diagonales, une zone sûre entre elles (v1.0).
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** se tenir dans la zone sûre, puis attaquer après la seconde coupe (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 :** test : jamais de volumes simultanés.

### VAE-08 — Serment brisé
1. **Identité :** il pointe le sol, et un triangle se fissure.
2. **Déclenchement :** phase III, ou un joueur qui reste dans une zone.
3. **Comportement :** secteur triangulaire activé après un délai (v1.0).
4. **Télégraphie :** la fissure triangulaire.
5. **Zone :** un triangle fixe pour tout le cycle.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** quitter le triangle, ou utiliser son bord pour contourner (v1.0).
8. **Variantes :** deux triangles au plus en même temps (v1.0).
9. **Enchaînements :** il réduit l'espace pour VAE-07.
10. **Implémentation UE5 :** volume triangulaire. Plafond de deux.

### VAE-09 — Nom gravé
1. **Identité :** il frappe deux bornes, et une onde court entre elles.
2. **Déclenchement :** joueur entre deux bornes.
3. **Comportement :** il traverse et frappe les deux bornes (v1.0).
4. **Télégraphie :** les bornes s'éclairent (v1.0).
5. **Zone :** ligne entre les bornes.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** sortir de la ligne. Les bornes ne sont ni détruites ni effacées (v1.0).
8. **Variantes :** aucune.
9. **Enchaînements :** pendant une respiration de l'ombre.
10. **Implémentation UE5 :** volume `ligne` entre deux ancres.

### VAE-10 — Duel de volonté *(nouveau ; remplace l'« invitation », qui doublait BRA-08)*

**DÉCISION DU CRÉATEUR, 8 décembre 2026 :** mécanique en double remplacée par une création nouvelle. L'ancien texte reste dans la partie II, pour l'historique.

1. **Identité :** Vaelor salue, et son ombre va se placer **derrière le joueur**. Le joueur se retrouve pris entre le maître et son écho.
2. **Déclenchement :** phase II et III (l'ombre doit exister), au plus une fois par phase.
3. **Comportement :** salut, puis l'ombre glisse jusqu'à la borne située derrière le joueur. Vaelor porte un estoc de face, que l'ombre rejoue après son retard fixe… depuis l'arrière.
4. **Télégraphie :** le salut (lame verticale devant le visage), puis l'ombre visible pendant tout son déplacement jusqu'à la borne, qui s'éclaire.
5. **Zone :** l'estoc de face, puis le même estoc depuis la borne : deux lignes sur le même axe, en sens opposés.
6. **Conséquences :** dégâts élevés pour chaque estoc.
7. **Contre-jeu :** l'écho part de la borne **vers la position du joueur à l'instant où il part**. Deux réponses :
   - **la meilleure :** esquiver l'estoc **en passant derrière Vaelor**. Vaelor se retrouve entre son ombre et le joueur : l'écho le **traverse**, il chancelle. C'est la plus grande fenêtre de punition du combat (l'écho s'arrête juste après Vaelor, le joueur derrière lui est à l'abri) ;
   - **la plus simple :** sortir de l'axe sur le côté. L'estoc est évité, mais l'écho vise le joueur : il faut esquiver une seconde fois.
8. **Variantes :** c'est le seul pattern où l'écho peut blesser son maître. La règle du duel s'en trouve retournée.
9. **Enchaînements :** fin de séquence.
10. **Implémentation UE5 (programmé et testé hors Unreal, 8 décembre) :** mode `duel_volonte` du noyau `VelorneBoss` : l'ombre prend la borne la plus loin derrière le joueur, l'écho est orienté vers le joueur à son départ, sa longueur s'arrête 1 m après Vaelor, et il peut toucher le boss (`PeutToucherBoss`).

### VAE-11 — Œil du Vide
1. **Identité :** un Œil du Vide s'ouvre en périphérie et projette une ligne sombre.
2. **Déclenchement :** seulement pendant une récupération de Vaelor (v1.0).
3. **Comportement :** balayage bref, puis ligne (v1.0).
4. **Télégraphie :** le point d'apparition est fixe et visible (v1.0).
5. **Zone :** ligne.
6. **Conséquences :** dégâts moyens. Jamais pendant un combo (v1.0).
7. **Contre-jeu :** briser la ligne de vue avec une borne, ou sortir (v1.0).
8. **Variantes :** il protège la récupération de Vaelor sans l'annuler. La fenêtre reste, mais il faut se placer.
9. **Enchaînements :** aucun.
10. **Implémentation UE5 :** acteur de point fixe, activé par l'état `Récupération` du boss.

### VAE-12 — Dernière garde
1. **Identité :** garde basse, feinte, coupe réelle, puis l'écho de l'ombre.
2. **Déclenchement :** phase III.
3. **Comportement :** feinte, coupe, rejeu (v1.0).
4. **Télégraphie :** l'ombre immobile derrière lui.
5. **Zone :** la coupe, puis son écho.
6. **Conséquences :** dégâts élevés.
7. **Contre-jeu :** attendre le vrai coup, se déplacer entre l'original et l'écho, puis punir l'ombre qui se dissipe (v1.0).
8. **Variantes :** aucun quatrième coup (v1.0).
9. **Enchaînements :** fin, avec une respiration.
10. **Implémentation UE5 :** séquence. `OmbreRetard` est forcé sur la coupe réelle.

## Structure (v1.0 conservée, précisée)

- **I, le nom porté (100–72 %) :** VAE-01 à VAE-05. Pas d'ombre offensive (v1.0).
- **II, l'ombre qui répond (72–38 %) :** VAE-06, 07, 09, 10, 11. Le point fixe de l'ombre est annoncé à la transition.
- **III, le serment brisé (38–0 %) :** VAE-08 et VAE-12. Une respiration après chaque séquence complète (v1.0).
- **Transitions :** il recule jusqu'à une borne et pose la main sur le nom gravé. Rien n'est dit sur ce nom.
- **Fin :** sa phrase exacte. Son sort dépend des conditions de quête (v1.0), rien n'est décidé ici.
