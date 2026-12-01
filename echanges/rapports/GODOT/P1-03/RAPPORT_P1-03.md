# P1-03 — Scène de test du noyau

Statut : **programmé et testé** (GUT + captures en rendu réel). Pas encore joué par le créateur.

## Livré (dans `scenes/phase1/phase1_core.tscn`, préparée dès P1-01)
- **Terrain de 70 × 70 m** : sol, murs d'enceinte, deux murs de test, quatre rochers, une pente (12°), deux plateformes de 1 m et 2 m, une tour de 6 m (obstacle vertical pour la lévitation).
- **Ambiance** : soleil avec ombres, ciel procédural, brouillard léger, glow, tonemap filmique.
- **Acteurs** : héros provisoire stylisé (corps, tête, cheveux, cape, ceinture, arme), 3 mannequins, 3 ennemis simples, caméra orbitale derrière le héros.
- **HUD minimal** :
  - barres PV, Mana, **Endurance**, **Lévitation**, Ultime ;
  - sort choisi (nom et rôle), 10 sorts avec recharge ;
  - journal des actions ;
  - **journal de débogage** (images par seconde, état, position, sorts actifs, ennemis vivants).
- L'Endurance et la Lévitation sont affichées dès maintenant ; leurs règles arrivent en P1-05 et P1-06.

## Preuves
- `tests/test_p1_03_scene.gd` (4 tests) :
  - éléments de la scène (soleil, ombres, brouillard, collisions, ennemis) ;
  - le héros tient au sol et la caméra le suit ;
  - **il ne traverse pas le mur** : poussé 2 s vers le mur, il s'arrête avant ;
  - le HUD contient les 5 barres, le sort choisi et le débogage.
- Toutes les suites : **131 sur 131**.
- Captures en rendu OpenGL (`captures/`) : vue de départ, terrain, héros contre le mur (x = 9,25, mur à 9,6).

## Limites
- Le compteur affiche **4 images par seconde** sur les captures : c'est le rendu logiciel (llvmpipe) de la machine virtuelle, sans carte graphique. Ce chiffre ne représente pas la scène sur un vrai appareil ; la performance relève de P1-13.
- Éclairage encore trop clair (sol délavé) : à régler avec la DA en P1-13.
