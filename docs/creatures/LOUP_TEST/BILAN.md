# Premier loup de Vélorne — bilan honnête

Monstre : **Loup des plaines** (`loup_dore`, famille BETE_LOUP). Fait le 15/12/2026 par Claude, entièrement par script, dans Blender 5.3 sans fenêtre.

**Statut : programmé et rendu dans Blender. Pas importé dans Unreal (Claude ne peut pas lancer l'éditeur). Pas au niveau d'un sculpteur professionnel : c'est une première version stylisée correcte, pas le standard final.**

## Ce qui a été livré

| Livrable demandé | Fait | Fichier |
|---|---|---|
| Sculpture haute définition | oui, 648 000 faces | `loup_HP.blend` (sur le PC, 22 Mo ; régénérable par `scripts/sdf.py` + `build_hp.py`) |
| Modèle optimisé | oui, 15 606 triangles, quads propres (QuadriFlow) | `SK_BETE_LOUP_loup_dore.fbx` |
| Textures PBR | oui, 2048 px : Base Color, Normal, ORM (AO / rugosité / métal) | `T_loup_dore_BC/N/ORM.png` |
| Normal map issue du haut-poly | oui, cuite haut-poly → bas-poly | `T_loup_dore_N.png` |
| Squelette | oui, 35 os (34 de la fiche famille + racine), 4 influences max par sommet, 0 sommet sans poids | dans chaque FBX, `loup_dore_RIG.blend` |
| Animation de repos | oui, 90 images (3 s) : respiration, tête, oreille, queue | `A_loup_dore_idle.fbx` |
| Animation de marche | oui, 28 images, pattes en IK (appui au sol, pas de glissement), cuite | `A_loup_dore_marche.fbx` |
| Animation de course | oui, 16 images, galop rotatif simplifié | `A_loup_dore_course.fbx` |
| Export FBX | oui ; relu dans Blender : 35 os, triangles et animations corrects, taille 1,64 × 0,39 × 0,99 m | `Sources_3D/Creatures/loup_dore/` |
| LOD | oui : 9 000 / 3 500 / 900 triangles | `…_LOD1/2/3.fbx` |
| Test d'import dans Unreal | **non fait** : script d'import écrit (`Outils/importer_loup_dore.py`), non testé | — |
| Vues de contrôle | oui | `controle/` |

## Évaluation critère par critère

| Critère | Note honnête | Détail |
|---|---|---|
| Silhouette | correcte | Se lit comme un canidé de loin, de face, de profil et de dos. Mais la tête est trop longue et étroite : on pense plus à un chacal ou un renard qu'à un loup. |
| Anatomie | moyenne | Volumes principaux justes (cage en carène, ventre levretté, omoplates, jarrets, coudes). Les muscles des cuisses et des épaules sont trop lisses ; le cou est un peu fin pour un loup. |
| Niveau de détail | moyen | Fourrure sculptée en mèches orientées, cuite en normal map. À la loupe, elle ressemble à des coups de pinceau plus qu'à des poils. Pas de cartes de poils (hair cards) : la silhouette reste lisse. |
| Textures | correctes | Palette de la fiche respectée (selle noire, masque clair, ventre crème, bout de queue noir, truffe). Transitions parfois trop géométriques (bandes nettes sur les pattes). |
| Topologie | correcte mais générique | Quads réguliers, aucun trou, aucun sommet sans poids. **Pas de boucles dédiées** autour des yeux, de la gueule et des articulations : la gueule ne peut pas s'ouvrir proprement. |
| Déformation du squelette | correcte | Marche sans cassure visible aux coudes et aux jarrets. Les plis de l'aine et des aisselles n'ont pas été retouchés à la main. |
| Fluidité des animations | moyenne | La marche a un vrai appui au sol (IK) et un balancement. La course n'a pas de phase de suspension ni d'étirement assez fort de la colonne. Pas de transitions (départ, arrêt, virage). |
| Performances | bonnes | 15,6 k triangles en LOD0, une texture 2048 × 3, deux matériaux : compatible avec l'Intel HD 520 en LOD1/LOD2. |
| Compatibilité Unreal | probable, non vérifiée | Réglages d'export conformes à `STANDARD_PRODUCTION_3D.md` ; relecture FBX propre dans Blender. Seul un import réel le confirmera. |

## Défauts à corriger avant de généraliser aux 24 familles

1. **Tête** : élargir le crâne, raccourcir le museau de 2 cm, épaissir les joues (collerette).
2. **Yeux** : bien placés, mais la pupille ne regarde pas vers l'avant ; ajouter des paupières sculptées.
3. **Fourrure** : ajouter 2 000 à 3 000 cartes de poils sur la collerette, la queue, la nuque et le dos (environ 6 000 triangles) pour casser la silhouette.
4. **Topologie** : boucles autour des yeux et de la gueule, pour animer la morsure (os `jaw` déjà présent).
5. **Course** : phase de suspension, colonne qui se ramasse et s'étire.
6. **Retouche des poids** aux aisselles et à l'aine.
7. **Hauteur au garrot** : environ 0,85 m (estimé d’après le squelette) contre 0,92 m dans la fiche, à remonter.

## Ce que ce test apprend sur la méthode

- Le **blockout par champ de distance** (volumes anatomiques fusionnés en douceur) donne de bien meilleures formes que les essais précédents, et se corrige vite à partir des mesures des fiches.
- La **chaîne complète** (haut-poly, bas-poly, cuisson, textures, rig, animation, LOD, FBX) fonctionne entièrement par script dans l'espace de travail de Claude, en moins de 5 minutes de calcul par créature. Elle est réutilisable pour les 24 familles.
- La **limite** est la finesse artistique : visages, muscles et fourrure fine demandent la tablette d'un sculpteur, ou beaucoup d'itérations avec les retours du créateur.

## Pour l'essayer dans Unreal

1. Ouvrir le projet dans l'éditeur.
2. Lancer `Outils/importer_loup_dore.py` (Fichier > Exécuter un script Python), ou importer les FBX à la main dans `/Game/Creatures/BETE_LOUP/loup_dore` (Skeletal Mesh, « Import Normals and Tangents »).
3. Brancher les textures sur le matériau : BC → Base Color, N → Normal, ORM : R = AO, G = rugosité, B = métal.
4. Dire « vérifie » et envoyer une capture : Claude corrige à partir de ce qui s'affiche.
