# RAPPORT — Sprint 1, Tâche 2 : optimisation du rendu de `jeu3d.html` (P1 à P8) et mesure des 402 compétences

Date : 01/12/2026. Auteur : Claude. Branche : `sprint1/v2.1`. Point de départ : commit `65c5d36` (= `main` + rapport T1).
Décisions du créateur appliquées : P1 à P8 validées (un commit et des preuves avant / après chacune) ; cible `jeu3d.html` (D-001) ;
mesure des 402 compétences avant toute réduction de particules ; toute dégradation visuelle signalée avant application.

## 0. À lire d'abord

- **Mon environnement n'a pas de carte graphique.** Chrome dessine en logiciel (llvmpipe), sur 2 cœurs. Les FPS absolus (1 à 5 i/s) ne valent ni pour un PC ni pour un téléphone. Ce rapport s'appuie donc surtout sur des grandeurs indépendantes de la carte graphique :
  - appels de dessin, triangles, objets ;
  - temps JavaScript par poste ;
  - contrôles de résultat identique (pixels, objets, instances).
- **L'environnement a été redémarré plusieurs fois pendant la nuit.** Les mêmes fichiers, mesurés avant et après un redémarrage, ont tourné environ 25 % plus lentement (preuve dans `T1/…/avant` et `bench/avant_r`). C'est pourquoi **chaque comparaison avant / après a été faite dos à dos**, configuration par configuration, sur deux copies figées du dépôt.
- **Banc « cadence 60 i/s simulée »** : le temps de jeu avance de 1/60 s par image affichée. Le travail par image (logique, personnages, effets) est ainsi celui d'un appareil à 60 i/s. Sans ce réglage, chaque image lente fait avancer le jeu de 0,1 s, ce qui fausse P1 et P6.
- **Vrais chiffres** : P8 ajoute un écran de mesure (touche F3, ou `?perf=1` dans l'adresse sur téléphone). Bouton « Copier » : il donne les chiffres d'un vrai appareil, à recoller dans un rapport.

## 1. Mesure des 402 compétences (demandée avant toute réduction)

- **Protocole.**
  - **Lieu** : Mines de Mithral, le lieu le plus léger d'après T1. Vue 640 × 360, qualité basse, 4 cibles immobiles.
  - **Mesure par compétence** : 1,2 s sans sort (ligne de base), puis lancement, puis 2,4 s mesurées.
  - **Grandeurs relevées** :
    - surcoût du temps d'image (médiane et pic) ;
    - appels de dessin ajoutés ;
    - particules au maximum ;
    - objets 3D visibles ajoutés ;
    - temps des fonctions d'effets ;
    - dégâts infligés ;
    - erreurs.
  - **Couverture** : 402 compétences lancées sur 402, aucune erreur.
- **Indice de coût** : moyenne de quatre rapports au 90ᵉ centile — surcoût d'image / 18,9 ms, appels ajoutés / 34, particules / 148, objets 3D / 30 — exprimée sur 100.
- **Résultat principal** : les compétences coûteuses ne le sont **pas par leurs particules**. Il y en a 228 au plus, et le jeu les plafonne déjà à 900. Elles coûtent par **les centaines de pièces 3D de leurs formes** (cous d'Orochi, chaînes, queues, ultimes), qui ajoutent jusqu'à **+471 appels de dessin**.
- **Seuil retenu** : indice ≥ 150, soit **18 compétences**. Les 20 premières ont été mesurées avant / après P7.
- **Top 20** (indice) :
  1. Huit Couronnes, une seule gueule (Orochi ultime) 823 ;
  2. Corps du serpent-roi (Orochi C11) 679 ;
  3. Masque du renard ancien (Kitsune C9) 327 ;
  4. Apocalypse maudite 248 ;
  5. Fin des profondeurs (Léviathan ultime) 248 ;
  6. Mue du grand Phénix 240 ;
  7. Apocalypse draconique 220 ;
  8. Éclipse totale 212 ;
  9. Étreinte des racines minérales 208 ;
  10. Maître des ombres incarnées 204 ;
  11. Chaînes de magma 182 ;
  12. Éveil de l'hôte abyssal 173 ;
  13. Apocalypse putride 167 ;
  14. Testament du Roi déchu 164 ;
  15. Chaînes pyriques 161 ;
  16. Chaînes de l'enfer 160 ;
  17. Étreinte venimeuse 159 ;
  18. Tentacules du néant 155 ;
  19. Chaînes de la mort 146 ;
  20. Chaînes de l'oubli 140.

  Ce top compte 9 compétences nouvelles et 11 historiques.
- **Fichiers** (`mesure_402/`) :
  - `tableau_402.md` : classement complet des 402 ;
  - `mesure_402_competences.csv` ;
  - `skills_avant.json` ;
  - `log_avant.txt`.
- **Limites** :
  - le surcoût d'image est bruité (écart type de la ligne de base : 11 ms) ; les appels de dessin et les objets 3D, eux, sont fiables ;
  - correction faite le 01/12 : le champ « nouvelle » était faux à la première écriture ; il a été recalculé d'après la liste des 12 nouvelles familles ;
  - les 39 ultimes « classiques » ne sont pas détectés comme ayant un effet par l'ancien test `t3d_270`. C'est une limite connue du test, identique avant et après.

## 2. Les huit optimisations

| # | Ce qui a été fait | Changement visuel | Mesure principale (avant → après, dos à dos) | Commit |
|---|---|---|---|---|
| P1 | Relief des personnages mis en cache : le dessin d'un personnage est enregistré ; s'il est identique à l'image précédente, rien n'est recalculé ni renvoyé ; s'il a déjà été vu, le relief est repris d'un cache (96 images, 48 sur téléphone) | **Aucun** : 1 124 comparaisons pixel par pixel, 0 différence | Temps « acteurs 3D » en combat : -32 à -59 % (8 mesures) ; en exploration : -17 à -56 %, sauf 2 mesures sans gain | `a2fd731` |
| P5 | Construction des blocs de décor étalée sur plusieurs images (générateur) ; correctif : budget adapté aux images lentes | Aucun sur le résultat final : 983 objets instanciés, 6 836 instances, 471 768 triangles avant et après | Travail d'un bloc d'un seul tenant : 28 ms (médiane) et 56 ms (pire) → étapes de 0,6 ms (médiane), 26 ms (pire). Décor complet après un saut de 100 m : 2,6 s avant → 2,8 s | `fef0c70`, `c55f856` |
| P6 | PNJ lointains (> ~31 m) mis à jour un pas sur 8, avec le temps cumulé ; sur écran tactile, au plus 3 pas de logique par image (`js/` non modifié) | Aucun. Sur téléphone, sous 20 i/s, le jeu ralentit au lieu de s'enliser | Écart de temps des PNJ lointains : 0 s. `updateNpc` : -33 à -76 % par image (Village : 0 à -2 %, ses PNJ sont tous proches). Logique sur téléphone : -27 à -55 % | `4c5db68` |
| P8 | Écran de mesure en jeu (F3 ou `?perf=1`), bouton « Copier » | Aucun quand il est fermé | — (outil de mesure) | `ffbdeb5` |
| P2 | Appels de dessin : diagnostic de leur répartition, puis trois essais mesurés | Aucun pour la version retenue | Retenu : objets instanciés vides du village pilote retirés du rendu. Essais laissés désactivés : regroupement entre blocs (appels -13 à -33 %, mais triangles +20 à +180 %) et par bloc (appels -10 à -24 %, triangles +0 à +25 %). Bilan négatif sur le rendu de test | `0f24a21` |
| P7 | Pièces identiques des formes 3D regroupées en objets instanciés, recalés à chaque image (`batch3d.js`) ; aucune particule retirée | Aucun : captures avant / après identiques ; 0 pièce rendue à son dessin normal | Top 20 : appels ajoutés, médiane 79,5 → 4. Orochi ultime 376 → 18 ; Corps du serpent-roi 471 → 9 ; chaînes 96-109 → 0-4 | `f9dadea` |
| P3 | Niveau de détail selon la distance (au-delà de 22 m : version allégée des décors) — **option « lod », désactivée** | **Oui, faible** : arbres lointains moins fournis ; décision du créateur requise | Option ouverte : triangles -1 % (Forêt), -10 % (Marais), -10 % (Village) ; FPS +2 à +14 % (dans le bruit) | `d71fa00` |
| P4 | Ombres « économiques » (une image sur deux, zone ±18 m, carte d'ombre plus petite) — **option, désactivée** | **Oui, faible** : ombres un peu moins nettes, coupées plus près ; décision du créateur requise | Option ouverte : FPS +11 à +17 %, appels -5 à -16 % | `a0973bb` |

Pour chaque P, le dossier `T2/Pn/` contient les mesures avant et après, la comparaison `avant_apres.md`, les captures, les scripts et le contrôle propre à l'optimisation. Il contient aussi la non-régression du commit précédent.

**Ordre des commits** : P1, P5, P6, P8, P2, P7, P5 (correctif), P3, P4. Les optimisations sans risque visuel sont passées d'abord ; les deux options qui changent l'image (P3, P4) sont passées en dernier.

## 3. Ce que je n'ai pas pu faire, ou fait autrement que prévu

- **Cible 30 i/s sur téléphone, 60 i/s sur PC : non vérifiable ici.** Aucun vrai appareil. Les gains sont mesurés sur le travail du processeur et sur ce qui est dessiné. Le gain réel est à relever avec F3 sur tes appareils.
- **P2 (instanciation) : peu de gain retenu.** Le jeu instanciait déjà décors et herbe par quart de bloc. Regrouper davantage fait perdre le tri hors champ ; sur le rendu de test, le bilan est négatif. Les options restent dans le code (`GINST`, `WMERGE`), à réessayer sur un vrai appareil.
- **P3 (LOD) et P4 (ombres) : faits, mais désactivés.** Ils changent légèrement l'image : selon ta règle, je les signale avant de les appliquer. Il suffit d'un mot pour les activer par défaut.
- **P7 : « réduire les particules » n'était pas la bonne réponse d'après la mesure.** L'optimisation porte sur le nombre de pièces 3D, sans rien retirer à l'image.
- **P5 a d'abord introduit un défaut** : sur un appareil lent, les blocs apparaissaient plus tard (7,1 s au lieu de 2,6 s). Je l'ai trouvé en vérifiant P3 et corrigé (`c55f856`) : 2,8 s.

## 4. Défauts existants relevés (non corrigés, à décider)

- **`world3d.js`, `updateWorld` : la mise à jour des décors « dynamiques » est dans un commentaire.** Sur la même ligne, après `// écran titre : pas encore de héros`, le code de la boucle `refreshDyn` a été placé dans le commentaire : il ne s'exécute jamais. Conséquence probable dans la 3D :
  - les coffres ne s'ouvrent pas visuellement ;
  - les cachettes secrètes ne se cachent ni ne se révèlent ;
  - les flammes ne s'animent pas ;
  - les ressources épuisées ne disparaissent pas.

  Ce défaut était déjà présent avant la Tâche 2. Le corriger change le comportement visible : à valider (Tâche 10.4).
- **Village pilote vu de loin** : dans le Marais, environ 300 des 900 appels de dessin viennent des pièces du village pilote de Brumeval, visible à une cinquantaine de mètres. Une simplification de ses bâtiments vus de loin serait une piste. Elle touche au rendu, donc elle est à valider.

## 5. Non-régression

Après chaque commit : `t3d_270` (402 compétences lancées), `t_nm132` (132 nouvelles), `narr2` (44 missions, rechargement de la sauvegarde). Chaque commit a été figé dans une copie séparée pour ces tests. Référence avant optimisation : 363/402, 132/132, 44/44, aucune erreur.

| Commit | Résultat |
|---|---|
| P1 (`a2fd731`) | t3d_270 363/402, t_nm132 132/132, narr2 44/44 + rechargement, aucune erreur : identique à avant |
| P5 (`fef0c70`) | t3d_270 363/402, t_nm132 132/132, narr2 44/44 + rechargement, aucune erreur : identique à avant |
| P6 (`4c5db68`) | t3d_270 363/402, t_nm132 132/132, narr2 44/44 + rechargement, aucune erreur : identique à avant |
| P8 (`ffbdeb5`) | t3d_270 363/402, t_nm132 132/132, narr2 44/44 + rechargement, aucune erreur : identique à avant |
| P2 (`0f24a21`) | t3d_270 363/402, t_nm132 132/132, narr2 44/44 + rechargement, aucune erreur : identique à avant |
| P7 (`f9dadea`) | t3d_270 363/402, t_nm132 132/132, narr2 44/44 + rechargement, aucune erreur : identique à avant |
| P5c (`c55f856`) | t3d_270 363/402, t_nm132 132/132, narr2 44/44 + rechargement, aucune erreur : identique à avant |
| P3 (`d71fa00`) | t3d_270 363/402 identique ; t_nm132 et narr2 interrompus le 01/12 à 11 h 43 (non terminés) |
| P4 (`a0973bb`) | non lancé (interrompu) |

## 6. Liens et suite

- Liens figés : voir la fin du rapport (commit final).
- Décisions demandées au créateur :
  1. activer ou non P3 (LOD) et P4 (ombres éco) par défaut ;
  2. corriger ou non le défaut `refreshDyn` (section 4) ;
  3. faut-il réessayer les regroupements P2 sur un vrai appareil (avec F3) ?
