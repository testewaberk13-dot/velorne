# P1-06 — Lévitation limitée

Statut : **programmé et testé** (GUT + captures en rendu réel). Toutes les valeurs sont des paramètres de test.

## Livré (`scripts/phase1/levitation_component.gd`)
- **États** : au sol → décollage (2 m en 0,45 s) → lévitation → descente planée → au sol.
- **Commandes** : V / croix haut / bouton tactile « Vol » pour décoller ou arrêter de voler ; Espace pour monter, X / croix bas pour descendre ; déplacement aérien à 5 m/s.
- **Endurance** : le vol consomme 15/s et il n'y a aucune régénération en vol. Quand la jauge est vide, la **descente planée** prend le relais (2 m/s, pas de chute libre), jusqu'à l'atterrissage.
- **Pas d'exploitation infinie** :
  - décollage **seulement depuis le sol** (ni en l'air, ni pendant un saut) ;
  - il faut au moins 25 % d'endurance ;
  - **plafond de 7 m** au-dessus du sol mesuré sous le héros ;
  - à l'atterrissage avec une jauge vide, il faut attendre la récupération (environ 2,5 s).
- **Zone interdite** (`ZoneSansVol`, volume rouge translucide dans la scène) : décollage refusé ; entrer en volant force la descente planée.
- **Hauteurs, obstacles, eau** :
  - la tour de 6 m se franchit en volant ; les murs et les plateformes bloquent le vol comme à pied ;
  - une **eau peu profonde** ralentit à pied (× 0,6) mais pas en vol.
- **Animations provisoires** : anneau lumineux sous le héros en vol, léger flottement, corps incliné vers l'avant en déplacement, écrasement à l'atterrissage.

## Preuves
- `tests/test_p1_06_levitation.gd` (6 tests) :
  - décollage, vol stationnaire, 15 d'endurance par seconde ;
  - montée, descente, plafond à 7 m ;
  - pas de décollage en l'air ni sous 25 % ;
  - jauge vide : descente planée à 2 m/s, atterrissage, attente avant de repartir ;
  - **franchissement de la tour puis retour au sol** ;
  - zone interdite.
- Toutes les suites : **152 sur 152**.
- Captures en rendu réel : décollage, **au-dessus de la tour** (y = 6,97 m), descente planée.

## Limites
- Les falaises naturelles ne sont pas modélisées (le terrain de test est plat, avec des blocs) : la règle du plafond relatif au sol s'y appliquera telle quelle.
- Les animations de vol sont des effets simples : pas de modèle riggé.
