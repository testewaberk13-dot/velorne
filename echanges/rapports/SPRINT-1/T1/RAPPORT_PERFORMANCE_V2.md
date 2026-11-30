# RAPPORT_PERFORMANCE_V2 — Sprint 1, Tâche 1 : audit de performance de `jeu3d.html`

Date : 30/11/2026. Auteur : Claude. Statut : **mesure seule, aucune modification du jeu.**
Code mesuré : branche `main`, commit `26f9fe9`, sans aucun changement (copie de travail séparée). Les mesures passent par des instruments ajoutés depuis le navigateur pendant le test (compteurs, enveloppes de chronométrage). Aucun fichier du jeu n'est modifié.

## 0. À lire d'abord : ce que ces chiffres valent

- **Il n'y a pas de carte graphique dans mon environnement.** Chrome dessine en logiciel (ANGLE → Vulkan → **llvmpipe**), sur **2 cœurs Intel Xeon à 2,1 GHz**. Le dessin est fait par le processeur.
- **Les FPS ci-dessous ne sont donc PAS ceux d'un vrai PC ni d'un vrai téléphone.** Ils servent à **comparer les régions entre elles** et à repérer où le jeu travaille le plus. Je ne les présente pas comme des FPS réels.
- Le profil processeur le confirme : **90 à 96 % du temps d'une image** se passe hors de JavaScript, dans le dessin logiciel (« (program) » dans le profil).
- **Ce qui reste exploitable** :
  - le temps JavaScript par image (logique du jeu, préparation 3D) ;
  - le nombre d'appels de dessin, de triangles, d'objets, de lumières, de particules et de shaders ;
  - les longues tâches (saccades) ;
  - la mémoire.

  Ces valeurs ne dépendent pas, ou peu, de la carte graphique.
- **Les vrais FPS demandent un test sur tes appareils.** Le jeu affiche déjà son compteur interne (`V3D.PROF.fps`). Je peux ajouter un écran de mesure en T2 si tu le valides.

## 1. Protocole

- **3 configurations** :
  - **PC haute** : 1280 × 720, qualité « haute », rendu interne 747 × 420 ;
  - **Mobile moyenne** : téléphone émulé 844 × 390, écran tactile, densité 2, qualité « moyenne », rendu interne 762 × 352 ;
  - **Mobile basse** : même téléphone, qualité « basse », rendu interne 623 × 288.
- **21 régions** : Forêt de Sylvemousse et les 20 grandes régions. Téléportation au centre de chaque région, sur une case libre (pour la forêt : case 85,10, hors village et hors camp), puis 4 s d'attente pour le chargement des blocs. L'heure est fixée à midi.
- **Exploration** : 10 s de marche en carré (touches physiques D, S, A, W — D, S, Q, Z sur AZERTY —, une direction toutes les 1,5 s), ce qui inclut le chargement des blocs de décor.
- **Combat** : 10 s avec 8 ennemis de la région autour du héros. Ils sont rendus invincibles pour que le combat dure. Le héros, invincible lui aussi, lance en boucle 5 sorts de feu et attaque. 81 à 158 sorts lancés au total selon la configuration.
- **Valeurs relevées** :
  - pour chaque image : durée, appels de dessin (ombres + scène + post-traitement), triangles ;
  - temps JavaScript par fonction : `tick`, `updateEnemies`, `updateNpc`… et les compteurs internes `V3D.PROF` ;
  - longues tâches (> 50 ms) ;
  - contenu de la scène (objets, instances, lumières) ;
  - mémoire (tas JavaScript, géométries, textures, shaders).
- **Profil processeur** (échantillonnage 0,5 ms, 10 s) : Forêt en exploration et Cratère de Cendrefeu en combat.
- Aucune erreur console pendant les 3 passes.

## 2. Résultats par région (FPS en rendu logiciel, à comparer entre régions)
| Région | PC haute expl. / combat (FPS) | Mobile moyenne expl. / combat | Mobile basse expl. / combat | Appels de dessin PC expl. / combat | Triangles PC expl. | Particules en combat (PC) |
|---|---|---|---|---|---|---|
| Forêt de Sylvemousse | 1.2 / 1.1 | 1.6 / 1.3 | 3.0 / 2.3 | 276 / 320 | 443 970 | 78 |
| Désert d'Arkhan | 2.8 / 1.5 | 3.9 / 2.0 | 5.7 / 3.2 | 253 / 310 | 209 971 | 66 |
| Pics de Givrenuit | 3.1 / 1.6 | 4.7 / 2.4 | 6.8 / 3.6 | 306 / 343 | 142 392 | 142 |
| Marais de Grisebrume | 1.1 / 0.9 | 1.4 / 1.1 | 2.0 / 1.5 | 797 / 824 | 783 604 | 100 |
| Cratère de Cendrefeu | 3.9 / 1.6 | 4.4 / 2.2 | 5.5 / 3.1 | 214 / 252 | 232 722 | 211 |
| Citadelle de Malvorak | 2.9 / 1.5 | 4.3 / 2.0 | 6.1 / 3.3 | 289 / 449 | 146 844 | 82 |
| Côte des Épaves | 2.4 / 1.3 | 3.5 / 1.9 | 5.2 / 3.1 | 317 / 369 | 292 562 | 79 |
| Plaines d'Or | 2.0 / 1.3 | 2.9 / 1.9 | 5.0 / 3.2 | 315 / 346 | 240 818 | 96 |
| Forêt de Cristal | 2.5 / 1.4 | 3.6 / 2.1 | 6.3 / 3.5 | 295 / 337 | 204 358 | 175 |
| Jungle Sangvert | 2.0 / 1.2 | 3.2 / 1.6 | 5.1 / 3.0 | 384 / 431 | 291 654 | 150 |
| Oasis des Mirages | 2.5 / 1.4 | 3.4 / 1.8 | 5.6 / 3.3 | 345 / 383 | 287 059 | 105 |
| Monts de Fer | 2.7 / 1.4 | 4.0 / 2.0 | 5.2 / 3.3 | 375 / 432 | 250 207 | 116 |
| Hurlevents | 2.1 / 1.3 | 3.0 / 1.9 | 4.9 / 2.8 | 431 / 470 | 360 501 | 48 |
| Vallée des Ombres | 2.7 / 1.5 | 3.3 / 1.8 | 5.4 / 3.2 | 357 / 425 | 265 949 | 137 |
| Fjord des Baleines | 2.6 / 1.4 | 3.7 / 2.0 | 6.1 / 3.3 | 424 / 461 | 265 157 | 112 |
| Archipel des Sirènes | 2.7 / 1.4 | 3.8 / 2.0 | 6.3 / 3.2 | 240 / 282 | 198 978 | 76 |
| Îles flottantes d'Aether | 2.7 / 1.5 | 3.3 / 1.9 | 5.2 / 2.8 | 324 / 366 | 249 561 | 171 |
| Terres Corrompues | 2.9 / 1.5 | 3.8 / 2.0 | 5.4 / 3.3 | 322 / 405 | 203 195 | 129 |
| Mines de Mithral | 4.5 / 2.0 | 5.7 / 2.6 | 8.0 / 4.1 | 252 / 296 | 117 216 | 407 |
| Cavernes de Lave | 3.4 / 1.7 | 4.7 / 2.4 | 7.5 / 3.8 | 220 / 258 | 153 278 | 164 |
| Temple Enfoui | 3.3 / 1.5 | 4.4 / 2.2 | 6.8 / 3.7 | 264 / 305 | 187 836 | 122 |
Moyennes des 21 régions :

| Configuration | Expl. FPS | Expl. image moy. / p95 | Combat FPS | Combat image moy. / p95 | Appels expl. / combat | Triangles expl. |
|---|---|---|---|---|---|---|
| PC haute | 2,7 | 415 / 464 ms | 1,4 | 724 / 780 ms | 333 / 384 | 263 000 |
| Mobile moyenne | 3,6 | 304 / 348 ms | 2,0 | 532 / 597 ms | 358 / 415 | 199 000 |
| Mobile basse | 5,6 | 196 / 225 ms | 3,2 | 328 / 366 ms | 311 / 383 | 161 000 |

Écarts nets entre régions :
- **Marais de Grisebrume** est le pire partout : environ 800 appels de dessin et **784 000 triangles** en PC haute, soit 2,4 fois la moyenne des appels et 3 fois celle des triangles.
- **Forêt de Sylvemousse** vient ensuite, avec 444 000 triangles.
- **Mines de Mithral** et **Cavernes de Lave** sont les plus légères, avec 117 000 et 153 000 triangles.
- **Le combat coûte environ 2 fois l'exploration** dans toutes les régions.

## 3. Où part le temps (valeurs indépendantes de la carte graphique)

Temps JavaScript moyen par image (moyenne des 21 régions) :

| Poste | PC haute expl. | PC haute combat | Mobile basse expl. | Mobile basse combat |
|---|---|---|---|---|
| Logique `tick` (total par image) | 9,8 ms | 10,2 ms | 9,2 ms | 10,2 ms |
| … dont `updateEnemies` | 3,5 | 3,8 | 3,3 | 3,8 |
| … dont `updatePlayer` | 1,7 | 2,0 | 1,5 | 1,6 |
| … dont `updateNpc` (112 PNJ, tous, à chaque pas) | 1,3 | 1,3 | 1,2 | 1,2 |
| … dont `updateZones` | 1,1 | 1,0 | 1,0 | 1,0 |
| … dont `ambientWorld` | 0,8 | 0,7 | 0,7 | 0,7 |
| Rendu `render` (total par image) | 19,9 ms | 28,1 ms | 15,3 ms | 25,6 ms |
| … dont acteurs 3D (sprites → volume) | 5,4 | **10,1** | 5,3 | **11,2** |
| … dont envoi WebGL (`renderer.render`) | 11,8 | 13,0 | 7,5 | 11,4 |
| … dont monde (blocs, décor) | 1,9 | 0,6 | 0,3 | 0,2 |
| … dont effets | 0,7 | 0,9 | 0,4 | 1,3 |
| **Total JavaScript** | **≈ 30 ms** | **≈ 38 ms** | **≈ 25 ms** | **≈ 36 ms** |

À noter :
- **Le `tick` tourne 6 fois par image** parce que l'image est lente : le jeu rattrape le temps par pas fixes de 1/60 s, avec un plafond de 8 pas. Un pas coûte donc **environ 1,6 ms**. À 60 FPS, il n'y aurait qu'un pas par image.
- **Le rendu JavaScript seul (15 à 28 ms) dépasse déjà le budget de 16,7 ms d'une image à 60 FPS**, même sur ce processeur et avant tout dessin.

Autres mesures :
- **Scène** (exploration, PC haute) :
  - 1 888 objets ;
  - 640 maillages instanciés pour 23 755 instances, soit **37 instances par maillage en moyenne** (9 seulement en qualité basse) ;
  - 184 maillages simples ;
  - 9 lumières, dont 6 allumées et 1 soleil qui projette les ombres (carte d'ombres de 1 024 à 2 048 px, filtrage PCF).
- **Shaders** : **153 programmes** en haute, 109 à 116 en moyenne et basse.
- **Ressources** : 890 à 970 géométries et 63 à 72 textures.
- **Mémoire** : tas JavaScript de **128 à 154 Mo**.
- **Longues tâches** : 15 à 56 par fenêtre de 10 s, avec un maximum de **1,25 s**. Elles sont plus nombreuses en exploration qu'en combat, car la marche déclenche la construction des blocs de décor.
- **Particules en combat** : 48 à **551** à la fois.
- **Ennemis** : 393 à 401 vivants dans le monde ; ceux qui sont loin sont mis en sommeil.

Profil processeur (part du temps JavaScript hors dessin logiciel, voir `cpuprof.json`) :
- **Combat** :
  - `texSubImage2D` (envoi de textures au GPU) : 1,2 % ;
  - `volumize` (calcul du relief des personnages) : 1,0 % ;
  - `drawImage` : 0,9 % ;
  - `getImageData` (relecture de canevas) : 0,8 % ;
  - `updateEnemies` : 0,5 %.
- **Exploration** : `texSubImage2D` arrive en tête des fonctions identifiées, puis `updateEnemies` et `volumize`.

## 4. Goulots d'étranglement identifiés (par ordre d'impact probable sur un vrai appareil)

1. **Dessin des personnages en « volume »** (`main3d.js`, `volumize` et `updateActors`). À chaque changement d'image d'animation, le jeu :
   - redessine le sprite dans un canevas ;
   - **relit les pixels** (`getImageData`) ;
   - calcule une carte de distance en JavaScript ;
   - réécrit le canevas ;
   - **renvoie la texture** au GPU (`texSubImage2D`).

   Ce coût est proportionnel au nombre de personnages visibles : il passe de 5 ms à **10-11 ms par image en combat**. Les relectures de canevas obligent aussi le navigateur à attendre, sur un vrai GPU.
2. **Appels de dessin trop nombreux** : 300 à 450 par image en moyenne, **800 dans le Marais**, en comptant le passage des ombres, qui redessine une grande partie de la scène. L'instanciation existe déjà, mais elle est **découpée par bloc et par quart de bloc**, avec 9 à 37 instances par maillage. Les mêmes arbres et touffes d'herbe donnent donc beaucoup de petits appels.
3. **Triangles** : 160 000 à 260 000 en moyenne, **784 000 dans le Marais** et 444 000 dans la Forêt, sans réduction avec la distance. Il n'existe **aucun LOD par distance** (`THREE.LOD` est absent). Seul un niveau de détail global, lié à la qualité, est appliqué à la construction des blocs (`setKitLod`).
4. **Ombres** : le soleil projette des ombres sur une carte de 1 024 à 2 048 px en PCF, recalculée à chaque image en moyenne et haute qualité. Cela représente un deuxième passage d'une grande partie de la scène.
5. **Saccades lors du chargement des blocs** : un bloc est construit par image pendant la marche, et des shaders sont compilés au premier affichage (153 programmes). Les longues tâches vont jusqu'à **1,25 s** ici. Sur un vrai appareil, elles seront plus courtes, mais visibles.
6. **Logique de jeu** : environ 1,6 ms par pas.
   - `updateNpc` met à jour **les 112 PNJ à chaque pas, même très loin** du joueur.
   - Le rattrapage peut aller jusqu'à 8 pas par image. Sur un téléphone lent, cela crée un risque de spirale (image lente → plus de pas → image encore plus lente).
   - `tick` parcourt aussi **tous les décors du monde** (`WORLD.props`) à chaque pas pour les lumières (main.js, section « lumières »).
7. **Couches d'effets 2D** : les effets au sol et en l'air sont redessinés dans des canevas et envoyés comme textures à chaque image où il y a un effet. Le coût est faible aujourd'hui (0,4 à 1,3 ms) mais augmente avec les particules : jusqu'à 551.
8. **Mémoire** : 130 à 150 Mo de tas JavaScript et environ 950 géométries. C'est lourd pour un téléphone d'entrée de gamme. Aucune fuite n'a été observée sur 21 téléportations, mais je ne l'ai pas mesurée sur une longue partie.

## 5. Propositions d'optimisation pour la Tâche 2 (PROPOSITION, rien n'est fait)

Elles sont classées par gain attendu. Aucune ne supprime de contenu.

| # | Proposition | Goulot visé | Gain attendu (estimation, à vérifier) |
|---|---|---|---|
| P1 | Mettre en cache le relief des personnages par image d'animation (calcul une seule fois par sprite, direction et image, puis réutilisation) ; atlas de textures pour les personnages au lieu d'un canevas par acteur | 1 | Acteurs de 10 ms à moins de 2 ms en combat ; plus de relecture de canevas |
| P2 | Regrouper l'instanciation par type pour la zone visible (fusion des quarts de bloc), au lieu d'un maillage par quart de bloc | 2 | Appels de dessin divisés par 2 à 3 dans les régions denses |
| P3 | LOD par distance pour les décors (2 ou 3 niveaux, imposteurs pour les arbres lointains) et pour les créatures (moins de tranches de volume au loin) | 3 | Triangles divisés par 2 environ ; Marais et Forêt ramenés vers la moyenne |
| P4 | Ombres : distance d'ombre réduite, carte de 1 024 px sur mobile, mise à jour une image sur deux en moyenne, petits décors exclus de l'ombre | 4 | Passage des ombres réduit de 30 à 50 % |
| P5 | Construction des blocs étalée sur plusieurs images, et préchauffage des shaders (`renderer.compile`) au chargement d'une région | 5 | Moins de longues tâches pendant la marche |
| P6 | PNJ et décors lumineux : mise à jour seulement dans un rayon autour du joueur ; rattrapage plafonné à 3 pas sur mobile | 6 | Logique de 1,6 à environ 1 ms par pas ; pas de spirale |
| P7 | Limiter le nombre de particules par compétence et en tout (plafond selon la qualité, en sautant d'abord les particules les plus lointaines) | 7 | Effets stables même à plus de 500 particules |
| P8 | Ajouter un écran de mesure en jeu (FPS, appels de dessin, temps par poste) affiché sur demande | — | Permettre des mesures réelles sur ton PC et ton téléphone |

Pour la cible « 30 FPS mobile, 60 FPS PC » : **je ne peux pas promettre qu'elle sera atteinte** sans mesure sur un vrai appareil. P1, P2, P3 et P6 réduisent le travail mesurable ici. Le gain réel sur ton matériel reste à mesurer, avant et après, avec P8.

## 6. Limites de cet audit

- **FPS non réels** (rendu logiciel). Aucun test sur vrai téléphone ni vrai PC.
- Durée de chaque mesure : 10 s par région et par mode. Seuls 4 lieux par configuration ont des captures (Forêt, Cratère, Îles d'Aether, Temple).
- **Les 402 compétences n'ont pas été mesurées une par une** : le combat utilise 5 sorts de feu. Le classement des compétences les plus lourdes, demandé en T2, nécessite une mesure dédiée que je peux faire avant T2 si tu le souhaites.
- Le dessin logiciel occupe les 2 cœurs : la logique et le dessin se gênent. Les temps JavaScript sont donc **probablement surestimés** par rapport à un PC récent, et peut-être sous-estimés par rapport à un téléphone d'entrée de gamme.

## 7. Preuves

Dossier `echanges/rapports/SPRINT-1/T1/preuves/` :
- `mesures/res_pc_haute.json`, `res_mob_moyenne.json`, `res_mob_basse.json` : toutes les valeurs, par région et par mode ;
- `mesures/cpuprof.json` : les profils processeur ;
- `mesures/log_*.txt` : les journaux d'exécution ;
- `mesures/tableaux_bruts.md` ;
- `captures/` : 24 captures (exploration et combat, 4 lieux, 3 configurations) ;
- `scripts/` : les scripts de mesure, pour refaire le test.

## 8. Points à décider

1. Valider ou modifier les propositions P1 à P8 avant la Tâche 2.
2. Moteur visé par T2 à T4 : la mission désigne `jeu3d.html` comme version officielle en construction, alors que Godot 4 est aussi déclaré « base ». Je travaille sur `jeu3d.html` comme demandé dans cette mission, sauf avis contraire.
3. Faut-il mesurer chacune des 402 compétences avant T2, pour cibler les plus lourdes ?
