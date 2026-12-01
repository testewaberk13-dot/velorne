# P1-12 — Sauvegarde de la Phase 1

Statut : **programmé et testé** (GUT + captures en rendu réel).

## Livré (`scripts/phase1/save_system.gd`)
- **Fichier** `user://velorne_phase1_save.json`, structure alignée sur `vel_td_save_v1` du jeu web :
  - **mêmes noms de champs** : `x`, `y` (en pixels du jeu web, 32 px = 1 m), `lvl`, `xp`, `gold`, `kills`, `hp`, `mp`, `ult`, `style`, `magic`, `spells` ;
  - **données propres à Godot** : `pos3` (position 3D exacte), caméra, sort choisi, endurance, réglages (sensibilité, qualité), date.
- **Sauvegardé** : position, PV, Mana, Endurance, niveau de test (1 + XP / 100), XP, or, victoires, arme équipée, sorts débloqués, réglages.
- **Continuer / Nouvelle partie** : menu au lancement s'il existe une sauvegarde. Le jeu est en pause jusqu'au choix ; « Nouvelle partie » efface la sauvegarde.
- **Sauvegarde automatique** toutes les 15 s et à la fermeture de la fenêtre.

## Preuves
- `tests/test_p1_12_sauvegarde.gd` (3 tests) :
  - **fermer la scène puis la rouvrir restaure l'état** (position, PV, Mana, Endurance, XP, or, victoires, arme, sort choisi, réglages) ;
  - champs du format web présents, x en pixels ;
  - « Nouvelle partie » efface la sauvegarde et relance le jeu.
- Toutes les suites : **193 sur 193**.
- Captures : menu Continuer / Nouvelle partie, partie chargée.

## Limites
- La sauvegarde de Godot est un **fichier séparé** : elle ne lit ni n'écrit le `localStorage` du jeu web (moteurs différents). La compatibilité porte sur la **structure** et les noms de champs ; une conversion directe pourra s'écrire plus tard si le créateur le demande.
- L'état des ennemis et du boss n'est pas sauvegardé (scène de test).
- Pas de sauvegarde automatique pendant les tests sans rendu, pour ne pas écrire de fichier.
