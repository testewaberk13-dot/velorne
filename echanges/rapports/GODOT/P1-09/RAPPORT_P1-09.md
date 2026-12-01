# P1-09 — Ennemis et IA de combat

Statut : **programmé et testé** (GUT + captures en rendu réel). Les comportements sont des paramètres de test.

## Livré (`scripts/phase1/enemy_ai.gd`)
- **EnemyAI** : machine à états patrouille → alerte → poursuite → attaque → repli / fuite / déséquilibre → mort → réapparition.
- **PatrolComponent** : 4 points autour du point d'apparition, pause d'1 s à chaque point.
- **AggroComponent** : détection à 9–12 m ; un ennemi touché poursuit ; abandon si le héros est à plus de 20 m de sa zone.
- **CombatAI** : profil d'attaque.
  - Les nombres viennent des fiches de jeu3d : dégâts, vitesse, portée, recharge, armé.
  - L'armé est allongé (× 1,6 à × 2) pour laisser la **fenêtre d'esquive** lisible.
- **5 ennemis de test** :

| Ennemi | Fiche jeu3d | Attaque | Télégraphe |
|---|---|---|---|
| Gobelin | `goblin_rogue` (42 PV) | coup de mêlée ; **fuit** sous 25 % de PV | jaune (parable), disque au sol |
| Loup | `wolf_brute` (66 PV) | **charge** de 0,4 s à 9 m/s | bleu (esquivable), couloir au sol |
| Squelette | variante de `skeleton_archer` | coup lourd de mêlée | rouge (non gardable) |
| Archer | `skeleton_archer` (36 PV) | **tir** à 9 m/s, **recule** si on s'approche à moins de 4 m | bleu, ligne de visée |
| Brute | `demon_brute` (170 PV) | **zone au sol** de 2 m sous le héros, × 1,4 dégâts | rouge, disque qui se remplit |

- **Lisibilité** :
  - barres de vie et état de l'IA au-dessus de chaque ennemi (après un coup reçu ou en cible verrouillée) ;
  - dégâts flottants, couleurs d'état ;
  - mort en rétrécissant, réapparition à son point de départ.
- **Collisions entre unités** : corps physiques + poussée douce de séparation.
- Le déséquilibre (P1-07) **interrompt** l'attaque en cours et retire le télégraphe.

## Preuves
- `tests/test_p1_09_ennemis.gd` (9 tests) :
  - 5 comportements distincts ; patrouille ;
  - détection, poursuite, télégraphe puis coup ;
  - **esquive pendant l'armé** ;
  - archer qui recule et tire ; gobelin qui fuit ;
  - déséquilibre qui interrompt ; mort et réapparition ; séparation.
- Toutes les suites : **181 sur 181**.
- Captures en rendu réel : un télégraphe par ennemi. Sur `p1_09_telegraphe_squelette.png`, les télégraphes rouge (squelette) et jaune (gobelin) sont visibles en même temps ; le journal donne les PV perdus par le héros.

## Limites et points à valider
- **PROPOSITION** : jeu3d n'a pas de squelette de mêlée. Le « Squelette guerrier (test) » est une variante du squelette archer au corps à corps, à valider ou à remplacer.
- Pas de ligne de vue : la détection se fait à la distance.
- Ennemis à formes provisoires, sans animation riggée ni son.
- Sur la capture de la Brute, la zone rouge n'est pas visible : le pilote téléporte le héros à chaque image. La zone est vérifiée par les tests de P1-07.
