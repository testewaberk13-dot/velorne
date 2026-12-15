# Famille DRAGON — Dragons

**Morphologie :** quadrupède ailé (hexapode : 4 pattes + 2 ailes). **Monstres :** 4.

## Modèle de base

Dragon à 4 pattes et 2 ailes indépendantes, 3,2 m au garrot, 14 m du museau à la queue. Une base unique, mais chaque dragon a sa tête, ses cornes, ses ailes et sa queue propres.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,2 m |
| Longueur du corps | 14 m |
| Largeur épaules / torse | 2,6 m |
| Envergure | 18 m |
| Longueur de la queue | 6,5 m |
| Longueur des membres | 2,4 m |
| Taille de la tête | 1,4 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | long, arcades et pommettes très marquées |
| Yeux | fente verticale, paupière nictitante |
| Mâchoire et dentition | longue, deux rangées de dents irrégulières |
| Cou et colonne | long (7 vertèbres visibles), en S |
| Cage thoracique | profond, sternum en carène pour les muscles du vol |
| Abdomen | plaques ventrales transversales |
| Épaules | deux ceintures distinctes, masse énorme au départ des ailes |
| Bras et avant-bras | pattes avant puissantes |
| Mains et doigts | 4 doigts griffus |
| Bassin | large |
| Cuisses | musculeuses |
| Jambes | digitigrades |
| Pieds | 4 orteils, ergot arrière |
| Griffes | noires, 30 cm |
| Queue | longue, sert de contrepoids en vol |
| Ailes | membrane sur 4 doigts allongés, bord de fuite déchiqueté selon l'individu |
| Cornes | variables par individu |

## Squelette (rig)

- **Hiérarchie :** root > pelvis > spine_01..06 > chest > neck_01..07 > head > jaw + langue (2) ; chest > clavicle > upperarm > forearm > hand > 4 doigts ; chest > wing_root > wing_humerus > wing_radius > wing_metacarpe > 4 doigts d'aile (3 os chacun) + pouce griffu ; pelvis > thigh > calf > foot > 4 orteils ; tail_01..14. Environ 120 os.
- **Zones de déformation :** épaules (deux ceintures : pattes et ailes), base du cou, membranes, ventre, base de la queue
- **Parties rigides :** cornes, crêtes, griffes, plaques ventrales
- **Éléments secondaires :** crêtes dorsales, barbillons, membranes (shader de vent)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Écailles en 3 niveaux : grandes plaques dorsales sculptées, écailles moyennes en alpha, micro-écailles en normal map de détail. Ventre en plaques lisses. Membranes translucides (transmission 0,2).

- **Alphas :** ÉCAILLE_dragon_L/M/S, PLAQUE_ventrale, MEMBRANE_veines, CORNE_annelée
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 80000 · LOD1 40000 · LOD2 16000 · LOD3 4000. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (ÉCAILLE_dragon_L/M/S, PLAQUE_ventrale, MEMBRANE_veines, CORNE_annelée), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

idle, marche, course, envol, vol battu, vol plané, piqué, atterrissage, morsure, griffes, coup de queue, souffle (feu/eau/foudre), rugissement, recul, retrait (pas de mort : le dragon se retire, décision du créateur).

## Références

Crocodile du Nil (écailles, plaques), varan de Komodo (démarche), chauve-souris et ptérosaures (aile), aigle (atterrissage), cheval (masse des épaules).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Néragor, le Fléau des abysses](boss_neragor.md) | Archipel des Sirènes (33, 388) | 3 m | Photophores qui clignotent avant la plongée |
| [Tharz'ul, le Briseur des cieux](boss_tharzul.md) | Îles flottantes d'Aether (147, 384) | 3,2 m | Quatre ailes |
| [Varkharys, le Dévoreur de soleils](boss_varkharys.md) | Cratère de Cendrefeu (160, 95) | 3,6 m | Couronne de 9 cornes en soleil |
| [Dragon du seuil](dragon_seuil.md) | Seuil du Monde des Dragons (q072) | 2,6 m | Front en bélier gravé de runes |
