# Rapport G-02 — Export des données brutes de jeu3d gelé

Branche `godot/v2-donnees`. Statut : **programmé et testé** (export et contrôles réellement exécutés, Chrome sans écran + Godot 4.3 sans écran). Pas encore validé par le créateur.

## Ce qui est fait
- **Outil d'export** `tools/export_jeu3d/export.py` :
  - extrait `jeu3d` au commit gelé `08c7b12` (`git archive`, le dépôt de travail n'est pas utilisé) ;
  - l'ouvre dans Chrome et lit les tables à l'écran titre, sans lancer de partie, donc sans donnée modifiée par le jeu ;
  - fonctions conservées sous forme de code source (`__fn__`), tableaux binaires en base64, ordre des clés préservé.
- **176 tables exportées** dans `godot/data/brut/` (4,5 Mo, JSON UTF-8), plus un `manifeste.json` (commit, empreintes SHA-256, nombres, fonctions par table) :

| Fichier | Contenu principal |
|---|---|
| `competences.json` | 402 compétences (39 familles), Magic Spin, éléments, 14 synergies, sorts secrets, transformations, fusions |
| `ennemis.json` | 122 ennemis, boss, butins, embuscades, 181 points d'apparition |
| `quetes.json` | 44 missions + 42 quêtes secondaires, 10 arcs, 72 lieux, saga, contrats, astuces |
| `objets.json` | 156 objets (REG), listes d'armes, d'armures, d'accessoires et de matériaux, recettes, boutique, 64 coffres |
| `pnj.json` | 96 PNJ placés, PNJ narratifs, maîtres, compagnons, montures, factions, réputation |
| `zones.json` | 26 zones, 21 régions, zones sûres, voyages, définitions des décors |
| `personnage.json` | 5 races, 7 styles, techniques, passifs, maîtrises, options du créateur de personnage |
| `audio.json` | sons et musiques (définitions et code de synthèse) |
| `monde.json` | grille 288 × 504 cases (calques, collisions, régions) et 7 839 décors placés |

- **Couverture contrôlée automatiquement** : chaque table globale du jeu est soit exportée, soit classée « non exportée » avec sa raison (rendu 2D, interface, état d'exécution, doublon). Une table oubliée bloque l'export.

## Vérification d'intégrité (`tools/export_jeu3d/verifier.py`)
- **Empreintes** : les 9 fichiers correspondent au manifeste.
- **Aller-retour** : dans une page `jeu3d` neuve (monde régénéré), les 176 tables relues sont identiques aux tables vivantes du jeu (valeurs, ordre des clés, code des fonctions, octets).
- **Reproductible** : deux exports successifs donnent des fichiers identiques octet pour octet.
- **Cohérence** : 231 contrôles réussis, 0 échec. Exemples :
  - 402 compétences, toutes avec leur code ;
  - une ultime par famille ;
  - taux du Spin 5/25/35/25/10 ;
  - ennemis, lieux et PNJ cités par les quêtes bien existants ;
  - armes avec un style canon ;
  - zones et PNJ à l'intérieur du monde.
- **Godot** : nouveau test `test_raw_export.gd`. Godot lit les 9 fichiers, retrouve les nombres attendus et les accents sont intacts. **106 tests sur 106 réussis** (82 anciens + 18 de G-01 + 6 nouveaux).

## Corrections de G-01 trouvées grâce à l'export
- `ItemData.KINDS` : les vraies catégories du jeu sont weapon, armor, accessory, material, consumable, grimoire, relic, relicraw, quest, lore, upgrade. La liste de G-01 confondait catégorie et emplacement.
- `SpinRules.spin` : comme dans `js/magic.js`, la seconde magie (double) a sa propre rareté, et le compteur revient à 0 si l'une des deux magies est Épique ou mieux. Un test a été ajouté.

## Points du jeu d'origine à arbitrer (données conservées telles quelles)
1. Deux boss résistent à des éléments absents des 11 éléments du jeu : `gardien_silence` (son) et `gardien_astral` (espace). Faut-il ajouter ces éléments ou rattacher ces résistances à un élément existant ?
2. Une étape « tuer 3 loups-garous » cite `werewolf` et `loup_garou`, qui n'ont pas de fiche ; seul `wolf_brute` existe. L'étape reste faisable.
3. L'identifiant de zone `village` est porté par deux rectangles différents.

## Limites
- Les effets restent du code JavaScript : leur traduction en effets typés se fera famille par famille (G-04 Feu).
- La conversion en fichiers `.tres` et le rattachement des textes du catalogue relèvent de G-03.
- `jeu-2d.html`, `js/` et `jeu3d` n'ont pas été modifiés.
