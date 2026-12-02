# P8 — Magic Spin, finitions, performances : rapport

Branche : `godot/p8-finitions`, créée depuis `godot/p7-combat`. Rien n'a été fusionné dans `main`.

| Élément | Statut |
|---|---|
| Magic Spin « style Youtopia » | **non fait** : le prompt V2 dit « à spécifier en P8 avec le créateur ». Le Magic Spin actuel (rituel, taux 5/25/35/25/10) reste inchangé (CHOIX 73) |
| Renforcements : bouclier −30 %, hâte +20 %, régénération | programmé, testé |
| Distance d'affichage des décors selon la qualité (80 / 140 / 220 m) | programmé, testé |
| Texte d'aide du HUD, chef Q-CRIM-01 renommé (homonyme de jeu3d) | programmé, testé |
| Mesures de performance | mesurées sur machine **sans GPU** (Mesa llvmpipe), voir ci-dessous |

## Mesures (rendu logiciel, sans GPU — ce n'est pas un téléphone ni un PC de jeu)

Voir `mesures_llvmpipe.txt`. Qualité « performance » : environ 520 ms par image sur la place de Brumeval, et environ 1 000 ms avec une ou deux régions voisines chargées. Qualité « standard » : environ 2 500 ms. Ces chiffres montrent seulement que le rendu logiciel est trop lent pour juger : il faut une mesure sur un vrai GPU et sur téléphone.

## Tests

Suite GUT complète réellement exécutée sur l'état P10 (qui contient P8 et P9) : **341/341**. Sortie : `sortie_gut_complete.txt`.

## Choix à valider

CHOIX 71 à 73.
