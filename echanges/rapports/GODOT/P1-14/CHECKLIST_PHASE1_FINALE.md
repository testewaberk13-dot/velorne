# Checklist finale de la Phase 1 — noyau jouable de Vélorne (Godot 4.3)

Légende : ✅ testé ici (GUT et/ou pilote en rendu OpenGL réel) · 🟡 partiel ou simplifié · ⬜ à faire par le créateur (appareil réel, jeu en main).
Scène : `godot/scenes/phase1/phase1_core.tscn`. Dans l'éditeur, ouvrir la scène et appuyer sur F6. Ici, elle a été lancée en ligne de commande, ce qui revient au même hors éditeur.

| # | Point | État | Preuve |
|---|---|---|---|
| 1 | La scène se lance, sans erreur Godot (hors audio de la machine de test) | ✅ | pilotes P1-14 : 0 erreur ; `P1-14/captures/sortie_godot_validation.txt` |
| 2 | Héros 3D stylisé contrôlable : marche, sprint, saut, esquive invulnérable, garde | ✅ (modèle provisoire) | `test_p1_04` (8 tests), captures P1-04 |
| 3 | Caméra à l'épaule, verrouillage (Tab / R3), visée (clic droit / L2) avec zoom, trajectoire, ralenti limité | ✅ | `test_p1_04`, `p1_04_visee_trajectoire.png` |
| 4 | Les 10 sorts de Feu en 3D : chacun touche et applique ses effets ; dégâts du noyau identiques à jeu3d (0,00 %) | ✅ | `test_g04_feu`, `test_p1_01` ; journal du pilote (10/10 touchent) |
| 5 | Les 7 armes, avec des rythmes, allonges, angles, combos et garde/esquive distincts | ✅ | `test_p1_08` (10 tests), 7 captures |
| 6 | Lévitation limitée : décollage, vol, plafond, descente planée, zone interdite, franchissement de la tour | ✅ | `test_p1_06` (6 tests), `p1_06_au_dessus_de_la_tour.png` |
| 7 | Jauges PV / Mana / Endurance, coûts, régénération, pénurie | ✅ | `test_p1_05` (7 tests) |
| 8 | Dégâts : garde, parade, esquive, brise-garde, télégraphes rouge / jaune / bleu, recul, déséquilibre, arrêt sur image | ✅ | `test_p1_07` (10 tests), captures P1-07 |
| 9 | 5 ennemis avec IA : patrouille, détection, poursuite, attaques télégraphiées, repli, fuite, mort, réapparition | ✅ (squelette de mêlée = PROPOSITION) | `test_p1_09` (9 tests), captures P1-09 |
| 10 | Boss de test non canon : 3 phases, 5 attaques, barre, faiblesse, pas d'immobilisation, pas de blocage | ✅ | `test_p1_10` (6 tests), captures P1-10 |
| 11 | HUD : barres, recharges, armes, réticule, mini-carte, journal de combat, zone sûre | ✅ (icônes en texte) | `test_p1_11`, `p1_11_hud_combat.png` |
| 12 | Sauvegarde : fermer puis rouvrir restaure l'état ; Continuer / Nouvelle partie | ✅ | `test_p1_12` (3 tests), captures P1-12 |
| 13 | Niveaux de qualité, mode performance mobile | ✅ | `test_p1_13`, `P1-13/mesures_perf.md` |
| 14 | IPS stables sur PC, Chromebook, téléphone ; manette réelle | ⬜ | non disponible ici (rendu logiciel llvmpipe : 6 à 18 IPS, non représentatif) |
| 15 | Prototypes M-01 à M-05, jeu3d, fichiers bruts de G-02 et `project.godot` intacts | ✅ | `git diff` vide depuis `9d0a389` / `064669d` |
| 16 | Toutes les suites GUT | ✅ **195 sur 195** | `P1-14/sortie_gut_complete.txt` |
| 17 | **Le créateur joue la scène et valide la Phase 1** | ⬜ | en attente |

## Commandes (clavier / manette)
- **Déplacement** : ZQSD ou WASD, souris pour la caméra (cliquer dans la fenêtre pour la capturer, Échap pour la libérer) ; sticks.
- **Mouvements** : Maj (L3) courir · Espace (A) sauter · Ctrl ou C (B) esquiver · F (LB) garder, appui juste avant le coup = parade.
- **Combat** : clic gauche (X) attaquer · R (Y) attaque lourde · T (RB) changer d'arme · clic droit (L2) viser · Tab (R3) verrouiller.
- **Sorts** : 1 à 0 lancer · E (RT) lancer le sort choisi · molette (croix gauche/droite) choisir · U remplir l'ultime (touche de test).
- **Lévitation** : V (croix haut) décoller ou arrêter · en vol, Espace monter et X (croix bas) descendre.
- **Réglages** : F3 changer la qualité graphique.
- **Repères** : mannequins devant le départ ; 5 ennemis au nord ; boss dans l'arène violette au sud-est ; tour de 6 m à l'est ; zone sans vol rouge au sud-ouest.
