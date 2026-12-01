# P2-03 — Village jouable

Statut : **programmé et testé** (GUT + captures en rendu réel).

## Livré (`scripts/phase2/brumeval_world.gd`)
- **4 bâtiments** construits en 3D aux emplacements des maisons de jeu3d (`house_a`, `house_b` × 2, `house_c`) : murs, colombages, toit, porte, fenêtres éclairées, nom au-dessus.
  - **Forge de Borin** (60 ; 55) : la maison voisine de Borin et de l'enclume.
  - **Auberge du Brouillard** (36 ; 56) : **PROPOSITION**, jeu3d n'a pas d'auberge. Nom et emplacement à valider.
  - **2 maisons d'habitants** (sud-ouest et sud-est).
- **Collisions** sur tous les bâtiments (calque « murs » : ils arrêtent aussi les sorts).
- **Portes et zones d'accès** : une zone marquée devant chaque porte.
  - Auberge : repos, PV et Mana restaurés.
  - Forge : message « forge chaude ».
  - Maisons : « porte fermée ».
  - Les intérieurs ne sont pas construits (simplifié).
- **Place, chemins, pont, ruisseau, points d'intérêt** :
  - fontaine (place), enclume de la forge, Cercle des Arcanes, Sanctuaire des lames, Autel de l'Exception, pont ;
  - palissade, lampadaires, tonneaux, caisses (P2-02).

## Preuves
- `tests/test_p2_03_village.gd` (4 tests) :
  - 4 bâtiments (auberge, forge, 2 maisons) et 6 points d'intérêt dans la zone ;
  - **les murs bloquent** ;
  - la porte de l'auberge restaure PV et Mana ;
  - **on entre au village par le pont** et on rejoint la place.
- Phase 2 : 10 tests sur 10.
- Captures en rendu réel : place et bâtiments, forge, auberge, entrée par le pont. Journal : porte de l'auberge atteinte, pont traversé jusqu'à z = 57,7.

## Limites
- Bâtiments en formes simples, toits approximatifs ; pas d'intérieurs.
