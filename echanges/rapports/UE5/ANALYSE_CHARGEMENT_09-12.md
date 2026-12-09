# Analyse des temps de chargement et du plantage GPU — 9 décembre 2026

Machine : ThinkPad, Intel HD 520 (128 Mo dédiés + 4 Go partagés, pilote 23.20.16.4849 du 27/10/2017), 8 Go de RAM, 2 cœurs. Source : journaux `Saved\Logs` (deux lancements du jeu) et journal d'import (09 h 17).

## 1. Chronologie mesurée (secondes depuis l'ouverture de l'éditeur)
| Événement | Lancement n° 1 (avant correctifs) | Lancement n° 2 (chargement progressif) |
|---|---|---|
| Éditeur prêt | 16,8 s | 36,3 s |
| Données lues (985 lignes, 134 quêtes) | 31,9 s | 74,9 s |
| Monde lu (22 régions) | 32,3 s | 75,4 s |
| Brumeval construite (32 517 objets) | 35,4 s (**3,1 s** d'un bloc) | 77,1 s (**1,7 s**) |
| Marais lancé | — | 80,5 s (3,4 s après Brumeval) |
| 1er « GPU en retard » | 38,1 s (**2,7 s** après Brumeval) | 81,0 s (**3,9 s** après Brumeval) |
| Plantage DXGI HUNG | 41,6 s | 85,5 s |

À chaque fois : 3 à 4,5 s entre l'apparition du monde et la perte du pilote graphique. Un seul « retard » de 0,5 s est affiché, puis le pilote est coupé par Windows.

## 2. Ce que le journal exclut
- **Ce n'est pas le nombre d'objets.** Au lancement n° 2, les objets étaient construits un groupe à la fois (au plus ~7 groupes à l'instant du retard) et le plantage est arrivé au même moment qu'au lancement n° 1 (tout d'un coup).
- **Ce n'est pas le poids des maillages.** 772 maillages « kits » = 16,6 Mo au total (le plus gros : 103 Ko), 7,6 s de construction cumulée à l'import ; textures de 4 à 100 Ko.
- **Ce n'est pas l'import** : 132 s en tout (814 maillages, 23,5 s de construction cumulée).

## 3. Éléments les plus lourds
- `Objets_brumeval` (village) : 1,9 Mo, ~70 matériaux, **2,32 s** de construction — le plus lourd de loin. Dessiné en entier tant qu'il est visible.
- 21 sols : ~1 Mo chacun, 0,56–0,85 s de construction ; `Sol_brumeval` 0,87 Mo.
- Brumeval : 347 types d'objets pour 32 517 instances (herbe `bru_kit_0` : 23 660). Marais : 32 420 objets.
- Matériau d'eau `M_Eau` : shader compilé au moment du chargement du marais (processeur à 2 cœurs).

## 4. Cause la plus probable (non mesurée)
Constante entre les deux lancements : le **niveau vide d'Unreal**. Il contient atmosphère, **nuages volumétriques**, brouillard et ciel dynamique, très coûteux pour une carte intégrée ; le délai 3–4 s correspond au premier rendu du monde. Correctif livré (CHOIX n° 171) : nuages détruits au démarrage, régions chargées une par une.
**Hypothèses restantes si ça plante encore** : (a) le village `Objets_brumeval` (maillage unique, ~70 matériaux) ; (b) l'atmosphère/le brouillard restants ; (c) le pilote Intel de 2017 (mise à jour conseillée).

## 5. Limites
Aucun temps GPU n'est mesuré : la carte Intel n'expose pas `stat gpu`. Les temps ci-dessus viennent des horodatages des journaux.
