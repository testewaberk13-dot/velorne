# Rapport final — Phase 1 : noyau jouable de Vélorne (Godot 4.3)

Branche `godot/v2-donnees` (non fusionnée dans `main`). Durée : 13 h 23 → ~14 h 45, dans la limite de 3 h.
Statut global : **programmé et testé** (195 tests GUT, pilotes en rendu OpenGL réel avec captures). **Pas encore joué ni validé par le créateur ; aucun appareil réel testé.**

## Missions
| Mission | Commit | Résultat |
|---|---|---|
| P1-01 Feu en 3D jouable (G-04b) | `3fc7cff` | 10 sorts branchés sur le héros, effets 3D, ennemis, caméra, verrouillage |
| P1-02 Audit de départ | `0454f2f` | inventaire, prototypes intacts, risques (dont le jeu3d de cette branche, qui n'est pas la version gelée) |
| P1-03 Scène du noyau | `4fc5e31` | terrain, ambiance, HUD minimal, collisions |
| P1-04 Contrôleur | `6b760fb` | déplacement, sprint, saut, esquive, garde/parade, visée, tactile, manette |
| P1-05 Jauges | `c4fe42b` | PV, Mana, Endurance, états, pénurie |
| P1-06 Lévitation | `2480b73` | vol limité, plafond, descente planée, zone interdite |
| P1-07 Dégâts | `7ac088f` | télégraphes rouge/jaune/bleu, garde, parade, brise-garde, déséquilibre, arrêt sur image |
| P1-08 7 armes | `1758331` | données jeu3d, identités distinctes, iai, flèches, synergie Épée + Feu |
| P1-09 Ennemis et IA | `5b70403` | 5 ennemis, machine à états, attaques télégraphiées |
| P1-10 Boss de test | `02c59a2` | 3 phases, 5 attaques, non canon |
| P1-11 Interface | `1363687` | recharges, armes, mini-carte, journal de combat |
| P1-12 Sauvegarde | `ab43a82` | structure `vel_td_save_v1`, Continuer / Nouvelle partie |
| P1-13 Performance | `61d6d64` | 3 niveaux de qualité, mesures (rendu logiciel) |
| P1-14 Validation | ce commit | checklist, pilotes de non-régression, rapport |

## Validation finale (P1-14)
- **195 tests GUT sur 195** (82 prototypes + 54 données et Feu + 59 Phase 1).
- **Pilotes en rendu réel** :
  - les 10 sorts touchent ;
  - les 7 armes touchent à leur portée (l'arc par flèche en vol) ;
  - lévitation à 6,9 m au-dessus de la tour ;
  - les 5 ennemis attaquent avec télégraphe ;
  - le boss passe ses 3 phases avec ses 5 attaques ;
  - parade réussie ; héros arrêté par le mur ; menu de sauvegarde.
  - 48 captures dans `P1-14/captures/`, **0 erreur Godot** (hors audio, absent de la machine).
- Non-régression trouvée et corrigée pendant la validation : une sauvegarde automatique laissée par une session précédente affichait le menu Continuer / Nouvelle partie et mettait le jeu en pause. C'est le comportement voulu en jeu ; les pilotes partent maintenant d'une partie neuve.

## Simplifié, partiel ou à faire
- **Modèles et animations** : héros, ennemis et boss sont des formes provisoires du style stylisé, sans rig ni animation détaillée. Pas de sons.
- **Squelette de mêlée** : PROPOSITION (absent de jeu3d), variante du squelette archer.
- **Lourde** sans charge maintenue (charge fixe par style). Changement de cible verrouillée sans déverrouiller : non fait.
- **Boss** : les contrôles deviennent un ralentissement, alors que jeu3d applique une immobilisation réduite. Appliqué sur consigne, dans la couche 3D ; le noyau G-04 n'est pas modifié.
- **Sauvegarde** : fichier Godot séparé, même structure que `vel_td_save_v1`, sans lien direct avec le `localStorage` du jeu web.
- **Performance** : seulement en rendu logiciel. **IPS réels, Chromebook, téléphone et manette : à tester par le créateur.**
- **Tests sans rendu** : chaque maillage 3D fait écrire à Godot 4.3 « Parameter "m" is null » ; c'est un défaut du rendu factice de Godot, absent en rendu réel.
- Conflits C-01 à C-22 : toujours ouverts. Aucune fusion dans `main`.

## Demande de validation
Ouvrir `godot/` dans Godot 4.3, ouvrir `scenes/phase1/phase1_core.tscn` et appuyer sur **F6**. Les commandes sont dans `CHECKLIST_PHASE1_FINALE.md`. Le point 17 de la checklist (validation par le créateur) reste ouvert jusqu'à ce test.
