# Rapport G-03 — Resources Godot natives (.tres) et textes du catalogue

Branche `godot/v2-donnees`. Statut : **programmé et testé** (conversion et tests exécutés sous Godot 4.3 sans écran). Pas encore validé par le créateur.

## Ce qui est fait
- **Convertisseur** `godot/tools/convert_brut.gd`, écrit en GDScript et exécuté par Godot lui-même. Il lit `data/brut/*.json` (G-02) et écrit **954 fichiers `.tres`** dans `godot/data/res/` (4,1 Mo) :

| Dossier | Nombre |
|---|---|
| `competences/<famille>/` | 402 (1 fichier par compétence) |
| `familles/` | 39 (référencent leurs compétences, sans les recopier) |
| `ennemis/` | 122 |
| `quetes/missions/` et `quetes/secondaires/` | 44 + 42 |
| `objets/` | 156 |
| `pnj/` | 96 |
| `zones/` | 26 |
| `races/`, `styles/`, `synergies/`, `regles/magic_spin.tres` | 5, 7, 14, 1 |

- **Aucune perte** : chaque champ d'origine est soit converti en champ typé, soit gardé tel quel dans `extra`, y compris le code d'origine (conditions de quêtes, textes dynamiques). Le code d'effet de chaque compétence est dans `source_code`, prêt pour G-04.
- **Reproductible** : deux conversions successives donnent des fichiers identiques (les identifiants internes de Godot sont renumérotés de façon stable).
- **Histoires et PNJ** marqués PROPOSITION.

## Textes du catalogue
- Sources : copies exactes dans `docs/catalogue/` du catalogue des 270 compétences et du dossier des 12 nouvelles magies. Le parseur est `tools/export_jeu3d/catalogue.py` et le résultat intermédiaire `godot/data/catalogue/catalogue_competences.json`.
- **402 sur 402 compétences rattachées**, textes recopiés mot pour mot :
  - 270 historiques : les 11 rubriques (concept, mécanique, fonctionnement, visuel, animation, VFX, SFX, impact, environnement, améliorations, interactions) ;
  - 132 nouvelles : fonctionnement, et direction visuelle / animation.
- Familles : identité (27 historiques) ; rareté, mécanique signature, ressource et apparence 3D complète (12 nouvelles).
- Chaque fiche indique sa source (fichier, ligne) et un statut :
  - **353 « conforme »** : même nom dans le document et dans le jeu ; les 270 historiques le sont toutes ;
  - **49 « ecart_nom »** : nouvelles compétences renommées ou refondues lors de la refonte « attaques à distance » du 25/11 (D-005), par exemple `NM-orochi-02` « Balayage des cous sinueux » dans le document, « Crachat des huit gueules » dans le jeu. Le texte rattaché décrit la version du document ; le nom du document est conservé dans `catalog_name`.

## Arbitrages D-023 appliqués
1. **Éléments** : `son` et `espace` ajoutés à `EffectData.ELEMENTS`, qui en compte maintenant 13 ; les deux boss sont valides.
2. **Loups-garous** : l'étape vise `wolf_brute` ; les alias sont notés dans l'étape (`alias_appliques`) et dans `data/corrections.json`.
3. **Zones** : `village_brumeval` et `village_brumeval_est` (extension est du village, même nom affiché « Village de Brumeval ») ; l'identifiant d'origine est conservé dans `source_id`.

## Ajustements des types de G-01 (nécessaires à la conversion)
- `SkillData` : 3 rubriques de catalogue ajoutées (fonctionnement, VFX, impact), plus statut, nom et source du texte, `source_code` et `extra`.
- `FamilyData` : élément, catégorie, description, nom de l'ultime, textes de la famille, `extra`.
- `EnemyData` : or en intervalle (`gold_min`, `gold_max`, comme dans le jeu) et élément.
- `ItemData` : rareté numérique et prix.
- `QuestStepData` : liste de cibles (`targets`).
- `QuestData`, `ZoneData`, `SynergyData` : `extra`.
- Quêtes secondaires : niveau 0 = « non défini » (le jeu n'en donne pas).
- Style « arc » : angle de frappe 0 (le jeu n'en donne pas).

## Tests (réels, Godot 4.3 sans écran)
- Nouveau fichier `test_converted_resources.gd` (11 tests) :
  - les 954 ressources se chargent (285 ms au total) et toutes passent `validate()` sans erreur ;
  - nombres par type exacts ;
  - pour les 402 compétences : nom, mana, recharge, description et code identiques aux données brutes, aucun champ perdu ;
  - familles liées à leurs fichiers ;
  - textes rattachés (353 / 49) ;
  - ennemis, objets, quêtes et PNJ fidèles ;
  - D-023 vérifié ;
  - Magic Spin canon.
- **117 tests sur 117 réussis**, aucune erreur ni avertissement dans le journal de Godot.

## Limites
- Les effets restent à traduire depuis `source_code` : c'est G-04 (Feu).
- Les 49 textes en écart décrivent l'ancienne version des compétences : faut-il réécrire ces textes de conception d'après les compétences actuelles du jeu (à valider), ou les garder comme archive ? Décision du créateur.
- `jeu-2d.html`, `js/`, `jeu3d` et les fichiers bruts de G-02 n'ont pas été modifiés.
