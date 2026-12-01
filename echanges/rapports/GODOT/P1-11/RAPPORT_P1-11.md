# P1-11 — Interface de combat HD

Statut : **programmé et testé** (GUT + captures en rendu réel). Pas encore vérifié sur un vrai téléphone.

## Livré (`scripts/phase1/hud_phase1.gd`, classe `HUDPhase1` qui étend le HUD minimal)
- **Barres** : PV, Mana, Endurance, Lévitation, Ultime ; **barre de boss** (P1-10).
- **10 sorts** avec un **voile de recharge** proportionnel au temps restant (et à la jauge pour l'ultime) ; sort choisi en évidence.
- **Barre des 7 armes** : arme courante en évidence ; nom et coup du combo au-dessus des sorts.
- **Réticule** (orange en visée) et cible verrouillée avec ses PV.
- **Mini-carte** vue de dessus, centrée sur le héros : direction de visée, ennemis (rouge), mannequins (beige), boss (violet).
- **Journal de combat** : coups donnés (cible, dégâts, élément, critique) et coups reçus (couleur du télégraphe, résultat). Journal d'actions et débogage conservés.
- **Écrans mobiles** : marges de la zone sûre (encoches) appliquées à toute l'interface ; commandes tactiles de P1-04.

## Preuves
- `tests/test_p1_11_hud.gd` (3 tests) : tous les éléments présents ; voile de recharge après un sort ; arme courante en évidence ; journal de combat alimenté.
- Toutes les suites : **190 sur 190**.
- Captures : `p1_11_hud_combat.png` (combat avec 3 sorts en recharge, lance équipée, mini-carte, journal) et `p1_11_tactile.png` (boutons tactiles affichés de force).

## Limites
- Icônes en texte (pas encore d'icônes dessinées) ; le style graphique final reste à faire avec la DA.
- Au centre de l'écran, les chiffres de dégâts se chevauchent quand plusieurs sorts touchent en même temps.
