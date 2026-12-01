# Rapport G-04 — Famille Feu traduite en GDScript (+ 49 fiches mises à jour)

Branche `godot/v2-donnees`. Statut : **programmé et testé** (mesures réelles dans jeu3d gelé + tests GUT sous Godot 4.3 sans écran). Pas encore validé par le créateur. Aucun rendu 3D dans ce lot : c'est la logique de combat.

## 1. Les 10 compétences Feu en GDScript
- **Noyau de combat** `godot/scripts/combat/` (logique pure, sans rendu, testable) :
  - `CombatWorld` : pas de simulation dans l'ordre du jeu web (actions différées, états des ennemis, sorts) ;
  - formules reprises du jeu web : `strikeEnemy`, `innateHit`, `damageEnemy`, brûlure, réactions élémentaires de `combos.js` ;
  - `CombatTarget`, `CombatCaster`, `SpellInstance` ;
  - `SkillCaster` : recharge, mana (`castInnate`), jauge d'ultime (`castGrimUlt`).
- **Famille Feu** `scripts/combat/families/fire_skills.gd` : les 10 sorts (Brasier initial, Danse des flammes, Lance ardente, Fournaise terrestre, Météore incandescent, Chaînes pyriques, Phénix incandescent, Fourreau solaire, Cœur du volcan, Soleil dévorant), avec les effets au coup d'arme (Fourreau, Volcan) et les flammes laissées à l'esquive (Volcan).
- **Rattachement aux fiches `.tres`** : chaque fiche Feu porte maintenant ses **effets typés**, en mètres et en secondes (projectile, zone, état, renforcement, transformation, invocation). Le code lit ses nombres dans la fiche ; `has_code_effect = false` pour les 10.
- Formule commune : dégâts = (14 + mag × k) × hasard (0,9–1,1) × critique × (1 − résistance), arrondis. Brûlure : 3 s, une touche toutes les 0,5 s de 3 + mag × 0,12.

| Sort | Mana / recharge | Portée et zone (code du jeu → mètres) | Multiplicateurs k |
|---|---|---|---|
| F1 Brasier initial | 14 / 3 s | boule 120 → 340 px/s, à tête chercheuse, 1,4 s ; explosion r 34 px (1,06 m) | 1,2 |
| F2 Danse des flammes | 22 / 8 s | r 58 px (1,81 m), 4 touches à 0,35 / 0,75 / 1,15 / 1,55 s, attire | 0,8 × 4 |
| F3 Lance ardente | 18 / 5 s | charge 0,22 s, 560 px/s, 290 px (9,06 m), traverse tout | 1,15 |
| F4 Fournaise terrestre | 28 / 12 s | r 44 → 60 px (1,38 → 1,88 m), 5,8 s, touche toutes les 0,5 s, ralentit 1,2 s | 0,4 |
| F5 Météore incandescent | 34 / 14 s | chute 0,95 s, r 64 px (2 m), étourdit 0,35 s ; 9 débris r 15 px | 2,4 ; 0,45 |
| F6 Chaînes pyriques | 24 / 11 s | 4 cibles à moins de 100 px (3,1 m), immobilise 2,9 s ; rupture r 26 px | 0,22 / 0,5 s ; 0,8 |
| F7 Phénix incandescent | 36 / 15 s | vol de 230 px (7,2 m) en 0,95 s, r 20 px ; explosion r 60 px | 1,25 ; 1,9 |
| F8 Fourreau solaire | 20 / 18 s | 9 s : chaque coup d'arme ajoute mag × 0,3 de feu + brûlure | 0,3 (brut) |
| F9 Cœur du volcan | 30 / 22 s | 7 s : atk × 1,25, mag × 1,2 ; au coup 40 % d'explosion r 30 px ; 4 foyers à l'esquive | 0,5 ; 0,3 (bruts) |
| F10 Soleil dévorant | ultime (jauge 100) | attire à 170 px pendant 1,75 s, touche r 120 px toutes les 0,45 s ; explosion r 150 px (4,7 m), étourdit 0,9 s | 0,3 ; 5,2 |

## 2. Vérification contre jeu3d (±5 % demandé)
- **Mesures réelles** (`tools/mesures_jeu3d/mesurer_feu.py` → `godot/data/mesures/feu_jeu3d.json`) :
  - jeu3d gelé ouvert dans Chrome, partie lancée, joueur dans une clairière sans obstacle ;
  - mannequins immobiles placés exprès de part et d'autre de chaque portée ;
  - sort lancé par le vrai chemin du jeu (coût et recharge réels), simulation pas à pas à 1/60 s, hasard fixé ;
  - 11 scénarios ; deux mesures successives donnent des résultats identiques.
- **Test GUT** `test_g04_feu.gd` : rejoue les 11 scénarios dans Godot et compare :
  - coût en mana, recharge et jauge d'ultime : identiques ;
  - mannequins touchés et non touchés : identiques, donc les portées sont reproduites (chaque limite est encadrée par un mannequin dedans et un dehors) ;
  - nombre de touches (sort et brûlure), reculs, brûlure, ralentissement, immobilisation et étourdissement : identiques ;
  - **dégâts : écart maximal 0,00 %** pour les 11 scénarios (tolérance du test : 5 %).
- La première comparaison a révélé une règle du jeu absente de la traduction : la réaction « Fonte » (feu sur un ennemi ralenti, × 1,3, une fois toutes les 1,5 s), qui sert à la Fournaise. Elle est ajoutée avec les 4 autres réactions élémentaires de `combos.js`.
- **121 tests sur 121 réussis**, aucune erreur ni avertissement.

## 3. Points de fidélité à connaître
- Comme le jeu web, les touches visent le centre du corps, 8 px au-dessus des pieds (`LEGACY_HURT_OFFSET_M` = 0,25 m). Ce décalage est gardé pour coller aux mesures ; il pourra être remis à 0 pour la 3D si tu le décides.
- Les débris du Météore retombent sur une ellipse aplatie (vitesse en profondeur × 0,6), comme dans le jeu web. C'est un effet de la perspective 2D, gardé lui aussi pour la fidélité.
- Ralenti, arrêts sur image, secousses, particules et lumières ne sont pas traduits : ils relèvent du rendu 3D.
- La visée automatique (choix de la cible) n'est pas traduite : les tests donnent au sort la même cible que celle choisie par le jeu.

## 4. Les 49 fiches mises à jour (arbitrage du 01/12, 13 h 03, D-024)
- `godot/data/catalogue/fiches_maj_proposition.json` : 49 fiches réécrites d'après les compétences actuelles du jeu (description, rôle, type) et l'apparence de chaque famille. Fonctionnement et direction visuelle, chacun préfixé **[PROPOSITION]**.
- Dans chaque `.tres` : statut `proposition_maj`. L'ancien nom du document reste dans `catalog_name` ; l'ancien texte et sa source sont dans `catalog_archive`.
- Bilan : 353 fiches conformes + 49 propositions mises à jour = 402.

## 5. Cadrage noté (D-024)
Priorité au monde, à l'exploration et au moteur de jeu de base en solo. Multijoueur et PvP plus tard.

## Limites
- Seule la famille Feu est traduite ; les autres familles refusent proprement le lancement (« famille non traduite »).
- Pas encore de scène 3D jouable avec ces sorts : le branchement sur le joueur, les ennemis et les effets visuels 3D reste à faire.
- `jeu-2d.html`, `js/`, `jeu3d` et les fichiers bruts n'ont pas été modifiés.
