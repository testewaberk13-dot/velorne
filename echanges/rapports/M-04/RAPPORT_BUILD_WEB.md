# VÉLORNE — RAPPORT CLAUDE — Build Web M-03 + M-04 avec commandes tactiles

Date : 30/11/2026. Commit séparé de M-04. Aucune validation finale du créateur n'est présumée.

## 1. Ce qui a été fait
- **Modèles d'export Web** Godot 4.3 installés dans l'environnement de Claude, hors dépôt (archive officielle, SHA-256 f5f10dbaf56a7908349e64b94ea8c2c93c2cc11fb1014c9565b68a2bb437b922). Variante utilisée : **sans threads**, qui fonctionne sans en-têtes serveur particuliers (COOP/COEP).
- **Menu d'accueil Web** (`scenes/web/web_menu.tscn`, `scripts/web/web_menu.gd`) : choix M-03 ou M-04, commandes tactiles activables ou désactivables, bouton « Menu » pour revenir. Les scènes M-03 et M-04 sont chargées telles quelles.
- **Commandes tactiles multitouch** (`scripts/web/touch_controls.gd`) :
  - joystick virtuel à gauche pour le déplacement ;
  - boutons à droite : Attaque, Invoquer, Choix, x10, Ennemi ;
  - on peut se déplacer et attaquer en même temps, avec deux doigts ;
  - les commandes passent par les mêmes touches qu'au clavier, donc aucun script de M-03 ou M-04 n'est modifié ;
  - « Recommencer » (M-04) reste accessible par le bouton en haut de l'écran.
- **`project.godot`** : ajouts limités à la version Web (surcharges `.web`) :
  - `run/main_scene.web` = menu Web. La scène principale de bureau reste M-02, donc rien ne change pour F6 et le lancement normal ;
  - `window/stretch/mode.web = canvas_items` et `aspect.web = keep`, pour que l'écran s'adapte au téléphone ou au Chromebook (bandes noires si le format diffère).
- **`export_presets.cfg`** : préréglage « Web » (exclut les tests, GUT, le modèle Python et les .md).
- **Build** : dossier `godot_web/` (index.html, index.js, index.wasm de 35 Mo, index.pck…). Empreintes dans `preuves/web/empreintes_build_web.txt`.
- **Tests GUT** : 8 nouveaux (`tests/test_web_touch.gd`) — joystick (droite, diagonale, relâchement, zone morte), zones des boutons, couverture des 5 actions demandées, bouton tactile qui invoque réellement dans l'arène, ouverture de M-03 et M-04 par le menu. **Total : 54/54 réussis** (`preuves/web/sortie_tests_gut_54.txt`).

## 2. Essais de la build dans Chrome (environnement de Claude)
Chrome for Testing 153 sans écran (WebGL via SwiftShader), fenêtre tactile simulée. Les touchers sont envoyés par le protocole de débogage de Chrome (`Input.dispatchTouchEvent`).

| Essai | Format | Résultat | Preuves |
|---|---|---|---|
| M-04 | 1152×648 (Chromebook) | Menu affiché ; M-04 ouvert au toucher ; 2 invocations (Invoquer, Choix, Invoquer) ; déplacement au joystick ; x10 ; nouvel ennemi. Aucune erreur de page ni de console. | preuves/web/chromebook_*.png |
| M-04 | 844×390 (téléphone en paysage) | Idem, et attaque du joueur au toucher pendant le maintien du joystick (« Le joueur frappe l'ennemi (83 PV restants) »). Aucune erreur. | preuves/web/telephone_*.png |
| M-03 | 844×390 (téléphone) | Menu → M-03 ; 2 invocations, attaque du joueur (« 78 PV restants »), x10, nouvel ennemi. Aucune erreur. | preuves/web/m03_telephone_*.png |

## 3. Limites
- **Rien n'a été essayé sur ton Chromebook ni sur ton téléphone réels** : seulement Chrome automatisé, avec un rendu logiciel et des touchers simulés.
- **Script d'essai** : avec le protocole de débogage de Chrome, la fin d'un toucher relâche tous les doigts. Le script ré-appuie donc le joystick à chaque frappe. Sur l'essai « Chromebook », le joueur a dépassé l'ennemi et aucune frappe n'a porté : c'est une limite du script, pas du jeu (la frappe a porté sur les deux essais « téléphone »).
- Taille : environ 35 Mo à télécharger au premier lancement (moteur Godot), puis mis en cache par le navigateur.
- Le lien githack sert les fichiers du dépôt. Je n'ai pas pu vérifier depuis mon environnement le chargement réel du fichier .wasm de 35 Mo par githack (accès bloqué depuis mon terminal) ; seule la page d'accueil a pu être vérifiée.
- Boutons tactiles par-dessus le bas de l'arène et le journal : lisibles mais superposés.
- Sur un écran tactile, les boutons du haut (« Recommencer », etc.) se touchent comme des boutons normaux.

## 4. Décisions
Aucune décision du créateur modifiée. C-09, D-001, D-008, le jeu web et `main` : non touchés.
