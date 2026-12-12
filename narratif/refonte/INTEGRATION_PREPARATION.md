# Préparation de l'intégration (étape suivante) — rien n'est encore modifié dans les données de jeu

## 1. État
- Dossiers : `narratif/arcs/arc01_DOSSIER_RECONSTRUCTION_MISSIONS.md` + `narratif/refonte/arc02…arc17_refonte.md`, `00_CONVENTIONS_ET_INCOHERENCES.md`, `arc17_region_confins.md`, `boss_nyrathos_oracle.md`.
- Décisions du 12/12 intégrées. **Aucune donnée de jeu modifiée.**

## 2. Corrections de niveaux à appliquer à l'intégration
| Quête | Avant | Après |
|---|---|---|
| `q063` | 12 | 10 |
| `q024` | 56 | 48 (revisite, dispo après `arc12_termine`) |
| `q032` | 38 (dans arc 12) | 38, déplacée dans la chaîne arcs 8–10 |
| `a15_odran` | 78 | 60 |
| `a15_grand_dragon` | 78 | 62 |
| `q067`, `q068`, `q069` | 80, 82, 84 | 66, 70, 74 |
| `dr_varkharys` | 86 | 80 |
| `q070`, `q071` | 86, 88 | 82, 85 |
| `dr_neragor` | 89 | 88 |
| `q072` | 90 | 90 |

## 3. Nouveaux éléments à créer (dans `narratif/` et `fiches/`)
- Quêtes : `a17_breche`, `a17_confins`, `a17_escalier`, `a17_oracle` (optionnel), 3 « entraînements d'Odran » (arc 15), éventuel `a9_envol` v2 (déjà décrit).
- Table de zones : `confins` (192,504) 96×72 dans `zones.json` ; table de patterns inchangée (aucune créature nouvelle).
- `saga.json` : arc 17 régions = `corrompues`, `temple`, `confins`.
- Données de boss : déplacer l'apparition de `boss_corrompues` (Nyrathos) vers le Foyer (Confins) ; recalculer les PV de Nyrathos, Nérissa, Varkharys, Néragor, Oracle (méthode des conventions).
- Mécaniques : froid, marées, chaleur, courants, montures, mirages, alternance (cahier technique des conventions).

## 4. Dépendances à vérifier avant de toucher aux données
Chaîne principale : `arc01_termine → a2… → arc02_termine → … → arc16_termine → a17_… → saga_conclue`. Points sensibles : q058 → arc 17 (médaillon) ; q032 déplacée ; `a9_envol` → `mission_vol` (aerien.json) ; q024 revisite ; arc 15 (chaîne q062 → … → q072) ; Oracle (prérequis arc 15).

## 5. Étapes pour la compilation et les tests (quand l'intégration sera faite)
1. Allume le PC, ouvre l'app Claude desktop (pour que je pousse les fichiers en attente : ship39 + les nouveaux).
2. Lance `Outils\compiler_et_tester.bat`.
3. Dis « vérifie » : je lis `compilation.log`, `tests.log` et le log du jeu.
4. Après l'intégration des données narratives : `test_narratif` (parité avec la référence à adapter : les arcs auront de nouvelles quêtes) et les tests UE (comptes de quêtes/dialogues à mettre à jour).

## 6. Points bloquants
- Aucun bloquant technique pour les dossiers.
- **À valider :** déplacement de Nyrathos vers les Confins ; recalcul des PV (mesure du DPS au test) ; niveau de Skald.
- **Bridge PC déconnecté** : les fichiers en attente (ship39) ne sont pas encore sur ton PC.
