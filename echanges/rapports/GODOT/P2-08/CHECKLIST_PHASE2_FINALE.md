# Checklist finale de la Phase 2 — Brumeval jouable (Godot 4.3)

Légende : ✅ testé ici (GUT et/ou pilote en rendu OpenGL réel) · 🟡 partiel / PROPOSITION · ⬜ à faire par le créateur.
Scène : `godot/scenes/phase2/brumeval.tscn` (dans l'éditeur : ouvrir la scène, F6). Branche `godot/phase2-brumeval`.

| # | Point | État | Preuve |
|---|---|---|---|
| 1 | Phase 1 fusionnée dans main (`--no-ff`) | ✅ | `129fb76`, rapport P2-01 |
| 2 | Terrain de Brumeval issu de jeu3d (grille, eau, chemins, collines, décors, 261 éléments) | ✅ (ruisseau et pont = PROPOSITION) | `test_p2_02` (6), captures P2-02 |
| 3 | Village : place, forge, 2 maisons, auberge (PROPOSITION), collisions, portes, points d'intérêt | ✅ | `test_p2_03` (4), captures P2-03 |
| 4 | PNJ d'introduction : Théobald, Orvael, Kaelen + Borin, Maëlle, Isolde, Garde Aldric ; parler (G / Entrée / bouton), lire, accepter | ✅ | `test_p2_04` (6), captures P2-04 |
| 5 | Dialogues repris mot pour mot de jeu3d | ✅ (Borin et Maëlle : répliques PROPOSITION) | `p2_dialogues.gd`, tests de texte exact |
| 6 | Quête d'intro : Théobald → Orvael → Magic Spin → Kaelen → 3 mannequins → Kaelen ; objectifs, repères, journal (J), récompense de test | ✅ | `test_p2_05` (4), pilote final |
| 7 | Magic Spin réel, taux 5/25/35/25/10 inchangés | ✅ | `SpinRules.is_canon()`, test_p2_05 |
| 8 | Garde : sortie du village bloquée sans formation | ✅ | test_p2_05, pilote final |
| 9 | Ennemis autour du village : 13 points de jeu3d, 24 monstres, patrouille, détection, poursuite, attaque, mort, barres de vie, dégâts flottants, réapparition, zone sûre | ✅ | `test_p2_06` (5), captures P2-06 |
| 10 | Sauvegarde et reprise : position, PV, Mana, Endurance, niveau, arme, sorts, magie, quête, réglages ; Continuer / Nouvelle partie ; vel_td_save_v1 | ✅ | `test_p2_07` (5), captures P2-07 |
| 11 | Partie complète en rendu réel, avec de vrais événements d'entrée | ✅ **15/15** | `sortie_pilote_final.txt`, `captures/` |
| 12 | Aucune erreur Godot pendant le pilote (hors audio et V-Sync de la machine de test) | ✅ | `sortie_pilote_final.txt` |
| 13 | jeu3d.html, jeu-2d.html, js/, fichiers bruts de G-02, prototypes M-01 à M-05, project.godot intacts | ✅ | `git diff c9166f6..HEAD` vide sur ces chemins |
| 14 | Phase 1 non régressée (3 fichiers modifiés par **ajouts** : points d'extension, zone sûre facultative, sauvegarde extensible) | ✅ | 195 tests P1 verts |
| 15 | Toutes les suites GUT | ✅ **225 sur 225** | `sortie_gut_complete.txt` |
| 16 | IPS sur PC, Chromebook, téléphone ; manette réelle ; tactile réel | ⬜ | non disponible ici (rendu logiciel : 3 à 5 IPS, non représentatif) |
| 17 | **Le créateur joue Brumeval et valide la Phase 2** | ⬜ | en attente |

## Commandes ajoutées à la Phase 1
- **G** ou **Entrée** (bouton Sélection, bouton tactile « Parler ») : parler au PNJ proche.
- **1 à 4** (ou clic) : choisir une réponse ; Échap : fermer le dialogue.
- **J** : journal de quête.
