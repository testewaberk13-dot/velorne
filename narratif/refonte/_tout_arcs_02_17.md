# Refonte des missions principales — conventions communes (arcs 2 à 17)

**Statut : PROPOSITION À VALIDER (12/12/2026).** Rien n'est canon. Aucune donnée de jeu modifiée. L'arc 1 est dans `narratif/arcs/arc01_DOSSIER_RECONSTRUCTION_MISSIONS.md`.
Marques : `[ÉTABLI]` déjà validé (bible, jeu3d, données) · `[PROPOSITION]` nouveau, à valider · `[HÉRITÉ]` repris tel quel.

## Format d'une fiche mission (les 16 points de la directive, condensés)
Chaque mission : **1** id/titre · **2** place dans la campagne · **3** objectif narratif · **4** personnages · **5** lieux · **6** résumé · **7** actes (le cœur) · **8** combats/ennemis · **9** événements dynamiques · **10** exploration/énigmes/secrets · **11** boss et mécaniques · **12** dialogues/scènes · **13** récompenses/conséquences · **14** conditions de progression · **15** transition · **16** dépendances/secondaires. Les points sans contenu particulier sont indiqués « — » ou regroupés.

## Règles communes
- **Récompenses :** celles des quêtes existantes sont `[HÉRITÉ]`. Aucune valeur chiffrée nouvelle n'est inventée ; les butins de secrets sont des propositions non chiffrées.
- **Difficulté (cible type Elden Ring sans absurdité) :** les groupes punissent le joueur qui fonce ; les élites sont des rencontres uniques et télégraphiées ; repos (feu de camp / zone sûre) avant chaque boss ; aucun combat n'impose plus de 2 ennemis « sérieux » à la fois sans possibilité de les séparer. Valeurs chiffrées à équilibrer au test.
- **Multijoueur (non implémenté, à ne pas bloquer) :** ennemis/boss serveur-autoritaires ; PV des boss et taille des groupes mis à l'échelle du nombre de joueurs ; étapes `inspect`/`collect`/`talk` **individuelles**, combats de boss/défense/événements **partagés** ; scènes de dialogue sans verrou de caméra des autres joueurs ; choix narratifs **par joueur** (les conséquences de monde se votent ou suivent l'hôte : à arbitrer).
- **Énigmes :** pas de puzzle « jouer des notes » en mission ; réservé aux **donjons** (porte qui s'ouvre après avoir trouvé des notes) `[décision créateur 12/12]`.
- **Zones sûres réellement sûres** ; boss télégraphiés ; les patterns d'attaque des créatures sont ceux des 101 fiches `patterns_creatures.json` ; les 24 boss gardent leurs patterns.
- **Rien de nouveau n'est révélé avant son arc** : Nyx (pas avant Q008), le Sans-Nom, nature d'Aether/Nyx, fonction des sceaux, auteur du « premier oui » (arc 17 seulement).
- **Un indice répété (cercle brisé, cire noire, couronne fendue) ne prouve pas une origine commune.**
- **Les « bêtes provisoires » :** les créatures proposées par la bible (bête des dunes rouges, Brise-crête, Veilleur des vasières, Fendeur de basalte, Croc-de-marée, bête des herbes hautes…) sont représentées par des fiches existantes. Aucune fiche nouvelle n'est créée ici ; les modèles viendront avec les biomes (que tu m'enverras).
- **Archers :** aucune fiche « archer » dans les camps humains/gobelins ; on emploie `archer` de la fiche s'il existe (chevalier déchu, pirate noyé, squelette gelé, momie…).

## Incohérences et manques constatés (toute la campagne)
1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 24 150 (12), Malvorak 16 000 (13), Vaelor 31 050 (14). La bible dit déjà que l'Archipel est « l'une des régions les plus difficiles » : à arbitrer (décision de système n° 95).
2. **Niveaux de quêtes :** secondaires hors tranche (q024 niveau 56 dans l'arc 7 niveaux 27–30 ; q032 niveau 38 dans l'arc 12 niveaux 46–48 ; q063 niveau 12 dans l'arc 2) ; arc 15 saute de 56 (q062) à 78–90.
3. **Arc 17 sans région** (champ vide) : ses lieux sont éparpillés (seuil (12,294), Temple Enfoui (246,472), lampe d'Azhar (176,275), Citadelle (215,100), crypte (268,418), Terres Corrompues (246,400)).
4. **Arc 2 :** la chambre enfouie (a2_chambre) se déclenche sans combat obligatoire ; Zahrak est relié par `saga_desert`, pas par la chaîne Bible.
5. **Arc 5 :** la bible garde Ignaroth « en rumeur » jusqu'à la preuve ; le combat n'est jamais précédé d'une étape de recherche.
6. **Arc 9 :** `a9_envol` (vol appris) est provisoire (notes rejetées) : refaite dans le dossier de l'arc 9.
7. **Arcs 13–17 :** beaucoup d'étapes « Se rendre » seules : la refonte y met du jeu réel (voir dossiers).
8. **Q060 (niveau 22) et Q059 (30 lieux)** appartiennent à Brumeval mais traversent les arcs 2 à 5 : conservées telles quelles.

## Index
| Arc | Fichier |
|---|---|
| 1 | `../arcs/arc01_DOSSIER_RECONSTRUCTION_MISSIONS.md` |
| 2 | `arc02_refonte.md` |
| 3 | `arc03_refonte.md` |
| 4 | `arc04_refonte.md` |
| 5 | `arc05_refonte.md` |
| 6 | `arc06_refonte.md` |
| 7 | `arc07_refonte.md` |
| 8 | `arc08_refonte.md` |
| 9 | `arc09_refonte.md` |
| 10 | `arc10_refonte.md` |
| 11 | `arc11_refonte.md` |
| 12 | `arc12_refonte.md` |
| 13 | `arc13_refonte.md` |
| 14 | `arc14_refonte.md` |
| 15 | `arc15_refonte.md` |
| 16 | `arc16_refonte.md` |
| 17 | `arc17_refonte.md` |

---
# Décisions du créateur du 12/12/2026 (15:24) — intégrées
Direction générale validée ; propositions narratives et structures de missions validées « pour la suite du projet ». Sans confirmation à redemander.
1. **PV des boss :** pas d'augmentation systématique ; équilibrage **boss par boss** (niveau recommandé, difficulté réelle, mécaniques, mobilité/résistance, durée cible, place dans la progression). Grisebrume peut avoir moins de PV que Kragh. **Nérissa à vérifier** (pic artificiel).
2. **Niveaux :** changements de tranche autorisés s'ils restent cohérents ; arc 15 justifié (voir dossier : montée lissée 56 → 90 + garde-fous) ; secondaires hors tranche corrigées (q063, q024, q032).
3. **Arc 17 :** libre choix ; **création d'une région autorisée** → décision : région inédite **« Les Confins du Premier Souffle »** (`arc17_region_confins.md`).
4. **Mécaniques validées :** froid, marées, chaleur, courants, montures, mirages — à garder **simples**, pensées UE5, multijoueur, performances (voir « Cahier technique des mécaniques » plus bas).
5. **Boss final Nyrathos** et **boss optionnel Oracle enfoui** validés ; intégrés à la continuité (`boss_nyrathos_oracle.md`).
6. **Vol et donjons :** mission du vol (sylphes célestes, sans notes) validée ; cercle des sylphes = clé de la galerie validé ; **distinction conservée** : épreuves aériennes ≠ énigmes musicales de donjon.
7. **Consigne de procédure :** ne pas modifier les données de jeu avant que les dossiers et leurs dépendances soient propres → fait ici (aucune donnée de jeu modifiée) ; préparation de l'intégration dans `INTEGRATION_PREPARATION.md`.

## Équilibrage des boss — méthode et tableau
**Méthode :** `PV = DPS_de_référence(niveau recommandé) × durée_cible × part_de_temps_où_le_boss_est_touchable`. Le DPS de référence se **mesure au test** (aucun chiffre inventé ici). Durées cibles `[PROPOSITION]` : boss d'arc 4–6 min (arcs 2–6), 6–9 min (arcs 7–14), 9–14 min (dragons, Nyrathos). Mécaniques qui font perdre du temps de dégâts (garde de Grakhul, phases d'invulnérabilité, fuites) autorisent *moins* de PV, pas plus.
| Boss | Niveau rec. | PV données | Statut |
|---|---|---|---|
| Grakhul | ~8 | 1 100 | cohérent (garde persistante) — à tester |
| Zahrak | 10 | 3 200 | OK |
| Kragh | 14 | 7 600 | OK |
| Mère Grisebrume | 18 | 5 200 | OK si mécanique des lanternes |
| Ignaroth | 22 | 10 500 | OK |
| Capitaine Morne | 24 | 10 350 | OK (noyés relèvent) |
| **Nérissa** | **29** | **37 950** | **À VÉRIFIER : ×3 par rapport aux voisins ; ordre de grandeur cible proposé 15 000–19 000 (interpolation Morne/Bralok + 3 phases)** — à confirmer au test |
| Bralok | 34 | 13 225 | OK |
| Lumenor | 37 | 16 675 | OK |
| Ssyrath | 40 | 18 975 | OK |
| Azhar | 44 | 20 125 | OK |
| Gorvak | 48 | 24 150 | OK |
| Malvorak | 51 | 16 000 | à vérifier : plus bas que Gorvak ; compensé par 3 phases + adds ? |
| Vaelor | 54 | 31 050 | OK |
| Skald | à fixer | 27 600 | à placer (secondaire q010) |
| Gardiens d'épreuve | 66–85 | 42 000–58 000 | à calibrer |
| Varkharys / Néragor | 80 / 88 | 150 000 / 165 000 | **recalculés** au niveau rec. |
| Tharz'ul | 90 | 175 000 | à calibrer |
| Nyrathos | 90 | 46 000 | **à recalculer** (plusieurs phases, 9–14 min) |
| Oracle enfoui | 88 | 59 800 | à calibrer (optionnel) |

## Cahier technique des mécaniques validées (UE5, multijoueur, performances)
Principe : **un paramètre de monde + un effet sur le personnage**, jamais une simulation lourde.
| Mécanique | Implémentation légère | Multijoueur | Performance |
|---|---|---|---|
| Froid (arc 3) | volumes « zone froide » + valeur de froid par joueur (récupération d'endurance −x %) ; abris = volumes inverses | état par joueur, réplication d'un float | 0 simulation ; volumes statiques |
| Marées (arcs 4, 7) | cycle de temps serveur → hauteur d'eau (matériau + collision par paliers) | cycle **déterministe** depuis l'heure serveur | un seul paramètre de matériau global |
| Chaleur (arc 5) | volumes de chaleur + dégâts continus à intervalle ; abris de refroidissement | par joueur | dégâts toutes les 0,5 s, pas à chaque frame |
| Courants (arc 7) | volumes avec vecteur de poussée appliqué au mouvement | prédiction côté client ; vecteur constant | vecteurs constants, pas de fluide |
| Montures (arc 8) | personnage secondaire (capsule) avec mouvement dédié | propriétaire = joueur ; réplication standard | une mesh + une capsule |
| Mirages (arc 11) | faux décors activés/désactivés par heure + réaction à la proximité (marqueur « réel » au toucher) | décor purement visuel côté client ; vérité serveur | matériau/LOD, pas d'acteur supplémentaire lourd |
| Alternance des deux lumières (Confins) | cycle serveur → paramètre global lumière/ombre → règles de combat | cycle déterministe | un paramètre de collection de matériaux |
# Arc 2 — Les sables qui se souviennent (Désert d'Arkhan) — refonte `[PROPOSITION]`
Niveaux 6–10 `[ÉTABLI]`. Entrée : `arc01_termine`. Sortie : `arc02_termine` (Tarek signale une caravane de matériel vers les cols → arc 3).
**Existant `[ÉTABLI]` :** caravane de Nadir, eau comptée de Zaïra, borne renversée à plaque au cercle brisé, puits, salle des jarres, bête des dunes rouges (facultative), convois de matériel de fouille, chambre enfouie, adversaire masqué non identifié (bible 2.55), réserves communes, boss Sultan Zahrak (3 200 PV ; indices « Contre la peur », « On le lui a offert »), blessure de Nadir en couvrant un civil (2.59). Le Sans-Nom reste non nommé.
**Bestiaire :** pillard 130 PV, guerrier des sables 190, serpent des sables 90, chacal 150, djinn 620 (lame de sable), momie archère 120, momie ancienne 700 ; boss Zahrak.
**Lieux :** camp d'Arkhan (113,38), caravane ensablée (132,30), borne (124,41), puits asséché (142,50), piste nord (170,12), relevés sud (108,60), chambre enfouie (170,45), palais en ruines de Zahrak.
**Tonalité :** l'eau est une monnaie ; la peur sert à contrôler. Les ennemis ont des raisons (soif, dettes, ordres), pas seulement des PV.

## M1 — La route d'Arkhan (`a2_route`) — 2 actes
- *Acte I — Le paquet :* Édran confie un paquet de copies (pas l'original du registre) `[ÉTABLI]`. Départ de Brumeval par la borne de l'est.
- *Acte II — La traversée :* trajet à pied d'environ 4 min (lisière → sable). Premier contact avec la chaleur (endurance qui baisse plus vite hors ombre `[PROPOSITION]`). Rencontre : 2 chacals de poursuite, puis une tempête de sable courte (visibilité réduite, repères = cairns). Arrivée au camp d'Arkhan (113,38). Combat : 2–3 chacals. Pas de boss. Transition : Nadir.
- Dépendances : `arc01_termine`. Secrets : une jarre cachée dans une dune (butin). Dialogue `a2_paquet`, `a2_nadir` `[HÉRITÉ]`.

## M2 — Les outres perdues (`a2_outres`) — 4 actes
- *Raison narrative :* l'eau manque ; des pillards ont dispersé les outres d'une caravane ensablée (132,30).
- *Acte I — La caravane ensablée :* 3 pillards (130 PV) attaquent des caravaniers ; deux fuient dès qu'ils sont blessés (retraite à ~30 % PV, `[PROPOSITION]`). Le joueur protège le chef de convoi 60 s.
- *Acte II — Les outres dispersées :* trois outres, trois dunes : (1) piège de sable mouvant (esquiver), (2) nid de 3 serpents des sables (émergence mordante, télégraphiée), (3) gardée par 1 guerrier des sables. Exploration en cercle autour de (132,30).
- *Acte III — Zaïra :* retour au camp, tension : Zaïra rationne ; un caravanier accuse un autre de vol (scène, sans combat).
- *Acte IV — Le choix `[ÉTABLI]` :* caravane / habitants / Zaïra (distribution contrôlée). Conséquence : réputation avec Zaïra ou Nadir (drapeau, pas de gameplay).
- Boss : aucun. Événement dynamique : à l'acte II, une tempête réduit la visibilité 20 s.

## M3 — La borne renversée (`a2_borne`) — 3 actes
- *Acte I — La borne (124,41) :* examen ; la plaque au cercle brisé `[ÉTABLI]`. Fouille des environs : traces de camion à bêtes, marques de pioche (convois de matériel de fouille).
- *Acte II — La filature :* des traces mènent à un camp déserté ; embuscade de 2 pillards + 1 guerrier des sables « payés pour fermer la bouche » (ils ne savent rien d'important).
- *Acte III — Hakim :* le forgeron analyse la plaque : il reconnaît une soudure d'atelier, jamais une origine. Aucune conclusion (règle : un indice répété ne prouve rien). Tarek en témoin.
- Secrets : un ancien relais d'eau comblé (butin). Dépendance : débloque a2_chambre.

## M4 — Le fond du puits et la salle des jarres (`a2_puits`) — 4 actes
- *Acte I — La descente (142,50) :* descente en corde, séquence verticale (dégâts de chute évités par la corde ; une corde coupée peut forcer un raccourci de plateforme).
- *Acte II — La réserve souterraine :* exploration en salles : jarres vides, jarres cachées (butin), traces humaines récentes.
- *Acte III — Les occupants :* 4 serpents des sables en vagues **justifiées** (ils nichent dans la réserve) ; 1 guerrier des sables embusqué dans un coin sombre.
- *Acte IV — L'objet rare `[ÉTABLI]` :* un objet porte encore le nom de son propriétaire ; choix : le garder / le remettre à la communauté / le rendre. Conséquence : confiance de Nadir.
- Boss : aucun. Événement : éboulement partiel à la sortie (course de 15 s).

## M5 — Les trois itinéraires (`a2_itineraires`) — 3 actes `[PROPOSITION]`
- *Acte I — Les relevés :* trois routes (caravane ensablée (132,30), piste du nord (170,12), relevés du sud (108,60)) ; le joueur choisit l'ordre.
- *Acte II — Une scène par route :* nord = embuscade de pillards sur une corniche ; sud = marais de sel avec 2 djinns (lame de sable) ; caravane = comptage de convois (inspect). Chacune apporte un indice sur *qui commande les convois* (sans nom).
- *Acte III — Oraz :* confrontation avec Oraz (dresseur de bêtes) sur ses relevés falsifiés ; dialogue à choix (accuser / écouter), sans combat obligatoire.

## M6 — La chambre enfouie (`a2_chambre`) — 4 actes
- *Acte I — L'accès (170,45) :* ensablé ; creuser en activant 3 poulies (mini-environnement).
- *Acte II — La chambre :* salles de fouilles illégales, outils, plans ; 4 momies archères (120 PV) comme gardes anciennes (la chambre est ancienne, pas celle des pillards).
- *Acte III — L'adversaire masqué `[ÉTABLI, non identifié]` :* silhouette masquée arrache la plaque et fuit par les toits du relais. **Poursuite sur les toits** (parkour simple, obstacles), 3 pillards en renfort.
- *Acte IV — Le choix `[ÉTABLI]` :* poursuivre / protéger le témoin / sécuriser la plaque restante. Aucune version ne révèle l'identité (bible 2.55). Le masque ne parle pas.
- Événement : effondrement partiel (course).

## M7 — Le sceau d'Arkhan : le Sultan Zahrak (`saga_desert`) — 5 actes
- *Acte I — La route du palais :* convoi vers le palais en ruines ; patrouille de 4 guerriers des sables + 1 djinn.
- *Acte II — Les cours :* palais en ruines ; mécanique « eau » : fontaines à réactiver qui éteignent un brasier de peur (les ennemis sont plus agressifs dans le noir).
- *Acte III — Les cachots :* civils captifs ; **Nadir blessé en couvrant un civil** `[ÉTABLI, 2.59]` pendant l'assaut ; le joueur le protège ou le relève.
- *Acte IV — Zahrak (boss, 3 200 PV `[ÉTABLI]`)* : combat en 2 phases `[PROPOSITION]` : phase 1 contrôle de zone (sable, lames) ; phase 2 « peur » (réduit la visibilité, pattern de ruée). Fenêtres de contre après chaque ruée. Pas de révélation, seulement « Contre la peur » et « On le lui a offert » (rejoignent la plaque sans prouver une main).
- *Acte V — L'après :* Nadir revient ; transition vers a2_reserves.
- Récompense `[HÉRITÉ]`. Note multi : phase 2 réduit la visibilité par joueur.

## M8 — Les réserves communes (`a2_reserves`) — 2 actes
- *I — L'organisation :* répartir les jarres entre camp, caravane et habitants (choix de répartition, aucun combat).
- *II — Le départ :* Tarek signale une caravane de matériel vers les cols. Transition arc 3 (flag `arc02_termine`). Dialogues `a2_reserves` `[HÉRITÉ]`.

## Secondaires `[HÉRITÉ]` (courtes) et dépendances
- `a2_bete` (bête des dunes rouges, guerrier des sables provisoire, choix plaques/corps) ; `q063` (dettes de Bérick, 3 pillards, choix 500 or / médaillon / paix) — **niveau corrigé 12 → 10** (tranche de l'arc 2 : 6–10) `[VALIDÉ 12/12]`.
- Dépendances : M1→M2/M3→M4→M5→M6→M7→M8. M2 et M3 parallèles.
- **Vérification :** chaînage ✔ ; lore ✔ (masqué non identifié, Sans-Nom non nommé) ; combats variés (pillards, serpents, djinns, momies, boss) ✔ ; durée proportionnée ✔.
# Arc 3 — Le col des serments (Pics de Givrenuit) — refonte `[PROPOSITION]`
Niveaux 11–14 `[ÉTABLI]`. Entrée `arc02_termine` → sortie `arc03_termine` (descente vers les marais).
**Existant `[ÉTABLI]` :** Orélia (veilleuse), cloche de Tavik, Sœur Brume, col fermé par Yrsa, cordes gelées, cairns déplacés et faux signal (signaux sabotés contre paiement), registre des passages (destination Grisebrume), Brise-crête (facultatif), écho sous la glace, boss Kragh l'Alpha blanc (7 600 PV ; son sceau « comme une médaille offerte »). Rôles de la bible adoptés pour Tavik (gardien de cloche) et Yrsa (gardienne du passage) `[CHOIX n° 94]`.
**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.
**Lieux :** relais des cols (210,40), corniche (230,22), cairns (228,30), cavité (250,45), convoi enseveli (220,60), lac gelé Glaçâme (212,50).
**Tonalité :** montagne = confiance. Les sabotages sont humains (argent), la montagne est seulement dure. Mécanique transverse `[PROPOSITION]` : **froid** (la barre d'endurance récupère plus lentement hors abri ; abris = feux).

## M1 — Le relais des cols (`a3_relais`) — 2 actes
- *I — Les volets :* réparer les volets du relais (210,40) ; 2 loups des neiges attirés par la lumière.
- *II — Le jugement d'Orélia :* préparatifs inspectés (inventaire : vêtements, cordes) ; dialogue `a3_orelia`. Aucun boss. Transition : cordes.

## M2 — Les cordes gelées (`a3_cordes`) — 4 actes
- *I — La corniche (230,22) :* grimper pour récupérer les cordes ; segments de glace glissante (esquive limitée).
- *II — Le bruit :* le bruit attire 3 loups des neiges + 1 harpie qui plonge depuis le haut (télégraphie sonore).
- *III — La passerelle qui cède `[ÉTABLI]` :* deux membres du groupe séparés ; **événement dynamique : temps limité (60 s)**.
- *IV — Le choix `[ÉTABLI]` :* secourir le blessé du ravin ou sécuriser le groupe en haut ; l'autre côté est sauvé plus tard avec un malus de confiance (drapeau).
- Boss : aucun. Secrets : cache de rations sous la corniche.

## M3 — Les pierres déplacées et le faux signal (`a3_signaux`) — 4 actes
- *I — Les cairns (228,30) :* comparer deux séries de cairns (inspect) ; indice : pierres déplacées à la main, pas par l'avalanche.
- *II — Tavik :* gardien de cloche ; dialogue ; il nie puis cède.
- *III — Le faux signal :* la cloche sonne à contretemps ; **défense** des vivres contre 3 archers gelés pendant 90 s (zone de défense, 2 chemins d'approche).
- *IV — Le payeur :* trace d'un paiement (sans nom), Tavik jure n'avoir rien reçu directement. Dépendance : alimente a3_convoi.

## M4 — Les vivres disparus (`a3_vivres`) — 3 actes
- *I — La cavité (250,45) :* grotte courte : 2 mages du givre, glace fine (chute possible).
- *II — Sœur Brume :* dialogue ; elle sait qui a entendu la cloche ; aucune révélation du Sans-Nom.
- *III — Le partage `[ÉTABLI]` :* refuge / patrouille / voyageurs bloqués ; chaque choix change qui reste au col pendant a3_convoi.

## M5 — Le convoi enseveli (`a3_convoi`) — 4 actes
- *I — L'avalanche (220,60) :* déblayer (inspect répété) ; ours des glaces élite attiré (2 200 PV, balayage de patte, lent mais lourd) : **combat de zone** avec 2 pylônes d'abri.
- *II — Le convoi :* caisses, registre des passages (destination Grisebrume) `[ÉTABLI]`.
- *III — Le registre :* Orélia et Tavik décident quoi en faire (`a3_registre`).
- *IV — L'écho sous la glace `[ÉTABLI]` :* en sortant, la glace craque ; écho du givre (élite 2 600 PV, cercle de gel) : survivre à 2 cycles de gel puis le briser.

## M6 — Le sceau de Givrenuit : Kragh (`saga_neige`) — 5 actes
- *I — La traque :* piste dans les cimes, harpies et loups ; point de repos.
- *II — La tanière :* terrain à ponts de glace ; piège à lames de glace évitable.
- *III — Kragh (boss, 7 600 PV `[ÉTABLI]`) :* alpha de meute : appelle 2 loups à chaque phase ; charge basse suivie d'un saut ; **mécanique d'environnement** : les cristaux de glace pilier du sol servent de couverture (cassés par ses charges). 2 phases `[PROPOSITION]`.
- *IV — La médaille :* son sceau « comme une médaille offerte » ; rien de plus ; **ne révèle pas** qui l'a offerte `[ÉTABLI]`.
- *V — Retour au col :* Orélia, fin de l'arc.

## Secondaires `[HÉRITÉ]` + dépendances
- `a3_brisecrete` (ogre des glaces provisoire, choix achever/repousser). Dépendances : M1→M2/M3→M4→M5→M6. Transition : descente vers les marais, registre « Grisebrume ».
- **Vérification :** chaînage ✔ ; Kragh a une raison (alpha de meute, sceau offert) ✔ ; pas de puzzle de notes ✔ ; combats variés (loups, harpies, archers, mages, ours, écho, boss) ✔ ; PV Kragh 7 600 inférieur à ce que la progression suggère : voir `00_CONVENTIONS`.
# Arc 4 — La brume des dettes (Marais de Grisebrume) — refonte `[PROPOSITION]`
Niveaux 15–18 `[ÉTABLI]`. Entrée `arc03_termine` → sortie `arc04_termine` (caisses vers Cendrefeu).
**Existant `[ÉTABLI]` :** contamination de l'eau, carnet de Brin, témoin silencieux, barque à cire noire, pieux sous l'eau, Veilleur des vasières (facultatif), registre des remèdes, passeur Gobo (passage secret), digue attaquée, confession de Mère Odile (remède incomplet caché), cire noire, boss Mère Grisebrume (5 200 PV, « remède inachevé »), raccord claude : Odile garde le dernier remède de Grisebrume (À VALIDER).
**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.
**Lieux :** lanternes (36,100) (60,110), prélèvements (25,95) (55,125) (75,105), pieux (48,115), cabane de la guérisseuse (30,110), digue (50,95).
**Tonalité :** dette et silence ; peu de monstres « méchants », beaucoup de gens qui ont caché quelque chose par peur. Mécanique transverse `[PROPOSITION]` : **marée** (zones submergées selon un cycle ; certains passages ne s'ouvrent qu'à marée basse).

## M1 — Les lanternes noyées (`a4_lanternes`) — 3 actes
- *I — Le support 1 (36,100) :* plateformes sur pilotis ; moustiques géants (nuées, piqué).
- *II — Le support 2 (60,110) :* marée montante ; il faut agir avant la crue (temps, 90 s).
- *III — Le support 3 :* 3 chasseurs des marais (lancer de harpon, couvert dans les roseaux) ; Gobo, passeur, regarde sans intervenir `[ÉTABLI]`.
- Récompense `[HÉRITÉ]`. Transition : Gobo.

## M2 — La source trouble (`a4_source`) — 4 actes
- *I-III — Trois prélèvements :* (25,95) clairière à ombres du marais ; (55,125) étang à sirènes des brumes (leurres sonores) ; (75,105) vase profonde (sable mouvant).
- *IV — Mère Odile :* analyse ; elle détourne la conversation sur les remèdes. Alimente M5.

## M3 — Les pieux sous l'eau (`a4_pieux`) — 3 actes
- *I — La marée basse (48,115) :* attendre ou plonger ; examiner les pieux.
- *II — Les marques :* cire noire sur les pieux `[ÉTABLI]` ; barque abandonnée avec un témoin silencieux (PNJ qui ne parle pas).
- *III — Brin :* confrontation : Brin a vu la barque passer ; carnet ; aucune accusation prouvée.

## M4 — Le registre des remèdes (`a4_remedes`) — 3 actes
- *I — La cabane (30,110) :* comparer le registre aux ventes ; exploration d'une cave (butin).
- *II — La preuve :* le registre montre un remède incomplet retiré.
- *III — Décision avec Odile `[ÉTABLI]` :* elle avoue le remède caché (confession, `a4_odile_remede` `[À VALIDER]`).

## M5 — L'attaque sur la digue (`a4_digue`) — 4 actes
- *I — Préparation :* renforcer la digue (3 postes) ; Brin pose des pièges à sel (`[PROPOSITION]` : ralentit les revenants).
- *II — L'attaque :* **défense** de la digue en 3 vagues justifiées (un faux signal les attire) : 4 revenants noyés (archers) + 2 ombres du marais ; la vague 3 contient un revenant « chef » (élite par rôle, existant).
- *III — Le passeur accusé `[ÉTABLI]` :* Gobo a transporté des caisses sans connaître leur contenu ; un habitant veut le frapper.
- *IV — Le choix `[ÉTABLI]` :* l'en empêcher ou le laisser répondre seul.
- Événement : crue soudaine à la vague 3 (zone dangereuse).

## M6 — Le sceau de Grisebrume : Mère Grisebrume (`saga_marais`) — 5 actes
- *I — Le chemin du sud :* vase, brume réduisant la visibilité ; chasseurs et ombres.
- *II — La clairière aux lanternes :* retrouver les anciennes lanternes de Grisebrume (balises) pour dissiper la brume.
- *III — Grisebrume (boss, 5 200 PV `[ÉTABLI]`) :* ombres invoquées, vagues de brume ; **mécanique** : les lanternes réduisent ses défenses ; elle porte un « remède inachevé » `[ÉTABLI]`.
- *IV — Le remède :* elle tient dans sa main un remède incomplet ; **Odile reconnaît l'écriture** `[PROPOSITION, À VALIDER]`.
- *V — La conséquence :* l'eau s'éclaircit ; la veille (M7).

## M7 — Un soir de veille (`a4_veille`) — 1 acte (scène)
- Veille sur la digue ; dialogues `a4_veille` ; transition : caisses vers Cendrefeu. Choix : aucun.

## Secondaires `[HÉRITÉ]`
- `a4_veilleur` (ombre du marais provisoire, choix tuer/détruire ce qui l'attire).
- **Dépendances :** M1→M2→(M3/M4)→M5→M6→M7. **Vérification :** chaînage ✔ ; Odile/Grisebrume cohérents (À VALIDER) ✔ ; combats : harcèlement, défense, boss ✔ ; incohérence PV : Grisebrume 5 200 < Kragh (voir conventions).
# Arc 5 — Le cœur qui brûle (Cratère de Cendrefeu) — refonte `[PROPOSITION]`
Niveaux 19–22 `[ÉTABLI]`. Entrée `arc04_termine` → sortie `arc05_termine` (carnets de livraison vers la côte).
**Existant `[ÉTABLI]` :** Kaïra (gardienne de la forge), Dorn (contremaître qui a caché un accident), Pyra (technicienne/marchande), Ember (maître runique ; apprenti vengeur selon la bible, CHOIX n° 94), conduite fendue, marteau perdu, traces dans la scorie, Fendeur de basalte (facultatif), noms effacés du registre d'accidents, sabotage d'Ember, atelier clandestin, pièce étrangère réparée, boss Ignaroth (10 500 PV, rumeur jusqu'à la preuve).
**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.
**Lieux :** conduite (125,100), galerie abandonnée (140,90), enclume brisée (150,95), coulée pétrifiée (176,130), forge, chambre thermique.
**Mécanique transverse `[PROPOSITION]` :** **chaleur** (zones de lave infligent des dégâts continus ; la forge fournit des abris de refroidissement) ; pressions des conduites comme puzzle environnemental.

## M1 — La conduite fendue (`a5_conduite`) — 3 actes
- *I — La fissure (125,100) :* repérer la fissure ; **dérivation** à installer (puzzle environnemental : 2 vannes à ouvrir dans l'ordre).
- *II — Les salamandres :* 4 salamandres (jet de braise) sortent de la conduite fendue ; combat dans un espace étroit (utiliser l'esquive latérale).
- *III — La forge :* retour à Kaïra ; transition.

## M2 — Retrouver le marteau (`a5_marteau`) — 4 actes
- *I — La suie (140,90) :* traces de suie jusqu'à une galerie abandonnée ; chauves-souris ardentes (piqués).
- *II — La galerie :* exploration, 2 orcs de la forge « squatteurs » ; piège de plaque de pression.
- *III — Le marteau :* trouvé près d'un éboulement ; la galerie menace de céder (événement : effondrement, 30 s pour sortir).
- *IV — Le choix `[ÉTABLI]` :* rendre le marteau à la forge ou sécuriser l'abri.

## M3 — Les traces dans la scorie (`a5_scorie`) — 4 actes
- *I — L'enclume brisée (150,95) :* examiner l'enclume ; traces d'un lourd mécanisme.
- *II — La piste :* suivre une trace de basalte brisé.
- *III — Le Fendeur de basalte `[ÉTABLI, forme provisoire]` :* **élite** : élémentaire de braise (760 PV, anneau de braises) renforcé par le rôle ; arène : sol volcanique avec dalles qui se refroidissent.
- *IV — La pièce :* débris étrangers récupérés (pièce métallique non locale `[ÉTABLI]`).

## M4 — Les noms effacés (`a5_noms`) — 3 actes
- *I — La coulée (176,130) :* comparer les noms du registre aux traces.
- *II — La galerie des disparus :* exploration d'une salle commémorative ; salamandres (2) et mage de cendre.
- *III — Dorn :* confrontation ; il avoue avoir caché un accident `[ÉTABLI]` ; choix de ce qu'on en fait (public/privé).

## M5 — Éteindre sans détruire (`a5_sabotage`) — 4 actes
- *I — Ember :* rattraper Ember qui veut saboter ; dialogue `a5_ember` ; il fuit vers la forge.
- *II — Poursuite :* à travers les ponts de lave (parkour simple).
- *III — La surchauffe :* **défense** de la forge : 4 chauves-souris ardentes + 2 mages de cendre pendant que la pression monte ; le joueur doit **fermer 3 vannes** en parallèle de l'attaque.
- *IV — Après :* Ember désarmé, sans mise à mort.

## M6 — Le cœur de la conduite (`a5_coeur`) — 4 actes
- *I — La descente :* chambre thermique ; 3 mages de cendre.
- *II — L'atelier clandestin `[ÉTABLI]` :* salle cachée, plans, pièces étrangères.
- *III — La pièce réparée :* montrer à Pyra la pièce étrangère ; identité inconnue (règle bible).
- *IV — La rumeur d'Ignaroth :* la preuve rend sa recherche possible.

## M7 — Le sceau de Cendrefeu : Ignaroth (`saga_volcan`) — 5 actes
- *I — La route du cratère :* pont de lave et salamandres.
- *II — Les galeries :* groupes d'élémentaires et d'orcs.
- *III — Ignaroth (boss, 10 500 PV `[ÉTABLI]`) :* gardien de braise ; 2 phases `[PROPOSITION]` : phase 1 piliers de lave ; phase 2 coulées ciblées ; **mécanique** : refroidir un pilier avec l'eau d'une conduite ouvre une fenêtre de dégâts.
- *IV — Le sceau :* indice sans révélation (« comme don », cf. motif des arcs 3 et 4).
- *V — Kaïra :* fermeture de l'arc.

## M8 — Vers la Côte des Épaves (`a5_route`) — 1 acte (scène)
- Kaïra remet les carnets de livraison ; transition arc 6.

## Secondaires et vérification
- `a5_scorie` contient déjà le Fendeur (provisoire). **Dépendances :** M1→M2→M3→M4→M5→M6→M7→M8. **Vérification :** Ignaroth atteint seulement après la preuve ✔ ; Ember non tué ✔ ; combats avec environnement (lave, vannes) ✔ ; pas de puzzle de notes ✔.
# Arc 6 — Les épaves n'ont pas oublié (Côte des Épaves) — refonte `[PROPOSITION]`
Niveaux 23–26 `[ÉTABLI]`. Entrée `arc05_termine` → sortie `arc06_termine` (carte des courants de Sira vers l'Archipel).
**Existant `[ÉTABLI]` :** Nyméa (capitaine du port), Corven, Sira (vigie/charpentière), Néria voyageuse (soupçonnée d'avoir vendu une route : elle a caché un passage pour protéger un témoin, « J'ai caché une route, pas vendu des vies »), manifestes falsifiés, navire aux voiles grises, capitaine capturé, Croc-de-marée (facultatif), note sur Séraphel et l'île noire au sud-est, boss capitaine Morne (10 350 PV), Q017/Q018/Q023 jeu3d.
**Bestiaire :** pirate noyé 300 (archer), crabe des épaves 260, serpent des mers 1 500 (zone d'eau), capitaine Morne.
**Lieux :** bateau sans équipage (22,190), îlot du marin (10,200), Fortune grise (70,200), épave récente (55,205), phare éteint (22,158), baie, port du Fjord des Baleines.
**Mécanique transverse `[PROPOSITION]` :** **embarcation** (barque de port pour le trajet sur l'eau), brouillard de côte.

## M1 — Le signal dans la brume (`a6_signal`) — 4 actes
- *I — Nyméa :* signal reçu ; dialogue.
- *II — Le bateau sans équipage (22,190) :* barque à rames ; abordage ; 3 pirates noyés (archers dans le brouillard).
- *III — Le marin réfugié (10,200) :* sauvetage sur un îlot ; marée montante (temps).
- *IV — Le retour :* le marin parle d'un navire aux voiles grises (indice).

## M2 — Les trois épaves (`a6_epaves`) — 4 actes
- *I — La Fortune grise (70,200) :* plongée courte (apnée limitée) ; inspect.
- *II — L'épave récente (55,205) :* fouille, crabes des épaves (pincement frontal).
- *III — Le journal `[ÉTABLI, Q023]` :* registre du phare éteint (22,158) ; interrogation de Maelor (port).
- *IV — Les manifestes :* comparaison des manifestes falsifiés ; chaîne : *qui a signé ?* (non nommé).

## M3 — Le doute envers Néria (`a6_neria`) — 5 actes
- *I — Interroger sans accuser :* Néria ; choix de ton (affecte `promesse_neria` rappelée).
- *II — Le témoin :* il faut le protéger.
- *III — L'escorte :* escorte jusqu'au phare (22,158), 3 embuscades (pirates noyés).
- *IV — Rallumer le phare :* défense pendant la montée de l'escalier (vague justifiée : la lumière attire).
- *V — Néria :* aveu partiel ; promesse tenue (`[ÉTABLI]` scène H).
- Conséquence : confiance de Néria (drapeau).

## M4 — Le capitaine qui ne meurt pas (`q018`) — 5 actes
- *I — L'épave à l'est du port :* navigation, bancs de récifs.
- *II — Le pont :* abordage, pirates noyés ×6 par vagues (justifiées : il commande les noyés).
- *III — Morne (boss, 10 350 PV `[ÉTABLI]`) :* phases : (1) coups de sabre rouillé + noyés qui se relèvent ; (2) il se « noie » dans la brume, apparitions ; mécanique : couper la **cloche d'épave** pour empêcher les noyés de se relever.
- *IV — Le capitaine capturé `[ÉTABLI]` :* le joueur découvre qu'un capitaine est retenu ; ne parle pas.
- *V — Libération de la baie.*

## M5 — Le cap vers l'archipel (`a6_cap`) — 3 actes
- *I — Corven :* rassembler les indices.
- *II — Sira :* carte des courants.
- *III — La note de Séraphel :* l'île noire au sud-est (jeu3d) ; Séraphel mentionné sans révélation.
- Transition : Archipel.

## Secondaires `[HÉRITÉ]`
- `q017` (6 pirates noyés), `q023` (journal), `a6_croc` (crabe des épaves provisoire).
- **Dépendances :** M1→M2→M3→M4→M5. **Vérification :** Néria cohérente avec Q061 ✔ ; ne pas révéler l'« associé absent » ✔ ; combats : archers, crabes, boss ✔.
# Arc 7 — Les voix sous les vagues (Archipel des Sirènes) — refonte `[PROPOSITION]`
Niveaux 27–30 `[ÉTABLI]`. Entrée `arc06_termine` → sortie `arc07_termine`.
**Existant `[ÉTABLI]` :** chant dans le brouillard (conque de Nérissa scellée de cire noire), Vess (méfiante), Neroth (courants, règles de mer), bateau immobilisé, grotte des marées, dispute des filets, créature marine territoriale, manifeste incomplet, boss Nérissa (37 950 PV), Écho de la marée (q024, 11 000 PV, niveau 56 dans les données), corsaires (q021).
**Bestiaire :** corsaire 2 100, crabe géant 2 400, sirène 2 000, serpent des mers 1 500, écho de la marée 11 000 (élite), boss Nérissa. *(Ces PV ne correspondent pas au niveau 27–30 : voir conventions, incohérence 1.)*
**Lieux :** accostage (40,392), bateau immobilisé (33,384), grotte (30,424), conque (50,400), île du sud-est (Nérissa).
**Mécanique transverse `[PROPOSITION]` :** **courants** (zones de poussée, utilisés pour se déplacer ou pour piéger).

## M1 — La traversée (`a7_traversee`) — 3 actes
- *I — La mer :* trajet en barque ; brouillard, chant (indice sonore).
- *II — L'accostage (40,392) :* 2 corsaires attaquent « par méfiance » (Vess teste).
- *III — Vess :* se présenter ; ses conditions `[ÉTABLI]`.

## M2 — Les règles de mer et le bateau immobilisé (`a7_courants`) — 3 actes
- *I — Neroth :* leçon sur les courants (tutoriel de mécanique).
- *II — Le bateau (33,384) :* ancrer une corde dans un courant fort ; épreuve d'endurance.
- *III — La cabine :* libération ; la corde piégeait un pêcheur (choix de qui sauver d'abord).

## M3 — La grotte des marées (`a7_grotte`) — 5 actes
- *I — Les récifs Corailnoir (30,424) :* approche à marée basse.
- *II — La grotte :* salles inondables ; cycle de marée (temps).
- *III — Les gardiens :* 2 crabes géants (double pincement).
- *IV — Les pêcheurs :* piégés, à ramener.
- *V — La dispute des filets `[ÉTABLI]` :* conflit entre pêcheurs ; dialogue, pas de combat.

## M4 — Le chant de Nérissa (`q022`) — 6 actes
- *I — La conque (50,400) :* écouter la conque ; **l'écho de la marée n'apparaît pas ici** (il est traité par la revisite `q024`, après l'arc 12) ; à la place, une brève séquence de 2 sirènes (vague chantée) protège la conque.
- *II — La route de l'île :* 3 sirènes (vague chantée, sons qui désorientent), serpents des mers.
- *III — L'île du sud-est :* ruines, chant continu ; **mécanique** : se boucher les oreilles = perdre les indices sonores mais ignorer le désorientement (consommable ou compétence).
- *IV — Nérissa (boss, 37 950 PV `[ÉTABLI]`) :* 3 phases `[PROPOSITION]` : (1) vagues chantées ; (2) invocation de sirènes ; (3) le chant s'étend à toute l'arène, la conque (cire noire) est brisée pour l'affaiblir.
- *V — La cire noire :* fragments de cire sur la conque ; indice, pas de preuve.
- *VI — Retour à Vess.*

## M5 — Le conseil des îles (`a7_conseil`) — 2 actes
- *I — La séance :* dialogues `a7_conseil`, choix de ce que le joueur expose.
- *II — Le manifeste incomplet :* part vers l'arc 8.

## Secondaires `[HÉRITÉ]` et vérification
- `q021` corsaires, `q024` écho de la marée : **devient une revisite de l'Archipel, disponible après `arc12_termine`, niveau 48** (11 000 PV cohérents avec ce niveau) ; hors de la tranche 27–30 de l'arc 7 `[VALIDÉ 12/12]`.
- **Dépendances :** M1→M2→M3→M4→M5. **Vérification :** chant = conque scellée ✔ ; niveaux à arbitrer.
# Arc 8 — L'or n'efface pas les dettes (Plaines d'Or) — refonte `[PROPOSITION]`
Niveaux 31–34 `[ÉTABLI]`. Entrée `arc07_termine` → sortie `arc08_termine`.
**Existant `[ÉTABLI]` :** comptes de Samir, familles de Nahlia, relais d'Odo, contrat de Rhovan, tournoi d'Iséria (facultatif), carte falsifiée de Theryn, bête des herbes hautes (facultative), double saisie, boss Bralok (13 225 PV, couronne de paille cachant une mini-couronne de métal fendue), Q025, Q031 (route du sel), Q032 (le Collecteur, 6 200 PV, niveau 38 dans les données).
**Bestiaire :** brigand 380, loup des plaines 420, collecteur 6 200 (élite), boss Bralok. Le terrain est ouvert : combats en groupe, chevaux, relais.
**Lieux :** convoi arrêté (150,175), relais isolé (110,200), écuries (144,152), moulin brûlé (120,160), Arène (146,182), hameau des Blés.
**Mécanique transverse `[PROPOSITION]` :** **monture** (cheval utilisable) ; routes avec points de contrôle ; événements de convoi.

## M1 — Samir et les comptes (`a8_comptes`) — 3 actes
- *I — Le convoi (150,175) :* inspecter le convoi arrêté ; chariots vidés.
- *II — Les comptes :* confronter les reçus de Samir ; discordance (`double saisie`).
- *III — Rapport :* dialogues Samir.

## M2 — Nahlia et les familles (`a8_familles`) — 4 actes
- *I — Le relais isolé (110,200) :* livraison à pied ou à cheval ; piège d'embuscade sur la route.
- *II — Les familles :* choix de distribution.
- *III — La route du retour :* 3 loups des plaines (charge en course) à repousser en protégeant un chariot.
- *IV — Conséquence :* les familles de Nahlia deviennent alliées de la fin d'arc.

## M3 — Odo et le relais fermé (`a8_relais`) — 3 actes
- *I — Les écuries (144,152) :* relever traces ; 2 brigands cachés dans le foin.
- *II — L'employé :* un employé a caché des biens pour éviter une saisie `[ÉTABLI]` ; confrontation.
- *III — Le choix `[ÉTABLI]` :* défendre devant Odo ou laisser trancher.

## M4 — Theryn et la piste falsifiée (`a8_carte`) — 3 actes
- *I — Samir :* comparer la carte aux reçus.
- *II — Les marchands de cartes :* petite enquête dans trois boutiques (inspect).
- *III — Theryn :* il a falsifié sans le savoir ? `[PROPOSITION]` : Theryn a été trompé par un fournisseur anonyme (non nommé).

## M5 — La couronne de paille : Bralok (`q026`) — 5 actes
- *I — La route du sud-est :* 4 brigands ; un point de contrôle ; deux voies (route ouverte / sentier forestier).
- *II — Le camp de Bralok :* camp fortifié léger ; **alerte** si repéré (renforts après 15 s).
- *III — Les captifs :* délivrer des marchands.
- *IV — Bralok (boss, 13 225 PV `[ÉTABLI]`) :* « roi de paille » ; 2 phases : (1) combat de groupe avec 4 brigands ; (2) seul, couronne de paille brûlée, révèle une mini-couronne de métal fendue `[ÉTABLI]` ; **ne dit pas qui la lui a donnée**.
- *V — Retour.*

## M6 — Le choix du registre (`a8_registre`) — 3 actes
- *I — Les preuves :* assembler comptes, reçus, carte.
- *II — Le conseil :* présenter au conseil ; les habitants décident (jamais le héros).
- *III — Transition :* Forêt de Cristal (arc 9).

## Secondaires `[HÉRITÉ]`
- `q025` (8 brigands), `a8_tournoi` (3 manches), `a8_bete` (loup des plaines provisoire), `q031` (route du sel), `q032` (Collecteur : élite 6 200 PV, « marque de prélèvement ») : **niveau 38, disponible après `arc08_termine`** (tranche de l'arc 10, 38–41) ; elle est **retirée de l'arc 12** (46–48) `[VALIDÉ 12/12]`.
- **Dépendances :** M1→(M2/M3)→M4→M5→M6. **Vérification :** les habitants décident ✔ ; combats : brigands, loups, élite, boss ✔.
# Arc 9 — Le reflet qui se brise (Forêt de Cristal) — refonte `[PROPOSITION]`
Niveaux 35–37 `[ÉTABLI]`. Entrée `arc08_termine` → sortie `arc09_termine` (départ vers la Jungle Sangvert).
**Existant `[ÉTABLI]` :** balises d'Aelion, fragments-souvenirs de Miriel (l'éclat de la Couronne), résonance d'Elyndra, récolteurs clandestins, épreuve des prismes (quatre notes des sylphes, bible), créature de verre, panneau des deux puissances (écho du Temple Enfoui), boss Lumenor (16 675 PV), Q041, Q042. `a9_envol` (vol appris) ajoutée à ta demande.
**Bestiaire :** œil prismatique 520, golem de cristal 820, sylphe de cristal 460, sylphe céleste 2 000, boss Lumenor.
**Lieux :** balises (225,170) (235,190), éclat de la Couronne (240,165), récolteurs (255,200), cercle des sylphes (270,205), galerie des images (262,175).
**Mécanique transverse `[PROPOSITION]` :** **reflets** (miroirs qui dévoilent des chemins ; la lumière change la visibilité).

## M1 — Aelion, gardien du sentier (`a9_balises`) — 3 actes
- *I — Les balises :* replacer deux balises, une en hauteur (grimper).
- *II — Le sentier :* 3 yeux prismatiques (rayon focalisé), couvert nécessaire.
- *III — Aelion :* dialogue.

## M2 — Miriel et les souvenirs (`a9_reflets`) — 3 actes
- *I — L'éclat (240,165) :* examiner ; fragments-souvenirs (visions courtes, **jouables** : marcher dans un souvenir, 90 s, sans combat).
- *II — Le souvenir qui s'abîme :* un golem de cristal s'éveille, en lien avec la vision.
- *III — Miriel :* dialogue ; aucune conclusion sur Aether/Nyx.

## M3 — Les récolteurs clandestins (`a9_recolteurs`) — 4 actes
- *I — La piste (255,200) :* traces d'extraction.
- *II — Le camp :* 2 récolteurs humains + 2 golems qu'ils contrôlent (justifié : outils illégaux).
- *III — Elyndra :* résonance ; elle est blessée par l'exploitation.
- *IV — Le choix `[ÉTABLI]` :* les laisser partir sans outils / les remettre au village.

## M4 — La galerie des images (`a9_galerie`) — 5 actes
- *I — Le cercle des sylphes (270,205) :* **plus de puzzle de notes en mission** `[décision 12/12]` : le cercle est un lieu à franchir en combat : 3 sylphes de cristal (vol, éclats prismatiques). Les « quatre notes » deviennent l'**ambiance sonore** du lieu et une **clé de donjon** pour la galerie (la porte de la galerie s'ouvre quand les quatre pierres du cercle sont éclairées par les sylphes vaincus) `[VALIDÉ 12/12]`.
- *II — La galerie (262,175) :* donjon court : salles de miroirs, 4 pièges de lumière.
- *III — Les images :* panneau des deux puissances (écho du Temple Enfoui) `[ÉTABLI]` ; **aucune morale imposée à Aether ou Nyx**.
- *IV — La créature de verre :* élite (golem de cristal comme base, rôle élite) dans la dernière salle.
- *V — Elyndra :* réplique repère.

## M5 — Le premier envol (`a9_envol`) — 5 actes (refonte) `[VALIDÉ 12/12 : sylphes célestes, sans notes]`
- *Raison :* le vol est appris vers le milieu du jeu `[décision créateur 12/12]` ; pas de notes.
- *I — La demande de Miriel :* elle accepte d'enseigner si le joueur prouve qu'il sait **tenir en l'air**.
- *II — Le saut :* épreuve de plateformes aériennes avec **levitation** limitée ; chutes mortelles évitées (récupération).
- *III — Les sylphes célestes :* 2 sylphes célestes (2 000 PV, salve de plumes) en combat aérien ; le joueur utilise la lévitation pour esquiver.
- *IV — Le choix :* Miriel demande ce qu'on fera avec ce pouvoir (3 réponses, sans effet gameplay).
- *V — L'envol :* drapeau `vol_appris`. Flag/lien `mission_vol` inchangés.

## M6 — Le cœur de la forêt : Lumenor (`q042`) — 5 actes
- *I — L'est de la forêt :* golems et yeux ; point de repos.
- *II — Les rails de lumière :* puzzle environnemental : orienter 3 miroirs pour ouvrir la porte.
- *III — Lumenor (boss, 16 675 PV `[ÉTABLI]`) :* colosse né de la Couronne brisée ; 3 phases : (1) poings cristallins ; (2) éclats lancés en cercle ; (3) la couronne se fissure ; **mécanique** : renvoyer ses rayons avec un reflet.
- *IV — Ce qu'il protège :* un fragment (petit, non nommé).
- *V — Aelion :* réaction.

## M7 — Départ vers la Jungle Sangvert (`a9_depart`) — 1 acte (scène)
## Secondaires `[HÉRITÉ]` et vérification
- `q041` (5 golems). **Dépendances :** M1→M2→M3→M4→M5(optionnelle, parallèle)→M6→M7. **Vérification :** pas de puzzle de notes en mission ✔ ; vol appris mid-game ✔ ; Lumenor atteint seulement après l'éclat ✔.
# Arc 10 — La jungle ne pardonne pas l'orgueil (Jungle Sangvert) — refonte `[PROPOSITION]`
Niveaux 38–41 `[ÉTABLI]`. Entrée `arc09_termine` → sortie `arc10_termine`.
**Existant `[ÉTABLI]` :** sentiers fermés par Vaëlys, cueilleurs disparus, patrouilles de Rhogar (herboriste dans le jeu, mène les patrouilles dans la bible), plantes de Thalwen, pièges illégaux, ruines (« passage » et « veille »), prédateur territorial, boss Ssyrath (18 975 PV), panthère q033/q035/q036 (compagnon panthère q040 distinct).
**Bestiaire :** serpent de Sangvert 520, panthère d'ombre 640, moustique géant 110, boss Ssyrath.
**Lieux :** rubans (30,230), plateforme, plantes (55,250), ligne de pièges (45,270), ruines sous les racines (20,260), nid des panthères (76,272), idole (22,232).
**Mécanique transverse `[PROPOSITION]` :** **canopée** (verticalité, lianes, pièges), **tolérance à l'orgueil** : les gestes brusques attirent la faune (les actions bruyantes augmentent le danger).

## M1 — Les cueilleurs absents (`a10_cueilleurs`) — 4 actes
- *I — Vaëlys :* dialogue ; sentiers fermés.
- *II — Les rubans (30,230) :* suivre les rubans des cueilleurs ; piège à lianes.
- *III — La plateforme :* 3 serpents de Sangvert (morsure venimeuse, télégraphiée).
- *IV — Les cueilleurs :* retrouvés piégés en hauteur ; **sauvetage** (couper des lianes pendant qu'une panthère rôde).

## M2 — Thalwen et les plantes (`a10_plantes`) — 3 actes
- *I — La récolte (55,250) :* plantes saines vs plantes empoisonnées (inspect).
- *II — Le prédateur :* panthère d'ombre territoriale (640 PV, bond depuis le feuillage) ; le joueur doit **la repérer avant le bond**.
- *III — Thalwen :* dialogue ; il juge l'orgueil.

## M3 — Le piège qui n'aurait pas dû être là (`a10_pieges`) — 4 actes
- *I — La ligne de pièges (45,270) :* désamorcer (puzzle : couper dans le bon ordre).
- *II — Rhogar :* il reconnaît l'origine humaine du piège.
- *III — Les ruines (20,260) :* « passage » et « veille » ; exploration souterraine.
- *IV — Le gardien :* serpent de Sangvert élite (par rôle) ; la veille est un lieu de mémoire sans révélation.

## M4 — Le nid et la clochette (`q035`, `q036`) — 4 actes
- *I — L'idole (22,232) :* examiner ; clochette trouvée.
- *II — Le nid (76,272) :* panthères apaisées ou combattues (choix).
- *III — L'herbe :* collecter 3 herbes médicinales (`wait`).
- *IV — Celle qui attend :* faire tinter la clochette ; Vaëlys revient.

## M5 — La reine-serpent : Ssyrath (`q034`) — 5 actes
- *I — Le sud-ouest :* serpents ; piège de lianes.
- *II — Le nid de la reine :* mécanique de **poison** (cure par plantes de Thalwen).
- *III — Ssyrath (boss, 18 975 PV `[ÉTABLI]`) :* 3 phases : (1) morsure/queue ; (2) elle appelle des serpents ; (3) elle s'enroule sur une colonne ; **mécanique** : couper les lianes pour l'abattre.
- *IV — Les Gardiens du Vivant :* ils voulaient qu'on l'arrête ; ce n'est pas un crime.
- *V — Retour.*

## M6 — Le conseil vert (`a10_conseil`) — 2 actes
- *I — Débat :* dialogues `a10_conseil` ; décision commune.
- *II — Transition :* vers l'oasis.

## Secondaires `[HÉRITÉ]` et vérification
- `q033` (5 panthères), `q040` (compagnon panthère, distinct). **Dépendances :** M1→M2→M3→M4→M5→M6. **Vérification :** orgueil comme mécanique ✔ ; Ssyrath n'est pas « le méchant » ✔.
# Arc 11 — Les mirages ont une mémoire (Oasis des Mirages) — refonte `[PROPOSITION]`
Niveaux 42–45 `[ÉTABLI]`. Entrée `arc10_termine` → sortie `arc11_termine`.
**Existant `[ÉTABLI]` :** canaux d'Ilyane, dunes de Kharim, jarres cachées, registre des tours d'eau réécrit, caravansérail, mirage d'un disparu (ne pas confirmer l'apparition), monstre des dunes, carte à cercle brisé, boss Azhar (20 125 PV, djinn qui fait boire l'eau de ses mirages), lampe d'Azhar (arc 16-17).
**Bestiaire :** scorpion des mirages 640, momie ancienne 700, momie archère 120, djinn 620, boss Azhar.
**Lieux :** vanne (150,235), cairn (170,255), puits de sel (120,232), bassin (142,240), caravansérail (110,270).
**Mécanique transverse `[PROPOSITION]` :** **mirage** (faux décors qui changent selon l'heure ; il faut vérifier par repère).

## M1 — Ilyane et la source (`a11_canal`) — 3 actes
- *I — La vanne (150,235) :* dégager le sable ; 2 scorpions.
- *II — Le canal :* suivre le canal ; un faux chemin (mirage).
- *III — Ilyane :* dialogue.

## M2 — Kharim et les routes mouvantes (`a11_routes`) — 4 actes
- *I — Le cairn (170,255) :* retrouver le cairn renversé.
- *II — La tempête :* 3 scorpions des mirages (dard plongeant) dans la tempête (visibilité réduite).
- *III — La route :* corriger les repères.
- *IV — Kharim.*

## M3 — Les réserves disparues (`a11_jarres`) — 3 actes
- *I — Le dépôt (120,232) :* inspect.
- *II — L'inventaire :* des jarres de plusieurs maisons.
- *III — Le choix `[ÉTABLI]` :* annoncer en privé ou devant le conseil.

## M4 — Le mirage au bassin (`a11_mirage`) — 2 actes (secondaire, conservée)
- *I — Le bassin (142,240) :* observer au coucher du soleil.
- *II — L'apparition :* ne pas confirmer ; dialogue (`a11_mirage`).

## M5 — La chambre des cartes (`a11_cartes`) — 5 actes
- *I — Le caravansérail (110,270) :* entrer ; grande salle.
- *II — La hantise :* 3 momies anciennes (bandelettes) + 2 momies archères ; arène à piliers.
- *III — La chambre :* cartes ; **une carte à cercle brisé** `[ÉTABLI]`.
- *IV — Le registre réécrit :* comparaison ; réécriture sans auteur nommé.
- *V — Kharim.*

## M6 — Le djinn qui ment : Azhar (`q028`) — 5 actes
- *I — Le sud-est :* routes de mirage ; djinns.
- *II — Le palais de mirages :* labyrinthe de décors qui changent (portes réelles vs fausses).
- *III — Azhar (boss, 20 125 PV `[ÉTABLI]`) :* 3 phases : copies de lui-même ; eau empoisonnée ; mirage d'un disparu ; **mécanique** : identifier la copie réelle (elle projette l'ombre).
- *IV — La lampe :* **la lampe d'Azhar** (jeu3d) est récupérée ; sans signification révélée.
- *V — Retour.*

## M7 — La confrontation du conseil (`a11_conseil`) — 2 actes
- *I — Preuves :* registre, jarres, carte.
- *II — Décision :* les habitants décident.

## Secondaires `[HÉRITÉ]`
- `q027` (8 scorpions). **Vérification :** mirage ne révèle rien de nouveau ✔ ; lampe d'Azhar pour arcs 16–17 ✔.
# Arc 12 — Le tournoi des peuples libres (Plaines d'Or, Arène des Échos, Monts) — refonte `[PROPOSITION]`
Niveaux 46–48 `[ÉTABLI]`. Entrée `arc11_termine` → sortie `arc12_termine`.
**Existant `[ÉTABLI]` :** retour aux Plaines, tournoi d'Iséria, rival récurrent (sans nom), fragment de Couronne volé pendant la finale, piste vers la Forêt de Cristal (quatre notes des sylphes) et vers Gorvak (sceau-rivet), boss Gorvak (24 150 PV), péage de fer (q032), harpies (q029). Theryn construit l'Arène avant la chute de Malvorak (CHOIX n° 96).
**Bestiaire :** brigand 380, loup des plaines 420, harpie des cols 760, golem de fer 1 400 (élite), ogre des forges 1 100, géant des rocs 1 800, collecteur 6 200, boss Gorvak.
**Lieux :** Arène des Échos (146,182), coulisses, Forêt de Cristal (270,205), péage (236,262), forteresse de Haldor.
**Mécanique :** épreuves chronométrées de l'Arène (non létales), puis expédition montagnarde.

## M1 — Le retour des routes (`a12_invitation`) — 3 actes
- *I — Samir :* invitation.
- *II — L'escorte :* escorter les derniers convois de Nahlia, 4 brigands en embuscade (2 vagues).
- *III — L'arrivée à l'Arène :* mise en scène (foule, annonceur).

## M2 — L'Arène des Échos (`a12_arene`) — 5 actes
- *I — Règles d'Iséria :* trois épreuves.
- *II — Le rival (146,182) :* retrouvé dans les coulisses ; dialogue.
- *III — Qualifications :* cibles mobiles et parcours chronométré ; 3 loups des plaines lâchés (non létal : « apprivoisés »).
- *IV — Épreuve 3 `[ÉTABLI]` :* un concurrent blessé et le chrono : aider ou courir ; chaque choix change la finale.
- *V — Qualification.*

## M3 — La finale interrompue (`a12_finale`) — 5 actes
- *I — La finale :* duel d'exhibition contre le rival (2 manches) ; aucune mort.
- *II — L'interruption :* le fragment de Couronne disparaît ; panique ; un rival ou un tiers ?
- *III — Les coulisses :* enquête (inspect ×3) ; témoignages.
- *IV — Poursuite :* un voleur masqué fuit en chariot ; **séquence de poursuite** (monture), 4 brigands en renfort.
- *V — Le choix `[ÉTABLI]` :* convaincre le rival de préserver les preuves / l'accompagner / le laisser partir.

## M4 — La route de la Forêt de Cristal (`a12_cristal`) — 3 actes
- *I — Aelion :* montrer les marques.
- *II — Les notes :* le cercle des sylphes (270,205) reste un **lieu** (donjon) ; les « quatre notes » sont des clés de passage, pas un puzzle de mission.
- *III — Transition vers les Monts.*

## M5 — Le roi de fer : Gorvak (`q030`) — 5 actes
- *I — Les cols :* harpies ; mineurs.
- *II — Le péage de fer (236,262) :* **simple passage** (le Collecteur a été traité par q032, disponible depuis l'arc 8 ; s'il vit encore, il peut réapparaître comme élite de zone) `[VALIDÉ 12/12]`.
- *III — La forteresse :* golems de fer et ogres des forges ; mécanique de **forges** (chaleur).
- *IV — Gorvak (boss, 24 150 PV `[ÉTABLI]`) :* golem-roi ; 3 phases : (1) poings ; (2) forge qui répare ; (3) sceau-rivet exposé au dos ; **mécanique** : saboter 3 forges pour couper la réparation.
- *V — Le sceau-rivet `[ÉTABLI]` :* indice vers la piste ; Haldor reçoit.

## M6 — Un champion sans couronne (`a12_champion`) — 2 actes
- *I — Le retour :* aux Plaines ; Iséria couronne le « champion sans couronne » (aucun titre de souverain).
- *II — Dialogue `a12_champion`.*

## Secondaires et vérification
- `q029` (8 harpies), `q032` (péage ; **déplacée** vers l'arc 8–10, niveau 38). **Dépendances :** M1→M2→M3→(M4,M5)→M6. **Vérification :** rival non nommé ✔ ; fragment volé ✔ ; Gorvak sceau-rivet ✔.
# Arc 13 — La Citadelle de Malvorak — refonte `[PROPOSITION]`
Niveaux 49–51 `[ÉTABLI]`. Entrée `arc12_termine` → sortie `arc13_termine`.
**Existant `[ÉTABLI]` :** Kaelor guide (chevalier repenti, libéré à sa chute selon la bible), chevaliers déchus, quatre « Échos du Sceau noir » (obéissance, peur, ambition, protection devenue contrôle), Esprit d'Aldaran (souvenirs limités), archives (Couronne d'Aube dans un inventaire), boss Malvorak (16 000 PV ; « Je n'étais… que le premier… à dire oui… »), chevaliers démons q « chev ».
**Bestiaire :** chevalier démon 1 000 (élite), garde d'ossements 460, cultiste de Malvorak 520, spectre du dernier roi 760, chevalier déchu 1 700, écho de l'Éclipse 9 500, boss Malvorak.
**Lieux :** bannière déchirée (215,100), archives scellées (240,100), chambre (246,108), Kaelor (240,108).
**Mécanique :** **citadelle** = donjon à clés (clés par Échos), ambiance de siège passé.

## M1 — La décision de partir (`a13_depart`) — 2 actes
- *I — Édran :* dialogue `a13_edran`.
- *II — Kaelor :* rendez-vous aux abords.

## M2 — Les chevaliers déchus (`a13_chevaliers`) — 4 actes
- *I — La bannière (215,100) :* passer ; scène de négociation.
- *II — Le choix `[ÉTABLI]` :* laisser Kaelor parler / intervenir.
- *III — Le passage :* si échec, 3 chevaliers démons (élite par groupe) : frappe infernale en deux temps ; terrain à colonnes.
- *IV — La cour :* gardes d'ossements en patrouille ; **furtivité** possible.

## M3 — Les échos du Sceau noir (`a13_echos`) — 6 actes
- *I-IV — Quatre épreuves, une par écho :* (1) **Obéissance** : combat où le joueur ne doit pas rompre les rangs (il est bloqué s'il sort de la zone) ; (2) **Peur** : salle sombre, ombres, garde d'ossements ; (3) **Ambition** : course contre un duel de chevaliers déchus ; (4) **Protection devenue contrôle** : escorter un PNJ qui refuse d'avancer (il essaie de vous « protéger » en bloquant les portes).
- *V — Le sceau :* chaque écho laisse une clé.
- *VI — La porte.*

## M4 — Les souvenirs d'Aldaran (`a13_aldaran`) — 4 actes
- *I — L'Esprit :* dialogue ; souvenirs limités `[ÉTABLI]`.
- *II — Les archives (240,100) :* classer les archives scellées (inspect) ; un inventaire mentionne la Couronne d'Aube.
- *III — La gardienne des archives :* spectres du dernier roi (760 PV, lame du souvenir) ×2.
- *IV — Le choix :* quoi rendre public.

## M5 — La chambre de Malvorak (`a13_malvorak`) — 5 actes
- *I — Les derniers étages :* chevaliers démons + cultistes.
- *II — Avant la porte :* point de repos ; Kaelor se prépare.
- *III — Malvorak (boss, 16 000 PV `[ÉTABLI]`) :* 3 phases : (1) épée et sorts infernaux ; (2) invoque ses chevaliers ; (3) il parle ; **mécanique** : briser les quatre sceaux de la salle un par un.
- *IV — « Le premier à dire oui » `[ÉTABLI]` :* ses dernières paroles (246,108) ; l'auteur de la proposition **reste non nommé** (bible 13.47).
- *V — Kaelor libéré.*

## M6 — Le rapport d'Édran (`a13_rapport`) — 1 acte
- Scène de rapport ; transition vers le Pacte.

## Secondaires `[HÉRITÉ]`
- `chev` (Libérer 4 chevaliers démons). **Vérification :** « premier oui » sans nom ✔ ; Aldaran sans omniscience ✔ ; combats variés ✔.
# Arc 14 — Le Pacte des peuples libres (Vallée des Ombres, Hurlevents) — refonte `[PROPOSITION]`
Niveaux 52–55 `[ÉTABLI]`. Entrée `arc13_termine` → sortie `arc14_termine`.
**Existant `[ÉTABLI]` :** conférence organisée par Édran, faction du contrôle, expédition disparue, trahison interne, Morwen et la borne du Voile, Vaelor (« Il m'a promis de me rendre mon nom… »), attaque sur le Pacte, vision des trois lumières de Selyne, Q050, Q010 (Skald), Q062.
**Bestiaire :** ombre errante 1 400, chevalier déchu 1 700, loup des hurlevents 1 300, boss Vaelor (31 050 PV), Skald (27 600 PV).
**Lieux :** convoi (140,318), borne du Voile (120,300), dernières paroles (176,344).
**Mécanique :** **visibilité des ombres** (zones où les ombres renforcent l'ennemi), débats politiques à choix.

## M1 — La convocation (`a14_convocation`) — 3 actes
- *I — Édran :* dialogue `a14_convocation`.
- *II — Le convoi (140,318) :* escorte ; embuscade de 3 ombres errantes.
- *III — L'arrivée :* mise en scène (foule, délégations).

## M2 — Les termes du Pacte (`a14_termes`) — 2 actes
- *I — Discussions :* trois délégations ; jeux de persuasion (choix).
- *II — Clause :* une clause interdit de s'approprier tous les fragments.

## M3 — La mission de sauvetage (`a14_sauvetage`) — 5 actes
- *I — Le choix `[ÉTABLI]` :* suivre la balise ou le porteur du fragment.
- *II — La balise :* terrain d'ombres ; 4 ombres errantes.
- *III — La position :* tenir 90 s pendant l'évacuation.
- *IV — L'évacuation.*
- *V — Le bilan.*

## M4 — La trahison révélée (`a14_trahison`) — 4 actes
- *I — Preuves :* inspect ×3 chez Morwen.
- *II — La filature :* un traître humain (sans nom précis, selon bible).
- *III — Le choix `[ÉTABLI]` :* protéger le suspect pour un procès / refuser une exécution / poursuivre la vengeance.
- *IV — La conséquence.*

## M5 — Vaelor et le nom perdu (`a14_vaelor`) — 6 actes
- *I — Audience :* Morwen.
- *II — La borne du Voile (120,300) :* approche, ombres.
- *III — Les ombres :* chevaliers déchus et ombres ; **mécanique** : briser les lanternes d'ombre.
- *IV — Vaelor (boss, 31 050 PV `[ÉTABLI]`) :* 3 phases : (1) estoc/retrait ; (2) ombres clones ; (3) il se rappelle son nom ; **mécanique** : hold-out de lumière.
- *V — Les dernières paroles (176,344) :* « Il m'a promis de me rendre mon nom… » ; **aucune identité**.
- *VI — Conséquence.*

## M6 — L'attaque sur le Pacte (`a14_attaque`) — 5 actes
- *I — Le ravitaillement :* défense, 4 chevaliers déchus, 2 vagues.
- *II — L'alerte :* l'ennemi cible la signature.
- *III — La clause `[ÉTABLI]` :* signer en témoin ou rester en dehors.
- *IV — Le Pacte tient.*
- *V — Conséquence.*

## M7 — La route des trois lumières (`a14_lumieres`) — 1 acte
- Vision de Selyne (Q062). Transition arc 15.

## Secondaires et vérification
- `q049` (8 ombres), `q010` (Skald, 27 600 PV ; à relier à Hurlevents). **Dépendances :** M1→M2→M3→M4→M5→M6→M7. **Vérification :** Vaelor sans identité ✔ ; actes politiques sans cutscenes lourdes ✔.
# Arc 15 — Les trois lumières et les cinq épreuves — refonte `[PROPOSITION]`
Niveaux **56–90, lissés** (voir « Progression et garde-fous » ci-dessous) `[VALIDÉ 12/12]`. Entrée `arc14_termine` → sortie `arc15_termine`.
**Existant `[ÉTABLI]` :** les trois lumières (Glaçâme, Sable Rouge, Forêt Astrale), Maître Odran, Ysgarath (négociation, décision créateur 02/12), épreuves Q067–Q071, dragons Varkharys et Néragor (obligatoires, texte PROPOSITION), seuil du Monde des Dragons (Q072).
**Bestiaire :** gardiens de Glaçâme 42 000, Sable Rouge 46 000, Âmes 50 000, Volcan 54 000, Astres 58 000 ; dragon du seuil 90 000 ; Varkharys 150 000 ; Néragor 165 000.
**Lieux :** Glaçâme (212,50), Sable Rouge (150,62), Forêt Astrale (278,152), Brumeval (Odran), hauteurs de Hurlevents (18,300), Cendrefeu (150,100), Archipel (45,402), seuil (12,294).
**Mécanique :** épreuves de gardiens = boss à patterns propres ; chaque victoire prouve une **maîtrise** (pas de « pouvoir donné »).

## M1 — Les trois lumières (`q062`) — 4 actes
- *I-III — Les trois lumières :* trois voyages (Glaçâme, Sable Rouge, Forêt Astrale) ; chacun avec une courte rencontre (gardien mineur ou élite, 1 par lieu).
- *IV — Selyne :* dialogue ; elle refuse d'en donner le sens complet `[ÉTABLI]`.

## M2 — L'arrivée de Maître Odran (`a15_odran`) — 2 actes
- *I — Brumeval :* retour dans le village de départ (nostalgie, PNJ de l'arc 1 changés) ; *II — Odran.*

## M3 — La parole d'Ysgarath (`a15_grand_dragon`) — 3 actes
- *I — Odran :* explique.
- *II — Les hauteurs (18,300) :* ascension ; loups des hurlevents ; tempêtes.
- *III — Ysgarath :* **première rencontre = négociation, pas de combat** `[ÉTABLI]` ; mission différée d'arrêter les trois frères.

## M4 — L'épreuve du givre (`q067`) — 4 actes
- *I — Glaçâme :* approche glacée.
- *II — Le gardien (42 000 PV) :* lance de glace, charges ; mécanique : glace brisée.
- *III — La preuve.*
- *IV — Odran.*

## M5 — L'épreuve des sables (`q068`) — 4 actes
- *I — Le Sable Rouge :* tempête.
- *II — Le gardien (46 000 PV) :* faille de sable ; **mécanique** : contourner les failles.
- *III-IV — Preuve et retour.*

## M6 — L'épreuve des âmes (`q069`) — 4 actes
- *I — Le lieu des âmes :* orbes errants.
- *II — Le gardien (50 000 PV) :* orbes à renvoyer.
- *III-IV — Preuve et retour.*

## M7 — Le Dévoreur de soleils (`dr_varkharys`) — 5 actes
- *I — Observation `[ÉTABLI, règle 6]` :* observer le territoire (150,100) sans combattre.
- *II — Le combat :* Varkharys (150 000 PV) ; **combat de dragon** : phases terre/air, souffles ; arène en plusieurs plateformes.
- *III — La défaite `[ÉTABLI]` :* il reprend ses esprits, remercie et se retire (texte proposé).
- *IV — Ce qui change :* le Cratère retrouve son flux.
- *V — Odran.* (Ouvre l'épreuve du volcan.)

## M8 — L'épreuve du volcan (`q070`) — 4 actes
- Gardien du Volcan (54 000 PV) ; piliers de lave ; mécanique : alterner abris refroidis.

## M9 — L'épreuve des astres (`q071`) — 4 actes
- Gardien des Astres (58 000 PV) ; chute astrale ; mécanique : courants gravitationnels ; vol utilisé.

## M10 — Le Fléau des abysses (`dr_neragor`) — 5 actes
- *I — Observation (45,402) :* territoire de Néragor.
- *II — Combat :* Néragor (165 000 PV) ; combat sous/sur la mer ; mécanique : courants.
- *III — La défaite :* même arc que Varkharys `[ÉTABLI]`.
- *IV-V — Conséquences et retour.* (Ouvre la route du seuil.)

## M11 — Le seuil des dragons (`q072`) — 4 actes
- *I — Atteindre (12,294) :* chemin dangereux.
- *II — Le dragon du seuil (90 000 PV) :* « gardien ultime du seuil » ; mécanique : souffle du seuil.
- *III — Odran.*
- *IV — Transition.*

## Dépendances et vérification
- M1→M2→M3→(M4,M5,M6)→M7→M8→M9→M10→M11 ; M7 et M10 « obligatoires » `[ÉTABLI]`.
- **Vérification :** les dragons ne sont pas le mal ; les frères sont influencés ✔ ; niveaux à reconcilier (saut 56→78) ✔.

## Progression et garde-fous (décision du 12/12) `[VALIDÉ]`
Le saut 56 → 78 des données est remplacé par une montée lissée. Les PV des boss ne changent pas ici : ils sont équilibrés boss par boss (conventions §Boss).
| Mission | Niveau (données) | Niveau recommandé (refonte) | Prérequis | Récompense (non chiffrée) |
|---|---|---|---|---|
| `q062` Les trois lumières | 56 | 56 | `arc14_termine` | palier d'équipement 1 |
| `a15_odran` | 78 | **60** | `q062` | accès aux entraînements d'Odran |
| `a15_grand_dragon` | 78 | **62** | `a15_odran` | première alliance draconique |
| `q067` givre | 80 | **66** | `a15_grand_dragon` | palier d'équipement 2 |
| `q068` sables | 82 | **70** | `q067` | palier 3 |
| `q069` âmes | 84 | **74** | `q068` | palier 4 |
| `dr_varkharys` | 86 | **80** | `q069` | déblocage de `q070` |
| `q070` volcan | 86 | **82** | `dr_varkharys` | palier 5 |
| `q071` astres | 88 | **85** | `q070` | palier 6 |
| `dr_neragor` | 89 | **88** | `q071` | déblocage `q072` |
| `q072` seuil | 90 | **90** | `dr_neragor` | accès au Monde des Dragons |
- **Pas de blocage brutal :** aucun verrou dur de niveau. Chaque mission affiche un **conseil de niveau** ; en dessous, un avertissement (« difficulté extrême ») mais l'accès reste libre ; **sauf** les prérequis de chaîne ci-dessus.
- **Entraînements d'Odran** `[PROPOSITION]` : 3 missions optionnelles et rejouables (arène de maîtrise : vagues d'ennemis des régions précédentes mis à l'échelle) pour rattraper un retard de niveau sans refaire tout le monde ; elles donnent de l'expérience et des matériaux, jamais d'objets uniques.
- **Dragons :** `dr_varkharys` (150 000 PV) et `dr_neragor` (165 000 PV) sont déclarés « difficulté ultime » : leurs PV seront **recalculés pour le niveau recommandé** (80 / 88) selon la durée cible (voir conventions), et non conservés aveuglément.
- **Arcs 16–17 :** niveau maximal 90 ; la progression passe par l'équipement et les maîtrises, pas par le niveau.
# Arc 16 — Le monde des dragons — refonte `[PROPOSITION]`
Niveau 90 `[ÉTABLI]`. Entrée `arc15_termine` → sortie `arc16_termine`.
**Existant `[ÉTABLI]` :** clans du silence, de la mémoire et de la révélation ; créature du passage ancien (trois issues) ; mémoires d'Aether et de Nyx (lampe d'Azhar) ; Couronne d'Aube ; Gardiens et Veilleurs ; lieu de mémoire ; Tharz'ul (obligatoire).
**Bestiaire :** harpie des tempêtes 1 100, gardien du silence 26 000 (élite), gardien du trône d'Aether 15 000, golem céleste 3 000, boss Tharz'ul (175 000), Séraphel (41 400 PV).
**Lieux :** portail de Hurlevents (-212,295), passage ancien (-309,298), pierres marquées (-236,281), lieu de mémoire (-298,329), îles flottantes d'Aether (143,397).
**Mécanique :** **territoire** (lois du territoire, quatre lois).

## M1 — Le premier regard (`a16_seuil`) — 3 actes
- *I — Le seuil :* franchir.
- *II — Ysgarath :* retrouvailles.
- *III — Les lois :* le Gardien enseigne ; les lois sont aussi des **règles de jeu** (ex. : ne pas voler dans certaines zones).

## M2 — Le Briseur des cieux (`dr_tharzul`) — 5 actes
- *I — Observation (143,397).*
- *II — Les îles :* golems célestes et sylphes célestes.
- *III — Tharz'ul (175 000 PV) :* combat aérien, plateformes flottantes ; mécanique de **gravité**.
- *IV — La défaite :* même arc.
- *V — Les routes aériennes.*

## M3 — Les trois clans (`a16_clans`) — 6 actes
- *I — Le clan du silence :* défense des nids (3 harpies des tempêtes).
- *II-III — Écouter le silence et la mémoire (Salle des chants).*
- *IV — Écouter la révélation (aire).*
- *V — Les désaccords.*
- *VI — Le débat :* aucun clan n'a « raison ».

## M4 — La créature du passage ancien (`a16_creature`) — 4 actes
- *I — Observer (-309,298).*
- *II — Trois issues `[ÉTABLI]` :* combattre / apaiser / contourner.
- *III — La mécanique :* gardien du silence (26 000 PV) si combat ; zone de silence.
- *IV — Conséquence.*

## M5 — Mémoires d'Aether, de Nyx et de la Couronne (`a16_memoires`) — 5 actes
- *I — Les archives :* aucune morale imposée ; *II — Les pierres (-236,281) :* comparer ; *III — Les témoignages :* classer avec le clan du silence ; *IV — La lampe d'Azhar :* relire ; *V — Odran.*

## M6 — Le lieu de mémoire (`a16_lieu`) — 4 actes
- *I — Le débat (-254,326) :* avec les compagnons ; *II — L'entrée (-298,329) ;* *III — Le lieu :* scène sans combat ; *IV — La sortie.*

## Secondaires et vérification
- Séraphel (41 400 PV) peut être **rencontré** (île noire, arc 6) ; à relier. **Vérification :** nature d'Aether/Nyx laissée à arbitrer ✔ ; pas de morale ✔ ; combats rares mais lourds ✔.
# Arc 17 — Le premier souffle (région : Les Confins du Premier Souffle) — refonte v2 `[VALIDÉ 12/12 dans sa direction ; détails PROPOSITION]`
Niveau 90. Entrée `arc16_termine` → sortie `saga_conclue`. **Aucun arc 18.**
**Régions :** Terres Corrompues (accès), Temple Enfoui (porte), **Confins du Premier Souffle** (inédite, `arc17_region_confins.md`). La mention « région : — » des données est résolue.
**Existant `[ÉTABLI]` :** 12 chapitres, 60 unités (bible) ; Premier Souffle, Aether (ce qui demeure), Nyx (ce qui se transforme), Couronne d'Aube (« mémoire, pas un sceptre »), sceaux noirs, « premier oui » de Malvorak, Aldaran, Sans-Nom (« premier refus »), menace sans visage, dernier combat en trois phases, trois fins, retour à Brumeval. **À ARBITRER** (jamais tranchés ici) : origine du Premier Souffle, nature d'Aether/Nyx, fonction première des sceaux, identité du « premier oui », chaîne causale d'Aldaran, identité du Sans-Nom.
**Boss :** Nyrathos (final), Oracle enfoui (optionnel) : `boss_nyrathos_oracle.md`.
**Principe :** l'arc est une conclusion ; peu de combats ordinaires, un dernier combat très dur.

## M1 — Le seuil de la vérité (`a17_verite`) — 5 actes
- *I — Le seuil (12,294) :* réunir les alliés (dialogue de groupe ; selon les choix, présences différentes).
- *II — Le Temple Enfoui (246,472) :* donjon court (prêtres, serpents, gardiens) ; fresque des deux puissances ; **une porte apparaît** vers les Confins.
- *III — L'Oracle (optionnel) :* si le joueur a terminé l'arc 15, l'Oracle peut être affronté ; sinon il est inattaquable.
- *IV — La lampe d'Azhar (176,275) :* relire.
- *V — Le Premier Souffle `[ÉTABLI]` :* scène ; origine absolue **non tranchée**.

## M2 — La Couronne, les sceaux et le premier oui (`a17_preuves`) — 6 actes
- *I — L'éclat (240,165) :* comparer les fragments.
- *II — L'autel renversé (175,348).*
- *III — La Citadelle (215,100) :* revenir ; l'écho de l'Éclipse en dernière garde.
- *IV — Kaelor (240,108).*
- *V — La crypte du dernier bastion (268,418) :* donjon de 3 salles ; cultistes de Nyx ; ombre du Sans-Nom (élite).
- *VI — Le « premier oui » :* identité non tranchée.

## M3 — La Brèche (`a17_breche`, nouvelle) — 5 actes
- *I — Les Terres Corrompues (246,400) :* campement des alliés ; préparatifs ; choix des alliés actifs.
- *II — Phase 1 « tenir » :* 3 vagues d'horreurs corrompues sur 3 points.
- *III — Phase 2 « s'adapter » :* cultistes de Nyx qui changent de sceau (patterns changent).
- *IV — Phase 3 « choisir ses appuis » :* loups corrompus ; le joueur choisit quel allié appeler.
- *V — La Fente s'ouvre :* Nyrathos apparaît et s'enfonce ; la Brèche mène aux Confins.

## M4 — Les Confins (`a17_confins`, nouvelle) — 6 actes
- *I — Le Seuil des Cendres blanches :* arrivée, camp.
- *II — La Mer des Reflets :* exploration libre (5 lieux), reflets en combat (≤3).
- *III — L'alternance :* le joueur apprend à lire Lumière/Ombre.
- *IV — Les retours :* alliés en reflet (selon les choix).
- *V — Le Pont qui hésite :* traversée.
- *VI — Le pied de l'Escalier.*

## M5 — L'Escalier des Sceaux (`a17_escalier`, nouvelle) — 6 actes
- Quatre paliers (obéissance, peur, ambition, protection devenue contrôle) + porte aux quatre notes + dernier repos. Détail dans `arc17_region_confins.md`.

## M6 — Nyrathos (`a17_combat`) — 5 actes
- *I — Le Foyer :* arrivée, groupe instancié.
- *II — Phase I « Le Voilé ».*
- *III — Phase II « La Rupture ».*
- *IV — Phase III « Les Visages ».*
- *V — Phase IV « Le Sans-Visage » :* fin.

## M7 — Le choix du monde (`a17_choix`) — 3 actes
- *I — Le Foyer :* délibération ; chaque allié donne son avis ; l'Oracle (si vaincu) ajoute des lignes.
- *II — Les trois voies :* ordre / destruction / équilibre ; **le héros n'est jamais souverain**.
- *III — Conséquence :* événements `a17_ev_*`.

## M8 — Le dernier souffle (`a17_retour`) — 3 actes
- *I — Retour à Brumeval (48,58) :* parcours, PNJ de l'arc 1 ; médaillon selon Q058.
- *II — Épilogue :* `a17_brumeval`.
- *III — Fin :* `saga_conclue`.

## Optionnels
- **Oracle enfoui** (M1), **La Salle des Absents** (Confins), retours de reflets.

## Vérification
- Révélations dans l'ordre ✔ ; points À ARBITRER laissés ouverts ✔ ; Nyrathos cohérent ✔ ; région inédite sans modifier l'existant ✔ ; coordonnées de données (Terres Corrompues, choix à (262,414)) à **déplacer dans les Confins** à l'intégration (changement de données à valider) ✔.
# Région inédite de l'arc 17 — « Les Confins du Premier Souffle » (`confins`) `[PROPOSITION — création autorisée 12/12]`

## Pourquoi une nouvelle région
La carte est une grille pleine : 21 cellules de 96×72 cases (3 colonnes × 7 lignes), toutes occupées. Les régions existantes sont déjà des lieux d'arcs précédents ; l'arc final a besoin d'un lieu **qui n'a jamais été visité** et qui répond à « le premier souffle ». Les Terres Corrompues et le Temple Enfoui deviennent la **route d'accès** et le dernier campement ; la nouvelle région en est le **point d'arrivée**.
**Emplacement :** cellule **(192, 504)**, 96×72 cases, directement **au sud du Temple Enfoui** (192,432). Aucun existant déplacé.
**Accès :** un seul, par le Temple Enfoui, ouvert à la fin de `a17_verite` (la fresque des deux puissances révèle une porte). Pas de téléportation libre avant la première visite ; après, retour possible depuis le camp d'entrée.

## Identité visuelle
- Un plateau de **verre noir et de poussière d'or pâle**, fendu par une longue faille lumineuse (« la Fente »).
- Le ciel est **moitié aube, moitié crépuscule**, sans soleil ni lune : une ligne verticale sépare les deux lumières et dérive lentement.
- Silence relatif : vent très fin, résonances ; aucune végétation vivante, mais des **formes végétales de cristal** (écho de la Forêt de Cristal).
- Palette : noir profond, or pâle, blanc cendré, une seule touche de bleu froid dans les reflets.
- Règle de lisibilité : la lumière d'or et l'ombre noire **ne sont jamais présentées comme bien et mal** (nature d'Aether/Nyx À ARBITRER).

## Mécanique propre : l'alternance des deux lumières
Cycle serveur d'environ 8 minutes (déterministe) : **Lumière** (or) → **Passage** (30 s, crépuscule) → **Ombre** (noir) → **Passage**.
- Lumière : le terrain « se fixe » (ponts solides, portes d'or ouvertes) ; les ennemis d'ombre sont affaiblis mais les gardiens d'Aether sont renforcés.
- Ombre : le terrain « se transforme » (passages qui se déplacent, portes d'ombre ouvertes) ; l'inverse pour les ennemis.
- Le joueur n'est favorisé par aucun des deux : **les deux lumières sont des outils**.
- Implémentation : un paramètre global de matériaux + un état d'alternance lu par les portes et les ennemis ; pas de simulation. Multijoueur : même horloge pour tous.

## Géographie (quatre zones + une cachée)
| Zone | Coordonnées (centre) | Description | Fonction |
|---|---|---|---|
| **Le Seuil des Cendres blanches** | (240,512) | plaine de cendre claire, débris de sceaux anciens (anneaux de métal fendus), camp d'entrée | arrivée, point de repos, retour rapide |
| **La Mer des Reflets** | (214,538) | grands miroirs d'eau peu profonde ; chaque reflet montre un lieu des arcs précédents (Brumeval, désert, forêt…), sans parole | exploration ; combats contre des **reflets** d'ennemis connus |
| **L'Escalier des Sceaux** | (262,545) | spire de verre noir de quatre paliers ; chaque palier est un sceau | **donjon principal** |
| **Le Foyer** | (240,566) | cratère d'or pâle au bord de la Fente ; lieu du dernier combat et du choix | arène finale |
| *La Salle des Absents* (secrète) | (206,560) | chambre souterraine accessible par l'Oracle enfoui (voir `boss_nyrathos_oracle.md`) | donjon facultatif |

## Lieux d'intérêt (exploration)
1. **Les anneaux brisés** (240,520) : cinq anneaux de métal fendus ; chacun correspond à un cercle brisé vu au long de la saga (forêt, désert, volcan…), sans prouver une origine commune.
2. **Le rivage des Souvenirs** (210,530) : possibilité de revoir en reflet un moment clé (non jouable ; vision courte).
3. **Le Pont qui hésite** (225,550) : pont dont la solidité dépend de la lumière.
4. **La stèle sans nom** (252,555) : écho de la tombe sans nom de Brumeval ; couronne fendue gravée.
5. **L'arbre de verre** (232,540) : seul « arbre » de la région ; cache d'un objet (non chiffré).

## Créatures (aucune fiche nouvelle)
- **Reflets :** ennemis connus (loup corrompu, horreur corrompue, cultiste de Nyx, chevalier déchu, golem de cristal) avec **visuel de reflet** (traits miroir) ; mêmes patterns, jamais plus de 3 simultanés.
- **Gardiens d'Aether** (2 400–3 000 PV) et **golems célestes** : côté Lumière.
- **Ombres du Sans-Nom** (élite 13 500 PV) : côté Ombre ; **une seule** à la fois, jamais en dehors de l'Escalier.
- **Écho de l'Éclipse** (élite 9 500 PV) : garde du premier palier.
- **Aucune bête sauvage** : la région est vide de vie ordinaire (aucune faune ne vit ici).

## Donjon : L'Escalier des Sceaux (4 paliers)
| Palier | Sceau | Mécanique | Ennemis | Récompense |
|---|---|---|---|---|
| 1 — Obéissance | « les rangs » | rester en formation avec des reflets | 3 reflets de chevaliers déchus + écho de l'Éclipse | clé 1 |
| 2 — Peur | « la nuit » | pièces dans l'Ombre : la lumière est limitée | 2 cultistes de Nyx, horreurs | clé 2 |
| 3 — Ambition | « la montée » | plateformes qui se transforment ; course contre l'alternance | loups corrompus, reflets d'élite | clé 3 |
| 4 — Protection devenue contrôle | « la porte » | escorte d'un PNJ qui bloque les passages | gardiens d'Aether | clé 4 |
- **Énigme musicale (autorisée en donjon) :** la porte du Foyer s'ouvre avec **quatre notes** trouvées sur les quatre paliers (une par palier ; clin d'œil aux notes des sylphes). Les notes se jouent à la porte (instrument de la région). Puzzle simple : l'ordre est suggéré par les quatre clés.
- Durée visée : 20–30 min. Point de repos au milieu.

## Événements dynamiques
- **Le passage des lumières** (toutes les 8 min) : change les règles ; un message court prévient 20 s avant.
- **Retours** : des alliés des arcs précédents apparaissent en reflet pour aider ou parler (selon les choix passés), sans combattre à la place du joueur.
- **Brèche de reflets :** un groupe de 3 reflets surgit à un point aléatoire de la Mer.

## Gameplay et possibilités
- Vol autorisé (appris depuis l'arc 9) sauf dans l'Escalier ; lévitation sur le Pont qui hésite.
- Pas de montures dans les Confins.
- Exploration libre ; points de repos au Seuil et à mi-Escalier.
- **Rejouable :** après la saga, la région reste ouverte ; ennemis mis à l'échelle ; pas de récompense chiffrée nouvelle.

## Multijoueur et performances
- Instance de région légère : une carte de la taille des autres ; pas de foliage ; matériaux simples ; ennemis ≤ 12 actifs ; reflets = même mesh que l'original avec matériau miroir.
- Alternance : un horloge serveur, un paramètre de matériau global ; pas de calcul d'éclairage dynamique par frame.
- Le Foyer est une arène **instanciée par groupe** (pour le boss final).

## Intégration au lore
- Aucune explication définitive : la région montre **les traces** d'une séparation, jamais l'explication (origine absolue du Premier Souffle, nature d'Aether/Nyx, identité du « premier oui », du Sans-Nom : tous **À ARBITRER**).
- Les éléments qui rappellent des arcs précédents (anneaux, couronne fendue, dons) restent **des indices**, pas des preuves d'origine commune.
# Nyrathos et l'Oracle enfoui — intégration à la continuité `[VALIDÉS 12/12 ; détails = PROPOSITION]`

## Nyrathos, rejeton de Nyx (`boss_corrompues`, 46 000 PV — à recalculer)
**Établi :** nom et description dans les données (« rejeton de Nyx ») ; zone d'origine : Terres Corrompues ; l'arc 17 attend « une menace sans visage » et un dernier combat en trois phases.
**Origine proposée (à valider) :** Nyrathos est l'**effet** des sceaux noirs, pas Nyx elle-même. Chaque sceau retenait une part de « ce qui se transforme » ; accumulée aux Terres Corrompues, cette part a pris corps. « Rejeton » = sous-produit, pas descendant. **Rapport avec le Sans-Nom : non tranché (À ARBITRER)**.
**Motivation :** il ne veut pas régner ; il veut **achever** la transformation, tout ramener à l'informe. Il ne hait rien : il continue. Cela justifie qu'il n'ait pas de visage : il emprunte, brièvement, les visages de ceux qui ont « dit oui » ou « dit non » (sans nom, sans identification).
**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distance (proposition de lien ; à valider, non affirmé en jeu).
**Ce qui reste caché :** la nature de Nyx, qui a proposé le premier oui, ce qu'est exactement le Sans-Nom.

### Combat (arène : le Foyer, Confins ; position de boss à déplacer des Terres Corrompues)
Plusieurs phases, mécaniques réelles, **durée cible 9–14 min**, multijoueur scalé.
1. **Phase I — Le Voilé** (100→70 %) : alternance Lumière/Ombre ; Nyrathos est vulnérable seulement dans la lumière contraire à son état ; patterns lents mais larges ; les alliés tiennent des **points** (3 piliers) que le joueur doit réactiver.
2. **Phase II — La Rupture** (70→40 %) : le sol se fracture (Fente), plateformes qui se transforment ; il appelle des reflets (3 max) ; mécanique : faire basculer l'arène d'un côté pour l'exposer.
3. **Phase III — Les Visages** (40→15 %) : il emprunte des « visages » (silhouettes de boss précédents sans nom) et reproduit un **seul pattern** de chacun, annoncé par un signal (garantit la lisibilité) ; adds limités.
4. **Phase IV — Le Sans-Visage** (15→0 %) : forme finale ; une seule mécanique : « tenir ensemble » (les joueurs doivent rester dans la même lumière) ; fenêtre de dégâts après chaque cycle ; mort de Nyrathos = scène brève.
- **Conséquences :** les sceaux se desserrent ; le choix (ordre / destruction / équilibre) devient possible ; le monde ne se « guérit » pas.

## L'Oracle enfoui (`boss_temple`, 59 800 PV — optionnel)
**Établi :** boss existant du Temple Enfoui ; le « panneau des deux puissances » en est un écho (arc 9). Ennemis du temple existants : prêtre enfoui, serpent du temple, gardien du temple.
**Origine proposée :** dernier gardien d'un ordre qui enregistrait ce qui fut dit au seuil ; il a transformé sa propre voix en fresque.
**Motivation :** il garde la **question**, pas la réponse ; il refuse le passage à qui veut « savoir » sans avoir « porté » (condition : avoir terminé au moins les épreuves de l'arc 15 ; sinon il est inattaquable et renvoie).
**Combat :** 3 phases (parole / éclats / silence), mécanique des **mots** (sons à éviter par couleur) — pas de notes de musique ; durée 8–11 min.
**Récompense / découverte (justifie le facultatif) :**
- accès à **La Salle des Absents** (donjon facultatif des Confins) : on y voit **les mains** qui ont offert les « dons » (médaillon, fiole, masque…), sans visage ni nom ;
- un objet unique (non chiffré) ;
- des lignes de dialogue supplémentaires au moment du choix final ;
- **aucune réponse** aux points À ARBITRER.
**Place dans le lore :** il confirme que « le don » est un motif réel, sans dire qui.
# Préparation de l'intégration (étape suivante) — rien n'est encore modifié dans les données de jeu

## 1. État
- Dossiers : `narratif/arcs/arc01_DOSSIER_RECONSTRUCTION_MISSIONS.md` + `narratif/refonte/arc02…arc17_refonte.md`, `00_CONVENTIONS_ET_INCOHERENCES.md`, `arc17_region_confins.md`, `boss_nyrathos_oracle.md`.
- Décisions du 12/12 intégrées. **Aucune donnée de jeu modifiée.**

## 2. Corrections de niveaux à appliquer à l'intégration
| Quête | Avant | Après |
|---|---|---|
| `q063` | 12 | 10 |
| `q024` | 56 | 48 (revisite, dispo après `arc12_termine`) |
| `q032` | 38 (dans arc 12) | 38, déplacée dans la chaîne arcs 8–10 |
| `a15_odran` | 78 | 60 |
| `a15_grand_dragon` | 78 | 62 |
| `q067`, `q068`, `q069` | 80, 82, 84 | 66, 70, 74 |
| `dr_varkharys` | 86 | 80 |
| `q070`, `q071` | 86, 88 | 82, 85 |
| `dr_neragor` | 89 | 88 |
| `q072` | 90 | 90 |

## 3. Nouveaux éléments à créer (dans `narratif/` et `fiches/`)
- Quêtes : `a17_breche`, `a17_confins`, `a17_escalier`, `a17_oracle` (optionnel), 3 « entraînements d'Odran » (arc 15), éventuel `a9_envol` v2 (déjà décrit).
- Table de zones : `confins` (192,504) 96×72 dans `zones.json` ; table de patterns inchangée (aucune créature nouvelle).
- `saga.json` : arc 17 régions = `corrompues`, `temple`, `confins`.
- Données de boss : déplacer l'apparition de `boss_corrompues` (Nyrathos) vers le Foyer (Confins) ; recalculer les PV de Nyrathos, Nérissa, Varkharys, Néragor, Oracle (méthode des conventions).
- Mécaniques : froid, marées, chaleur, courants, montures, mirages, alternance (cahier technique des conventions).

## 4. Dépendances à vérifier avant de toucher aux données
Chaîne principale : `arc01_termine → a2… → arc02_termine → … → arc16_termine → a17_… → saga_conclue`. Points sensibles : q058 → arc 17 (médaillon) ; q032 déplacée ; `a9_envol` → `mission_vol` (aerien.json) ; q024 revisite ; arc 15 (chaîne q062 → … → q072) ; Oracle (prérequis arc 15).

## 5. Étapes pour la compilation et les tests (quand l'intégration sera faite)
1. Allume le PC, ouvre l'app Claude desktop (pour que je pousse les fichiers en attente : ship39 + les nouveaux).
2. Lance `Outils\compiler_et_tester.bat`.
3. Dis « vérifie » : je lis `compilation.log`, `tests.log` et le log du jeu.
4. Après l'intégration des données narratives : `test_narratif` (parité avec la référence à adapter : les arcs auront de nouvelles quêtes) et les tests UE (comptes de quêtes/dialogues à mettre à jour).

## 6. Points bloquants
- Aucun bloquant technique pour les dossiers.
- **À valider :** déplacement de Nyrathos vers les Confins ; recalcul des PV (mesure du DPS au test) ; niveau de Skald.
- **Bridge PC déconnecté** : les fichiers en attente (ship39) ne sont pas encore sur ton PC.
