# Vélorne Godot — Rapport final des phases P6 à P12

Date : 02/12/2026. Rédigé par Claude. Rien n'a été fusionné dans `main`. Aucun force push, aucun fichier supprimé. `jeu3d.html`, `js3d/*` et `assets/demo/v4/*` ont seulement été lus.

## Par phase

| Phase | Branche | Commit | Ce qui est fait |
|---|---|---|---|
| Garrik (décision du créateur) | `godot/p6-regions` | [8fa715d](https://github.com/testewaberk13-dot/velorne/tree/8fa715d) | Chef de Q-CRIM-03 renommé Garrik Bras-d'Enclume |
| P6 + P11-M | `godot/p6-regions` | [7d98872](https://github.com/testewaberk13-dot/velorne/tree/7d98872) | 20 régions de jeu3d exportées, monde continu ; Marais : marée, terrains, île, barque, planche, 4 quêtes |
| P7 | `godot/p7-combat` | [c7e175e](https://github.com/testewaberk13-dot/velorne/tree/c7e175e) | 39 familles lançables (Feu exact, autres par archétype), magie tirée équipée |
| P8 | `godot/p8-finitions` | [0900592](https://github.com/testewaberk13-dot/velorne/tree/0900592) | Renforcements, qualité des décors, mesures sans GPU ; Magic Spin Youtopia en attente |
| P9 | `godot/p9-armes-cachees` | [4e1c500](https://github.com/testewaberk13-dot/velorne/tree/4e1c500) | 7 armes cachées, exclusion des butins, accès par le monde, récupération |
| P10 | `godot/p10-mines` | [bee5d77](https://github.com/testewaberk13-dot/velorne/tree/bee5d77) | 3 mines à 3 niveaux, refuges, parois, filons, ascenseur, étais, éclairage |
| P11-O | `godot/p11-ocean` | [18f384a](https://github.com/testewaberk13-dot/velorne/tree/18f384a) | Surface, bateau, nage, plongée, air, 9 sites, ambiance ; effets des reliques |
| P12 | `godot/p12-alphas` | [35aecfc](https://github.com/testewaberk13-dot/velorne/tree/35aecfc) | 5 alphas (4 terrestres, 1 marin), meutes, ordres, aura, renforts |

## Tests

Suite GUT complète réellement exécutée sur le dernier commit : **359/359** (31 996 assertions, 832 s). Sortie : `P12_ALPHAS/sortie_gut_complete.txt`. 225 tests au départ de la Phase 1B, 306 à la fin de P5.

## Limites

- **Rien n'a été testé sur téléphone ni sur un vrai GPU.** Mesures en rendu logiciel (llvmpipe) : de 0,5 à 2,5 s par image, donc inutilisables pour juger la fluidité.
- Les compétences hors Feu sont des approximations par archétype, pas la traduction exacte de leur code JavaScript.
- Les PNJ des 20 régions ont une réplique générique ; leurs dialogues de jeu3d restent à porter.
- Les mines et les sites sous-marins sont faits de boîtes provisoires ; l'obscurité des mines est calculée mais pas encore rendue ; rayons de lumière et caustiques sous l'eau pas encore dessinés.
- Océan : navires de PNJ et quêtes marines (O-7) non faits. Alphas marins : seul le Roi des Récifs est placé.
- Les monstres et alphas gardent l'apparence provisoire de la Phase 1 ; les ordres de meute sont émis, mais les déplacements coordonnés restent simples.
- Trois commits ne fonctionnent qu'avec le suivant (fichiers partagés) : P9 avec P10, P11-O avec P12.

## Points qui demandent ton avis

1. **Magic Spin « style Youtopia »** (P8) : à spécifier avec toi, comme le dit le prompt (CHOIX 73).
2. **Noms des zones sûres marines** : « Port-Baleine », « Phare de la Vigie » et « Atoll des Navigateurs » sont attachés aux ports existants de jeu3d (Maelor, Port-Épave, Vess). Faut-il garder ces noms, ou créer ces lieux en plus (CHOIX 81) ?
3. **Lore proposé** : chefs des primes, quêtes du marais, textes des reliques et des armes cachées (CHOIX 54, 65, 74), et la décision 7 remplacée par P7 (CHOIX 69).

Tous les autres choix sont notés dans `CHOIX_A_VALIDER.md` (n° 59 à 89).
