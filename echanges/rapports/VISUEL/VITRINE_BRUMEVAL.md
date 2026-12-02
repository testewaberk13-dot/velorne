# Zone vitrine — forêt de Brumeval (02/12/2026)

Demande du créateur : une seule zone, aussi complète que possible, pour décider s'il continue. Scène autonome et non canonique : le jeu n'est pas modifié.

- **Scène :** `godot/scenes/vitrine/vitrine_brumeval.tscn`. Scripts dans `godot/scripts/vitrine/`, shader du sol dans `godot/shaders/vitrine/terrain.gdshader`.
- **Contenu :**
  - zone de 200 × 200 m avec relief et collisions ;
  - sol en matières ambientCG, forêt de plus de 300 arbres ;
  - rochers, bois mort, plantes et lanternes Poly Haven ;
  - sanctuaire en ruine, feu de camp, brume volumétrique et brume au sol, lucioles ;
  - héros jouable : marche, course, esquive, épée, caméra à la souris ou à la manette ;
  - garde Aldric (dialogue) ;
  - loup-garou animé (Grab3D) : poursuite, coup annoncé par un cercle rouge, esquive possible ;
  - dragon (Grab3D) qui ouvre les yeux puis s'envole ;
  - quête en 5 étapes, écran de fin.
- **Tests :** `test_v01_vitrine_brumeval`, 4/4 (construction, héros au sol et mobile, quête complète, esquive).
- **Version Windows :** export « Vitrine Windows » (`export_presets.cfg`), avec la scène vitrine comme scène principale (option `run/main_scene.vitrine`). Le fichier est hors du dépôt (`build/`).
- **Limites :**
  - le héros et Aldric sont faits de formes simples, faute de modèle humain réaliste sous licence libre ;
  - le dragon est statique : il plane sans battre des ailes ;
  - pas de sons ;
  - captures faites en rendu logiciel (sans carte graphique), donc plus grossières que sur un vrai PC.
