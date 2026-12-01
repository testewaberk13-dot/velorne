# P1-02 — Audit de départ de la Phase 1

Fait le 01/12 vers 13 h 45, après P1-01 (la consigne place P1-01 en premier). Aucun fichier fonctionnel modifié. Pas de captures : l'audit est textuel, et les captures de la scène sont dans `P1-01/captures/`.

## 1. Branches et commits
| Branche | Dernier commit | Rôle |
|---|---|---|
| `godot/v2-donnees` (actuelle) | `3fc7cff` P1-01 | données Godot (G-01 à G-04) et Phase 1 ; 16 commits d'avance sur `main` |
| `godot/m01-m02` | `9d0a389` | prototypes M-01 à M-05 et plan des données ; **non fusionnée** (D-014) |
| `sprint1/v2.1` | `08c7b12` | jeu3d **gelé**, source de vérité des données (D-018) |
| `main` | `26f9fe9` | rien n'y est fusionné sans validation du créateur |

## 2. Inventaire de `godot/`
- **Scènes (6)** : `m02/summon_demo`, `m03/m03_arena`, `m04/m04_arena`, `m05/m05_arena` (prototypes), `web/web_menu` (build Web), `phase1/phase1_core` (nouvelle).
- **Scripts (58)** :
  - `data/` : 12 types + 10 effets (G-01/G-03) ;
  - `combat/` : 6, dont la famille Feu (G-04) ;
  - `phase1/` : 10 (P1-01) ;
  - prototypes : `m02` 2, `m03` 4, `m04` 5, `m05` 4, `summon` 1, `web` 2 ;
  - outils : convertisseur, pilote P1-01.
- **Données** :
  - `data/brut` : 9 JSON, 4,5 Mo (G-02, inchangés depuis `064669d`) ;
  - `data/res` : **954 `.tres`**, 4,1 Mo, qui se chargent en ~270 ms (test G-03) ;
  - `data/catalogue` (textes du catalogue et 49 propositions), `data/mesures` (Feu), `data/corrections.json` (D-023).
- **Tests (11 fichiers, 127 tests)** : prototypes (82), données (18 + 6 + 11), Feu (4), Phase 1 (6) ; **127 sur 127 réussis**.
- **Rapports** : `echanges/rapports/GODOT/` contient l'état des lieux, G-01 à G-04 et P1-01.

## 3. Vérifications
- **Prototypes M-01 à M-05 intacts** : aucune modification de `scenes/m0*`, `scripts/m0*` ni `scripts/summon` depuis `9d0a389` (`git diff` vide).
- **Fichiers bruts de G-02 intacts** depuis leur commit.
- **jeu3d, jeu-2d, js/ non modifiés** par la Phase 1.
- `project.godot` : inchangé. La scène principale reste `m02/summon_demo` ; la Phase 1 se lance avec F6 sur `phase1_core.tscn`. Les entrées de la Phase 1 sont créées au lancement.

## 4. Dépendances
`phase1/*` → `combat/*` (CombatWorld, FireSkills, SkillCaster) → `data/*` (SkillData, EnemyData…) → `data/res/*.tres`, générés par `tools/convert_brut.gd` à partir de `data/brut` et `data/catalogue`. La Phase 1 ne dépend d'aucun prototype.

## 5. Doublons, fichiers anciens, risques
1. **Version de jeu3d dans cette branche** : le `jeu3d.html` de `godot/v2-donnees` n'est **pas** la version gelée (`08c7b12` est sur `sprint1/v2.1`). Les outils d'export et de mesure lisent bien `08c7b12` via `git archive`, mais ouvrir `jeu3d.html` depuis cette branche montrerait une version plus ancienne. Signalé ; rien n'est changé.
2. **Documents de l'époque M-01** dans `godot/` (README, MISSION_CLAUDE, HANDOFF_CLAUDE, INVENTAIRE…) : ils décrivent l'architecture 2D des prototypes, pas la Phase 1. À mettre à jour ou à archiver, sur décision du créateur.
3. **Anciennes démos à la racine** (`demo3d.html`, `demo3d-v1` à `v4`) et build Web `godot_web/` (M-03 à M-05) : conservés, non utilisés par la Phase 1.
4. **Rendu factice des tests** : Godot 4.3 sans rendu écrit « Parameter "m" is null » pour chaque maillage 3D. C'est un défaut de Godot, sans effet en rendu réel ; à garder en tête en lisant les journaux GUT.
5. **Dépôt public** (D-010, toujours ouverte) : il contient maintenant les catalogues de conception (`docs/catalogue/`).
6. **Conflits C-01 à C-22** : toujours ouverts, non arbitrés ici.
7. **Fusion** : `godot/v2-donnees` s'éloigne de `main` (16 commits). Fusion à décider par le créateur après le test F6.
