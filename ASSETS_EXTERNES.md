# Ressources externes (modèles, matériaux, effets) — installées le 02/12/2026

Listes fournies par le créateur. Script : `tools/assets/installer_assets.py` (chaque source est figée sur un commit). Crédits : `godot/assets/externes/LICENCES.md`. Index : `godot/assets/externes/CATALOGUE.json`.

## Dans le projet (`godot/assets/externes/`, importé et utilisable)
- **Matériaux réalistes (ambientCG, CC0) :** 40 matériaux PBR — roche, sol, herbe, bois, briques, pavés, métal, cuir, tissu, plâtre.
- **Nature et objets réalistes (Poly Haven, CC0) :** rochers, bois mort, plantes, lanterne, katana, estoc, un ciel HDRI.
- **Créatures Grab3D (CC0, assistées par IA) :** 35 créatures, dont des dragons (rouge, sombre, chinois, cristal, wyvern), hydre, phénix, griffon, gargouille, kraken, cerf-esprit, kitsune et dinosaures. Allégées pour Godot 4.3 (décompression Draco, simplification).
- **Créatures OpenGameArt (CC0, conversions GLB) :** une soixantaine d'animaux et de monstres, dont le dragon de Cethiel, loups, corbeau, chauve-souris, rats, crocodile, cobra, cerfs et chevaux.
- **CC0Tree (CC0) :** objets low-poly.
- **Effets visuels :** Brackeys VFX (CC0), greffons VFX Library et Magic Cast Lite (MIT), shaders GDQuest (MIT, code seulement).
- **Eau réaliste (MIT).**

## Réserve, non versionnée (`godot/assets/bibliotheque/`, retéléchargeable)
`python3 tools/assets/installer_assets.py --bibliotheque` télécharge la réserve. Godot ne l'importe pas (fichier `.gdignore`). On y pioche à la demande.
- **Tiddybub complet :** kits Kenney (château, ville fantasy, cimetière, donjon, grotte, nature…), HDRI, autres modèles Poly Haven.
- **Créatures Grab3D en version complète :** les 4 modèles animés (loup-garou, yéti, golem de pierre, zombie) et les modèles lourds.
- **KayKit Dungeon Remastered, Kenney 3D.**
- **Godot 4 Free VFX :** écrit pour Godot 4.4-4.6, incompatible avec Godot 4.3.

## Exclu (licence)
- **Fantasy-Free-Godot :** licence AGPL, qui imposerait de publier tout le jeu sous AGPL.
- **Game-Sound-Effects :** aucune licence.
- **Boss Loot :** licence prévue pour Foundry VTT.
- **Textures et modèles GDQuest :** licence non commerciale.

## Inaccessibles depuis l'environnement de Claude (à télécharger par le créateur, puis à déposer sur GitHub)
Quaternius, OpenGameArt (hors copies GitHub), Poly Haven et ambientCG (sites directs), itch.io (sons), Gobkit, SpritePilot, Meshy, anipixels.

## Points techniques
- **Godot 4.3** ne lit pas les modèles compressés en Draco ou quantifiés. Le script les convertit avec gltf-transform (`npm i @gltf-transform/cli`).
- **Fichiers retirés à la copie :** les `.import`, `.uid` et `project.godot` d'autres projets, qui faisaient planter Godot 4.3.
- **Mention à prévoir :** les créatures Grab3D sont assistées par IA. Steam demande de le déclarer.
