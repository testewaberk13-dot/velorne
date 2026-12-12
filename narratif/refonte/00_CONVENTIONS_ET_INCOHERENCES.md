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
