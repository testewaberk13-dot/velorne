# Rapport G-04b / P1-01 — Feu branché en 3D jouable

Branche `godot/v2-donnees`. Statut : **programmé et testé** : tests GUT, plus pilote dans la vraie scène avec rendu OpenGL sous Xvfb (écran virtuel). **Pas encore joué par le créateur** (F6 à faire). Durée réelle : ~20 min (13 h 23 → 13 h 41).

## Livré
- **Scène** `godot/scenes/phase1/phase1_core.tscn`, construite par `scripts/phase1/phase1_world.gd` :
  - sol, murs d'enceinte et murs de test (calque « murs » qui arrête les sorts), rochers, pente, plateformes, une tour (pour la lévitation à venir) ;
  - ciel, soleil avec ombres, brouillard léger.
- **Héros** `PlayerController3D` :
  - déplacement avec accélération, décélération et rotation ; sprint, saut, esquive (invulnérable 0,35 s, recharge 0,6 s) ;
  - garde, coup d'arme de base ;
  - 10 sorts : touches 1 à 0, ou E pour le sort choisi (molette / croix de la manette).
- **Caméra** `CameraController3D` : à l'épaule, souris ou stick droit, ressort anti-murs (le corps du héros est exclu), zoom progressif en visée (clic droit / L2).
- **Verrouillage** `TargetLockController` : Tab / clic molette / R3.
- **Entrées** `P1Input` : actions clavier, souris et manette créées au lancement ; `project.godot` n'est pas modifié.
- **Pont de combat** `P1CombatBridge` : relie le noyau de combat de G-04 (inchangé, 0,00 % d'écart avec jeu3d) à la 3D :
  - sol 3D (x, z) ↔ noyau ; murs lus par la physique ;
  - mana (régénération de test 4/s), ultime (+1,5 par touche comme le jeu web) ;
  - visée assistée comme `castInnate` : cible verrouillée, sinon ennemi dans un cône de 7,2 m, sinon 2,5 m devant.
- **Ennemis** `P1Enemy` : 3 mannequins fixes (5 000 PV) et 3 ennemis simples qui poursuivent, tirés des fiches `.tres` (Gelée verte, Gobelin, Loup corrompu) :
  - dégâts, recul, couleur selon l'état (brûlure orange, ralenti bleu, immobilisé rouge, étourdi jaune) ;
  - barre de vie, mort puis réapparition.
- **Effets visuels** `P1FireVfx` : un visuel par sort actif, calé sur la logique :
  - boule de feu, rubans tournants, lance, plaie de magma qui s'étend, météore qui tombe avec zone annoncée, débris, chaînes, phénix ailé, foyers d'esquive, soleil ;
  - explosions, braises, anneaux, traces calcinées, lumières, chiffres de dégâts, auras de Fourreau et de Volcan.
- **HUD minimal** `P1Hud` : PV, Mana, Ultime, 10 sorts avec recharge, cible, réticule, journal.

## Preuves
- **Tests GUT** `tests/test_p1_01_feu_3d.gd` (6 tests, scène réelle instanciée) :
  - les 10 sorts se lancent, touchent et brûlent en 3D ;
  - coût en mana exact, ultime consommé ;
  - ralentissement et immobilisation appliqués ;
  - un mur arrête la Lance ardente ;
  - verrouillage et visée ;
  - mort et réapparition.
- Résultat : **127 tests sur 127 réussis** (121 anciens + 6).
- **Pilote dans la scène réelle avec rendu OpenGL** (`godot/tools/pilote_p1_01.gd`), avec de vrais événements clavier :
  - Z/W fait avancer le héros de 3,05 m, Tab verrouille le mannequin ;
  - les touches 1 à 0 lancent les 10 sorts : chacun touche (détail dans `captures/journal_pilote_p1_01.txt`) ;
  - 13 captures dans `captures/` ;
  - **0 erreur Godot** hors audio (pas de carte son dans la machine de test).

## Limites
- Les tests GUT tournent sans rendu (`--headless`) ; dans ce mode, Godot 4.3 écrit « Parameter "m" is null » pour chaque maillage 3D créé ou supprimé. C'est un défaut du rendu factice de Godot : la même scène avec le vrai rendu OpenGL n'en produit aucune. Les étiquettes 3D et les particules ne sont pas créées dans ce mode.
- Le héros et les ennemis sont des modèles provisoires (formes simples, style stylisé) ; il n'y a ni animation riggée ni son.
- Les ennemis simples poursuivent mais n'attaquent pas encore (P1-09).
- Le pilote ne vérifie pas les 10 sorts au chiffre près. Le mana affiché dans son journal inclut la régénération ; le coût exact est vérifié par les tests GUT.
- Rien n'a été testé sur un appareil réel. `jeu3d`, les fichiers bruts et les prototypes M-01 à M-05 ne sont pas modifiés.
