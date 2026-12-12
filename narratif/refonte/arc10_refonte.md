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
