# Arc 1 — Brumeval et la Forêt de Sylvemousse : dossier de reconstruction des missions

**Statut : PROPOSITION À VALIDER (12/12/2026).** Rien de ce dossier n'est canon tant que tu ne l'as pas validé. Aucune donnée de jeu n'a été modifiée : ce dossier est le plan, pas l'implémentation.
**Repères :** `[ÉTABLI]` = déjà validé (lore, quête, donnée existante). `[PROPOSITION]` = nouveau, à valider. `[HÉRITÉ]` = repris tel quel.
**Niveaux :** arc 1 = niveaux 2 à 10 (existant). **Moteur :** UE5 monde ouvert ; solo pour l'instant, conçu pour s'adapter au multijoueur.

---

## 1. Audit de l'existant

### 1.1 Constat
Les 15 quêtes de l'arc 1 sont jouables mais plates : étapes `inspect → kill → talk`. Q002, Q003, Q004, Q008 sont « 3 lieux + 1 combat + retour ». Q005 (le coffre) ne comporte **aucun combat**, alors que le camp est celui des gobelins. **Grakhul n'est relié à aucune quête** (source : arc01 §9). Q060 est de niveau 22 et traverse les arcs 2 à 5.

### 1.2 Personnages `[ÉTABLI]`
Théobald (ancien, donneur principal), Édran (archiviste), Maëlys (lanternes), Torven (bûcheron), Liora, Néria (fille du fossoyeur), Selyne (voyante), Bérick (marchand ruiné par les gobelins), Orlan, Borin, Thalor, Griv (gobelin repenti), Kaël (chasseur, compagnon après Q008), Aldric.

### 1.3 Lieux `[ÉTABLI]` (coordonnées du catalogue)
Étang de Sylwen (26,37) · Chêne des serments (42,30) · borne de l'est (60,35) · souche noire (22,29) · source (23,44) · tombe sans nom (12,9) · stèle de l'Éclipse (21,15) · ossuaire (9,19) · cercle de la brume (17,12) · butin du camp gobelin (80,33) · lanternes N (49,48) / O (28,59) / E (70,57) · Puits d'Aube (86,9) · restes du camp de Grakhul (49,9) · clairière du chef orc ≈ (48,7). Zone gobeline : rect (66,24) 26×20. Village : rect (21,31) 44×41 = **zone sûre**.

### 1.4 Créatures disponibles dans la forêt `[ÉTABLI]` (fiches + 101 patterns v1.2)
| Créature | PV | Dégâts | Pattern |
|---|---|---|---|
| Gobelin | 42 | 9 | Entaille rapide (arc) |
| Guerrier orc | 80 | 15 | Frappe lourde (arc) |
| Loup-garou | 66 | 12 | Bond mordant (charge) |
| Squelette archer | 36 | 10 | Flèche simple |
| Nécromancien | 48 | 13 | Orbe nécrotique |
| Gelée verte / corrompue | 26 / 90 | 7 / 11 | Bond / fragments |
| Frelon géant, Chauve-souris | 18 / 16 | 6 | Piqué (volants) |
| Homme-lézard, Vipère, Œil errant | 54 / 22 / 28 | 12 / 8 / 8 | arc / morsure / trait |
| Démon des ronces (élite) | 170 | 20 | Fouet de ronces |
| Feu follet de brume | 70 | 9 | Éclat de brume |
| L'homme sans visage (élite) | 320 | 16 | Copie déformée |
| Écho de la Brume (élite) | 1400 | 24 | Voile condensé (marquage au sol) |
| **Grakhul (boss)** | 1100 | 22 | 9 patterns validés GRK-01…09 (`A1_grakhul.md`), 2 phases |

**Aucune créature inventée n'est nécessaire** : tout ce dossier s'appuie sur ces fiches.

### 1.5 Secrets à garder cachés dans l'arc 1 `[ÉTABLI]`
- Qui a donné « du courage en bouteille » à Grakhul (la fiole vide) : **reste inconnu**.
- Sens du cercle brisé et de la couronne fendue : **jamais de preuve d'origine commune** (règle bible : un indice répété ne prouve rien).
- Nyx n'est nommé qu'après Q008 ; le Sans-Nom, Aether/Nyx, les sceaux, le « premier oui » : interdits dans l'arc.
- « Arkhan » gratté sur la borne : reste un mystère.
- Aucun PNJ ne sait ce qu'il n'a pas vu ; le héros n'est jamais nommé sauveur.

### 1.6 Dépendances existantes `[ÉTABLI]`
Q001 → Q002, Q003, Q004, Q005, Q007 · Q003 → Q006 · Q002+Q004+Q006 → **Q008** → Q057 (aussi Q003, Q004), Q064, A1-FIN · Q005+Q006 → Q058 → Q061 · Q007 → Q059.

### 1.7 Incohérences et manques repérés
1. Grakhul : boss existant, aucune quête. Q005 se déroule « au camp gobelin » (80,33) alors que les restes de Grakhul sont en (49,9) : deux lieux, un même fil.
2. Q005 sans combat alors que Bérick est « ruiné par les gobelins ».
3. Q002 : l'étape Thalor (runes) de la bible n'a jamais été ajoutée.
4. Q058 : Bérick « au camp d'Arkhan » (`berick2`) vs Brumeval : à raccorder à la fin de l'arc.
5. Q060 (niveau 22) et Q059 (30 lieux) ne sont pas des missions d'arc 1 : **laissées hors périmètre**.
6. Grakhul : 1100 PV (donnée) mais fiche v1.2 sans valeur chiffrée validée : à confirmer.
7. Le souffle de la brume n'est « la présence de Nyx » qu'**après** Q008 : les missions avant Q008 ne peuvent pas la nommer.

---

## 2. Nouvelle structure de la campagne de l'arc 1

Neuf missions principales + un épilogue court. Nombre d'actes volontairement **inégal**.

| # | Mission (id actuel) | Actes | Niv. | Statut |
|---|---|---|---|---|
| M1 | Le registre d'Édran (Q001) | 2 | 2 | refonte légère |
| M2 | Les lanternes éteintes (Q002) | 3 | 3–4 | refonte |
| M3 | Ce que Torven a vu (Q003) | 3 | 4–5 | refonte |
| M4 | La source amère (Q004) | 3 | 4–5 | refonte |
| M5 | **Le camp de Grakhul** (Q005 + boss) | **5** | 6–8 | **nouvelle structure** |
| M6 | Les noms du cimetière (Q006) | 4 | 5–7 | refonte |
| M7 | La page manquante d'Orlan (Q007) | 2 | 5–6 | courte (annexe) |
| M8 | **Le souffle du roi** (Q008) | **4** | 8–9 | refonte, boss d'arc |
| M9 | Les jours qui reviennent (Q057, Q058, Q061, Q064, A1-FIN) | épilogue | 8–10 | `[HÉRITÉ]` + mise en scène |

**Ordre conseillé `[PROPOSITION]` :** M1 → (M2, M3, M4 dans l'ordre libre, **monde ouvert**) → M6 (après M3, existant) → M5 (verrou souple : niveau 6 conseillé, aucune porte bloquée) → M8 (exige M2+M4+M6, existant) → M9. M7 se joue n'importe quand après M1.

**Rythme :** combat léger / exploration / combat dur / calme narratif en alternance. Pas de vague gratuite : chaque affrontement a une raison (§ « Raison » dans chaque fiche).
**Difficulté (cible type Elden Ring, sans absurdité) `[PROPOSITION]` :** les groupes de 2–4 ennemis punissent le joueur qui court au milieu ; aucun combat n'impose plus de 2 « vrais » ennemis simultanés avant le niveau 6 ; les élites sont des rencontres uniques et télégraphiées ; points de repos (feux de camp, village) avant chaque boss. Les valeurs chiffrées restent à équilibrer au test.

**Notes multijoueur (valables pour tout le dossier) `[PROPOSITION]` :** ennemis, élites et boss sont serveur-autoritaires ; la vie du boss et le nombre d'adversaires de rencontre s'adaptent au nombre de joueurs présents ; les étapes « inspect » et « collect » sont **individuelles** (chaque joueur progresse), les combats de boss et les événements défense/embuscade sont **partagés** ; les scènes de dialogue ne verrouillent pas la caméra des autres joueurs.

---

## 3. Fiches de production

### M1 — Le registre d'Édran (Q001)
1. **Id/titre :** `q001` « Le registre d'Édran » (2 actes).
2. **Place :** ouverture de l'arc, juste après le tutoriel. Débloque M2, M3, M4, M5, M7.
3. **Objectif narratif :** donner au joueur une raison de rester : des gens concrets, un village qui commence à se fissurer. `[ÉTABLI]` fonction de l'arc.
4. **Personnages :** Édran, Théobald, Aldric (accueil, scène A `[HÉRITÉ]`).
5. **Lieux :** maison d'Édran (village, zone sûre) ; étang de Sylwen ; Chêne des serments ; borne de l'est.
6. **Résumé :** des gobelins ont pillé la maison d'Édran `[ÉTABLI]`. Le joueur aide à récupérer le registre, puis le lit page par page sur les lieux qu'il décrit.
7. **Actes :**
   - *Acte I — Le pillage* `[PROPOSITION]` : trois gobelins fuient du village avec des pages du registre. Poursuite courte hors du village (lisière, ~60 m). Ils lâchent les pages quand ils sont touchés. Premier combat, tutoriel de combat réel (un gobelin à la fois, puis deux).
   - *Acte II — Les pages* `[ÉTABLI]` : inspecter les trois lieux (étang : naissance de Néria 1887 ; Chêne : promesse de Torven et Liora repoussée par la brume an 201 ; borne : « étranger au sceau noir » demandé vers le désert, an 214). Retour à Édran.
8. **Combats :** 3 gobelins (42 PV, entaille rapide). Niveau 2. Raison : pillage.
9. **Événements dynamiques :** un frelon géant isolé peut surgir sur le chemin du Chêne (aléatoire, léger).
10. **Exploration :** les trois lieux ; un indice optionnel près de la borne (traces de passage récentes).
11. **Boss :** aucun.
12. **Dialogues :** scènes A, B `[HÉRITÉ]`. Aucun texte nouveau écrit ici.
13. **Récompenses :** celles de `q001` `[HÉRITÉ]` ; aucune valeur nouvelle chiffrée.
14. **Conditions :** fin du tutoriel (`intro_done`).
15. **Transition :** Théobald répartit l'aide (scène B) vers M2/M3/M4.
16. **Dépendances :** aucune quête secondaire bloquante.

### M2 — Les lanternes éteintes (Q002)
1. `q002` (3 actes). 2. Après M1 ; requis pour M8.
3. **Objectif :** montrer que la brume n'est pas un temps ordinaire : quelque chose touche les lumières du village. Rien n'est nommé.
4. Maëlys, Thalor `[ÉTABLI, étape bible non faite]`, village.
5. Lanternes N (49,48), O (28,59), E (70,57) ; atelier de Maëlys ; échoppe de Thalor.
6. **Résumé :** trois lanternes éteintes, poussière grise, une traînée qui mène à une source de feux follets.
7. **Actes :**
   - *I — Les trois lanternes* : parcours des trois lieux, chacun avec un petit danger différent : N = gelées vertes dans les fourrés (2), O = chauves-souris sous le pont (2, volantes), E = frelons géants (2). Trois postures différentes (au sol, aérien, esquive de piqués). Chaque lanterne livre de la **poussière grise** à inspecter.
   - *II — Thalor* `[ÉTABLI, enfin ajouté]` : consulter les runes ; Thalor dit seulement « ce n'est pas de la suie » (aucune explication).
   - *III — La traînée* : les traces grises convergent vers une clairière humide ; 3 feux follets de brume (70 PV) attirent le joueur hors du sentier, un à la fois puis les trois ; bataille mobile (ils reculent). Retour Maëlys.
8. **Ennemis :** gelée verte, chauve-souris, frelon, feu follet de brume (`feu_brume`). Raison : la brume leur donne un territoire autour des lanternes.
9. **Événement :** à la lanterne E, une fois la poussière inspectée, la brume se rapproche (visibilité réduite 30 s) : « événement environnement ».
10. **Secrets :** une 4ᵉ lanterne brisée cachée dans un chemin latéral (optionnel, butin).
11. Aucun boss ; le dernier groupe de feux follets est le « pic ».
12. Dialogues Maëlys, Thalor `[HÉRITÉ]`/nouvelles répliques courtes `[PROPOSITION]`.
13. Récompense `q002` `[HÉRITÉ]` ; butin optionnel (4ᵉ lanterne). 14. M1 faite. 15. Mène à M8 (via M2+M4+M6). 16. Aucune.

### M3 — Ce que Torven a vu (Q003)
1. `q003` (3 actes). 2. Après M1 ; débloque M6 ; requis par Q057.
3. **Objectif :** premier indice du **cercle brisé** (souche noire). `[ÉTABLI]` — pas de preuve d'origine commune.
4. Torven, Liora (présence), village.
5. Souche noire (22,29), lisière ouest, route du bûcheron.
6. **Résumé :** Torven a vu « quelqu'un sans visage » à la souche. Il guide le joueur, puis veut y retourner.
7. **Actes :**
   - *I — Le chemin du bûcheron* : escorte de Torven (2 gobelins en embuscade sur le sentier ; Torven se met à couvert, ne combat pas ; mourir n'est pas possible mais il fuit si on échoue). `[PROPOSITION]` : il reste vivant (personnage établi).
   - *II — La souche* : inspecter la souche, un cercle brisé gravé dans la cendre (`[ÉTABLI]`). Torven recule et refuse d'approcher.
   - *III — L'homme sans visage* : élite `sans_visage` (320 PV, caster, « Copie déformée »), apparaît quand le joueur touche à la souche. Combat d'arène autour de la souche (la souche limite les angles de tir). Il ne parle pas. Il se dissout, ne laisse rien. Retour Torven.
8. **Ennemis :** 2 gobelins, 1 élite. Raison : l'élite garde le signe.
9. **Événement :** la brume monte pendant le combat contre l'élite (visibilité réduite).
10. **Secrets :** une hache de bûcheron cachée (butin).
11. **Boss mini :** `sans_visage` ; mécanique : ses « copies » imitent la dernière attaque du joueur (pattern existant).
12. Dialogue Torven `[HÉRITÉ]`. 13. Récompense `q003` `[HÉRITÉ]`. 14. M1. 15. M6 et Q057. 16. Aucune.

### M4 — La source amère (Q004)
1. `q004` (3 actes). 2. Après M1 ; requis pour M8, Q057.
3. **Objectif :** la brume empoisonne le quotidien (l'eau) ; Liora est directement touchée.
4. Liora, Miri (petite-fille), village.
5. Source (23,44) ; marais en amont ; prairie d'herbes.
6. **Résumé :** la source est amère ; Liora a besoin d'herbes et de savoir pourquoi.
7. **Actes :**
   - *I — La source* : inspecter la source ; l'eau est grise ; une gelée corrompue (90 PV) sort de l'eau.
   - *II — La récolte* : 3 herbes rares dispersées dans trois petits sites (un avec 2 vipères, un avec des frelons, un avec un démon des ronces **élite** 170 PV optionnel : s'il est vaincu, 2ᵉ herbe de meilleure qualité). Choix de risque.
   - *III — Le remède* : retour chez Liora ; temps d'attente de 20 s (« wait »). `[PROPOSITION]`
8. **Ennemis :** gelée corrompue, vipères, frelons, démon des ronces (optionnel). Raison : la brume renforce les créatures près de la source.
9. **Événement :** au retour, un loup-garou charge les herbes dans la prairie (courte défense du panier). 10. Secret : herbe doré cachée.
11. Élite optionnel : fouet de ronces (arc), lent mais lourd. 12. Scène D `[HÉRITÉ]`. 13. `q004` `[HÉRITÉ]`. 14. M1. 15. Q057/M8. 16. Aucune.

### M5 — **Le camp de Grakhul** (Q005 + boss), 5 actes
1. **Id :** `q005` « Le coffre de Bérick » enrichi (id conservé) + rattachement du boss `boss_orc_chief`.
2. **Place :** milieu de l'arc ; **comble le manque** noté dans arc01 §9 ; précède le milieu de Q058.
3. **Objectif narratif :** retrouver le coffre de Bérick, comprendre que les attaques sont **organisées**, affronter Grakhul, et trouver les **traces d'une menace plus grande** (bouclier + fiole) sans rien révéler.
4. **Personnages :** Bérick, Théobald (appel au secours), villageois, Griv (gobelin repenti `[ÉTABLI]`, en retrait : désertera après la chute de Grakhul), Grakhul.
5. **Lieux :** lisière est de la forêt → forêts de Sylvemousse (plusieurs zones) → camp gobelin (80,33) → clairière du chef (≈ 48,7) ; restes du camp de Grakhul (49,9).
6. **Résumé :** attaque de gobelins sur des villageois ; le convoi de Bérick a disparu ; chasse en forêt ; camp fortifié ; coffre ; combat de Grakhul ; traces d'une menace qui dépasse Grakhul.
7. **Actes :**
   - **Acte I — L'attaque dans la forêt.** *Ouverture dynamique :* en allant chercher Bérick, le joueur tombe sur 4 villageois encerclés par 5 gobelins. Les gobelins attaquent les villageois et le joueur ; **ils fuient dès qu'ils sont affaiblis** (comportement « retraite » à ~30 % PV) pour ne pas être tous tués : ils vont chercher d'autres gobelins. Bérick, blessé, dit que son convoi a disparu et que les gobelins « attendaient ». *Découverte :* des gobelins portent des **marchandises du convoi** et des brassards de signalisation : l'attaque est **organisée** (`[PROPOSITION]` : cela reste compatible avec « ruiné par les gobelins du camp de l'est » `[ÉTABLI]`). Zone d'action : lisière, ~100 m. Garantie de sécurité : le village reste sûr.
   - **Acte II — La traque.** Piste par plusieurs zones de forêt (au moins 3 zones de rencontres différentes), suivi de traces (marques de pas, roues du convoi, sang) avec **embuscades** possibles (2 gobelins + 1 guerrier orc, en hauteur ou en lisière). Au premier tiers, **événement inattendu** : un loup-garou isolé traque la même piste (« bête territoriale ») ; il peut attaquer à la fois joueur et gobelins (triangle de combat). Au deuxième tiers, une patrouille orque (2 guerriers) traverse : on peut l'éviter (furtivité simple : se baisser dans les fourrés) ou la combattre. Passage vers un **ancien secteur gobelin** : ruines d'un poste de garde, passage par une grotte courte (chauves-souris, 2 gelées) qui évite la grande route fortifiée. `[PROPOSITION]` : deux chemins (route à découvert = patrouilles ; grotte = pièges et créatures).
   - **Acte III — Le camp fortifié.** Camp (80,33), palissade, tours, archers, **zones de surveillance** (joueur repéré → alerte, renforts en 10–15 s), **pièges** (fosses à pieux, cordes piégées : visibles si le joueur observe), **ennemis plus forts** (guerriers orcs ×2, un **lieutenant** élite : « Brute du camp », un guerrier orc élite basé sur `orc_warrior` ; `[PROPOSITION]`, c'est **un guerrier orc existant** promu en élite par rôle d'encounter, pas une créature nouvelle). **Exploration récompensée :** réserve (butin), tente du forgeron (item), un prisonnier villageois à libérer (récompense : indice sur Grakhul). **Objectif :** récupérer le **coffre de Bérick** (`p_coffre`), sous le toit d'une tente centrale ; double fond avec **médaillon à la couronne fendue** `[ÉTABLI]` ; choix de Bérick (tout rendre / garder une part / troisième option) `[HÉRITÉ]` fait **au retour** (pas au camp). Possibilité d'approcher de façon furtive ou frontale.
   - **Acte IV — Grakhul.** Entrée dans la clairière **par le côté du camp brûlé** : Grakhul se tient debout, bouclier planté, le relève quand on franchit la limite `[ÉTABLI, A1.1]`. Combat en 2 phases `[ÉTABLI, A1.4]` : phase 1 « le chef tient la ligne » (≈100–60 %), phase 2 « la ligne se brise » (≈60–0 %) ; **mécanique transverse : la garde frontale** (arc frontal attaché au bouclier, compteur `coups_dans_garde`), patterns GRK-01…09 `[ÉTABLI]`. **Fenêtres de contre :** récupération de GRK-03/04/06/09. **Mécanique d'environnement :** les **piquets** de la clairière servent de bords dangereux (GRK-06 charge de rupture : si le joueur esquive vers un piquet il est gêné) et la brume ne s'élève pas dans la clairière (rien de surnaturel visible). **Joueur ne sait pas ce que Grakhul porte** : pas de réplique sur la fiole. Une ligne possible « Encore un. » `[À arbitrer, A1.1]`. Griv reste en retrait et fuit à la chute du chef.
   - **Acte V — Les traces.** Fouille des restes (49,9) : sur le **bouclier** un cercle brisé gravé ; à côté, **une fiole vide** `[ÉTABLI : « quelqu'un lui avait donné du courage en bouteille »]` ; fragment de **cire noire** marqué du cercle brisé `[ÉTABLI]`. Aucun nom, aucun commanditaire. Retour à Bérick (rend le coffre) puis à Théobald : « Ceci n'est pas fini. » La mission **se termine sur une question**, sans rien révéler de plus que le lore existant.
8. **Combats/ennemis :** A-I : 5 gobelins ; A-II : gobelins, guerriers orcs, 1 loup-garou, chauves-souris, gelées ; A-III : guerriers orcs, lieutenant élite, gobelins de garde ; **pas d'archers** (aucune fiche « gobelin archer » : voir §4, D1). Raison de chaque groupe : gardes du camp, patrouilles, renforts d'alerte.
9. **Événements dynamiques :** I attaque de village, II embuscade/patrouille, III alerte et renforts (vagues justifiées : le camp appelle), V aucun.
10. **Exploration :** 2 chemins en II, ruines, grotte, pièges, prisonnier, réserves ; secrets : passage dérobé dans la palissade nord, salle cachée sous la tente centrale avec une carte du camp.
11. **Boss :** voir Acte IV ; PV 1100 `[donnée]` ; garde frontale ; punitions de l'insistance (GRK-08) ; toute la fiche `A1_grakhul.md` est conservée sans changement.
12. **Dialogues :** Bérick (A-I, A-V), Théobald (V), Griv (un échange court avant IV) `[PROPOSITION]` ; textes à écrire séparément après validation. Pas de cinématique longue.
13. **Récompenses :** celles de `q005` `[HÉRITÉ]` ; butin du camp ; item de boss (non chiffré). Conséquences : Griv déserte ; Bérick reprend la route (`berick2`, camp d'Arkhan).
14. **Conditions de progression :** A-I terminé pour ouvrir A-II ; A-III peut se faire sans tuer tout le monde (furtif) ; A-IV nécessite d'avoir franchi la porte nord du camp ; A-V nécessite que Grakhul soit vaincu. Niveau conseillé 6–8.
15. **Transition :** Théobald → Q058 (médaillon, avec Néria), Q008 (cercle).
16. **Dépendances / secondaires :** Q058 (requiert M5 + M6) ; secondaire possible « Les pages du convoi » (rendre les marchandises aux villageois).

### M6 — Les noms du cimetière (Q006)
1. `q006` (4 actes). 2. Requiert M3 ; requis pour M8, Q058.
3. **Objectif :** donner un nom à ce que la brume recouvre : la tombe sans nom portant la couronne fendue `[ÉTABLI]`.
4. Néria, Édran (consultation), Bérick (indirect).
5. Cimetière oublié, tombe sans nom (12,9), stèle de l'Éclipse (21,15), ossuaire (9,19).
6. **Résumé :** Néria connaît chaque tombe. Elle guide le joueur dans le cimetière envahi.
7. **Actes :**
   - *I — L'entrée* : squelettes archers ×3 sur les murs, avance à couvert, grille à ouvrir.
   - *II — La stèle* : stèle de l'Éclipse, inscriptions sur les Cent Nuits ; apparition d'un nécromancien (48 PV) qui relève les squelettes (priorité : le tuer d'abord). `[ÉTABLI]` sur la stèle.
   - *III — L'ossuaire* : exploration sous terre (crypte courte, 3 salles, porte de pierre à clé trouvée dans la salle 2). Message `[ÉTABLI]` « Le roi est tombé ici. Le souffle est resté. » (inscription de l'ossuaire). Ennemis : squelettes, chauves-souris. *(Idée « porte qui s'ouvre avec des notes de musique » : à réserver aux donjons, **pas** ici.)*
   - *IV — La tombe sans nom* : découverte de la couronne fendue sur la tombe ; Néria demande de ne rien conclure. Retour.
8. **Ennemis :** squelette archer, nécromancien, chauve-souris. Raison : le cimetière est un lieu de la brume.
9. **Événements :** II relève ; IV calme total (pas de combat, tension narrative). 10. Secret : une tombe avec un nom : l'ancêtre de Bérick (clé de Q058) `[PROPOSITION]`.
11. Pas de boss ; le nécromancien est le « mini-pic ». 12. Dialogue Néria `[HÉRITÉ]`. 13. `q006` `[HÉRITÉ]`. 14. M3. 15. M8, Q058. 16. Aucune.

### M7 — La page manquante d'Orlan (Q007), annexe
1. `q007` (2 actes), courte. 2. Après M1 ; ouvre Q059.
3. Orlan cherche une page d'une carte ; Puits d'Aube (86,9).
4. Orlan. 5. Puits d'Aube.
7. *I — La route* : 1 groupe de lézards (2 hommes-lézards) sur le sentier. *II — Le Puits* : explorer, prendre la page, retour Orlan.
8. 2 hommes-lézards, 2 vipères. Raison : territoire. 9–11. Aucun. 12. Dialogue Orlan `[HÉRITÉ]`. 13. `q007` `[HÉRITÉ]`. 14. M1. 15. Q059 (hors périmètre). 16. Aucune.

### M8 — Le souffle du roi (Q008), 4 actes
1. `q008` (4 actes). 2. Sommet de l'arc ; exige M2+M4+M6.
3. **Objectif :** la manifestation du souffle ; apaisement **temporaire**, pas de victoire. `[ÉTABLI]` : « la présence s'est apaisée, elle n'est pas détruite ».
4. Selyne, Théobald, Néria (présence au cercle).
5. Cercle de la brume (17,12).
6. **Résumé :** Selyne mène au cercle ; la brume y prend la forme d'un chevalier sans visage à la couronne brisée `[ÉTABLI]`.
7. **Actes :**
   - *I — L'approche* : brume épaisse, **mécanique d'orientation** (balises de pierre à retrouver), feux follets et 2 loups-garous attirés par la brume.
   - *II — Selyne* : elle parle par morceaux, ne remplace pas les preuves. Aucun nom de Nyx avant la fin.
   - *III — L'écho* : combat contre `echo_brume` (élite 1400 PV, marquage au sol « Voile condensé »). **Mécanique :** la brume pose des zones au sol ; le joueur doit les quitter ; des **pierres du cercle** réagissent à la lumière (activer une pierre réduit la brume dans son rayon). *[PROPOSITION : la mécanique des pierres est neuve]*. Une seule phase en v1, ou deux si validé (adds ponctuels : 1 feu follet par phase).
   - *IV — L'apaisement* : la forme se dissout, pas de victoire ; Selyne confirme que c'est « un souffle ». **Seulement alors** `[ÉTABLI]` : Théobald explique qu'il s'agit d'un souffle de Nyx resté depuis la mort d'Aldaran.
8. **Ennemis :** feux follets, loups-garous, écho. Raison : lieu de la brume.
9. **Événements :** brume mouvante en I ; IV réunion au village (matin après, cinématique E `[HÉRITÉ]`).
10. **Secrets :** pierre cachée dans les ronces (raccourci).
11. **Boss :** écho de la brume (mécanique ci-dessus).
12. Dialogues Selyne/Théobald `[HÉRITÉ]` (`a1_theobald_apres`). 13. `q008` `[HÉRITÉ]` + conséquences : brume apaisée ; Kaël disponible. 14. M2, M4, M6. 15. M9. 16. Aucune.

### M9 — Épilogue : Q057, Q058, Q061, Q064, A1-FIN `[HÉRITÉ]`
Aucune refonte : ces quêtes restent courtes (déjà émotionnelles). **À faire :** mise en scène physique (Orlan à la borne, habitants au Chêne) et **combat optionnel** pour Q064 (3 loups-garous `wolf_brute`, déjà existant).
- Q058 : Bérick et le médaillon ; **choix `medaillon` : tombe / Bérick** `[ÉTABLI]`.
- Q061 : Néria et son père ; **promesse** `[ÉTABLI]`.
- A1-FIN : borne de l'est ; `arc01_termine`.
**Mystères laissés ouverts `[ÉTABLI]` :** qui a donné le courage à Grakhul ; sens de la couronne fendue / cercle brisé ; la borne grattée.

---

## 4. Points à trancher / risques
- **D1** (archers du camp) : aucune fiche « gobelin archer » ; les archers du camp doivent être retirés ou une fiche est à créer (non fait).
- **D2** : Grakhul 1100 PV donné mais aucun chiffre validé pour la fiche v1.2 : équilibrage à tester.
- **D3** : mécanique des pierres du cercle (M8) = nouvelle.
- **D4** : le lieutenant du camp (élite par rôle) = nouveau rôle, créature existante.
- **D5** : Q058 place de Bérick après M5 (`berick2`) : raccord à écrire.
- **D6** : la mission de vol `a9_envol` (arc 9) reste **provisoire** (idée « notes » rejetée par toi) ; refonte prévue avec l'arc 9.

## 5. Vérification (checklist)
- Enchaînement : Q001 → (Q002/Q003/Q004) → Q006 → Q005 → Q008 → épilogue. ✔ (dépendances existantes préservées).
- Lore respecté : aucun fait existant modifié ; secrets (fiole, cercle brisé, couronne fendue, Nyx avant Q008) gardés. ✔
- Contradictions de personnages : Bérick, Néria, Torven, Selyne conservés ; Torven n'est pas mis en danger mortel. ✔
- Combats variés : au sol, aérien, élite, caster, patrouille, boss à garde. ✔
- Longueur : 2 à 5 actes selon l'importance ; M7 courte. ✔
- Régions utilisées : lisière, forêt, cimetière, camp, clairière, cercle, puits. ✔
- Objectifs clairs, révélations à la fin (M8). ✔
- **Non fait :** implémentation dans `narratif/quetes/arc01.json`, compilation, test en jeu. Toutes les valeurs de seuils (30 % de fuite, zones, durées) sont des propositions.
