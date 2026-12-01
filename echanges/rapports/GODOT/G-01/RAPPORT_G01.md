# Rapport G-01 — Types de données Godot 4 (Resources)

Branche `godot/v2-donnees`. Statut : **programmé et testé** (tests automatiques Godot 4.3 sans écran). Pas encore validé par le créateur.

## Ce qui est fait
22 classes `Resource` dans `godot/scripts/data/`, alignées sur les champs réels de `jeu3d` gelé (commit `08c7b12`) :

- **Compétences** : `SkillData` (id, famille, emplacement C1…C9/C11/ULT, mana, recharge, type, gain/coût d'énergie, effets typés, 8 champs de texte du catalogue prêts pour G-03, commit source) et `FamilyData` (rareté 1…5 ; 10 compétences pour une famille historique, 11 pour une nouvelle).
- **Effets** : `EffectData` + 9 archétypes (projectile, zone, ligne/cône, ruée, renforcement, statut, invocation, transformation, chaîne). Les 11 éléments de dégâts sont exactement ceux du jeu web. Transformation ultime : 240 s par défaut (C-08). Invocation : champ `uses_slot` pour le gestionnaire M-01.
- **Magic Spin** : `SpinRules`, reprise exacte de `js/magic.js` : taux 5/25/35/25/10, garantie Épique ou mieux au 5ᵉ tirage, double magie 0,5 %. `is_canon()` signale toute modification des taux.
- **Ennemis** : `EnemyData`. **Quêtes** : `QuestData` (missions et quêtes secondaires, 10 parties narratives) et `QuestStepData` (8 types d'étapes du jeu web). Histoires et PNJ en `PROPOSITION` par défaut.
- **En plus** (pour la suite) : `ItemData`, `NpcData`, `RaceData` (5 races canon), `WeaponStyleData` (7 styles canon), `SynergyData`, `ZoneData`.

## Tests (réels, Godot 4.3 sans écran, GUT 9.4)
- Nouveau fichier `godot/tests/test_data_resources.gd` : 18 tests.
- Résultat : **100 tests sur 100 réussis** (18 nouveaux + les 82 existants, inchangés), 4 335 vérifications.
- Couvert : création de chaque classe ; validation (bonnes et mauvaises données) ; enregistrement puis relecture d'un `.tres` avec effets imbriqués ; 100 000 tirages du Spin (chaque rareté à ± 0,5 point du taux) ; garantie au 5ᵉ tirage ; jamais plus de 4 tirages de suite sans Épique sur 50 000 ; double magie à 0,5 % ± 0,06 sur 200 000 tirages.

## Limites
- Aucune donnée réelle chargée : les 402 compétences, 122 ennemis et 86 quêtes seront exportés en G-02.
- Les effets des compétences sont du code JavaScript dans `jeu3d` : ils seront traduits famille par famille (Feu en G-04). Le champ `has_code_effect` marque les fiches non encore traduites.
- Rien n'a été modifié dans `jeu-2d.html`, `js/` ni `jeu3d`.

## Suite proposée
G-02 : script d'export JSON depuis `jeu3d` gelé, puis conversion en fichiers `.tres`. J'attends ton feu vert.
