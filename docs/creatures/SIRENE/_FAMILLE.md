# Famille SIRENE — Sirènes

**Morphologie :** hybride aquatique (humanoïde à queue de poisson). **Monstres :** 3.

## Modèle de base

Buste humanoïde, queue de poisson de 2,2 m. Hauteur dressée hors de l'eau : 2,0 m. Se déplace en lévitation au-dessus de l'eau ou en ondulant.

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2 m |
| Longueur du corps | 3 m |
| Largeur épaules / torse | 0,5 m |
| Longueur de la queue | 2,2 m |
| Longueur des membres | 0,75 m |
| Taille de la tête | 0,25 m |

## Anatomie de base

| Partie | Description |
|---|---|
| Crâne et visage | visage fin, pommettes hautes |
| Yeux | grands, iris lumineux, troisième paupière |
| Mâchoire et dentition | fine, dents pointues derrière les lèvres |
| Cou et colonne | long, ouïes sur les côtés |
| Cage thoracique | buste fin, côtes discrètes |
| Abdomen | écailles qui montent jusqu'au nombril |
| Bras et avant-bras | longs, palmures entre les doigts |
| Mains et doigts | doigts longs palmés |
| Queue | musculeuse, écailles fines |
| Appendices particuliers | nageoires dorsale et caudale membraneuses |

## Squelette (rig)

- **Hiérarchie :** Haut humanoïde UE + queue tail_01..10 + nageoire caudale (4) + nageoires latérales (2) + cheveux (6 chaînes). 92 os.
- **Zones de déformation :** taille (passage peau/écailles), queue
- **Parties rigides :** couronne, bijoux
- **Éléments secondaires :** cheveux (chaînes dynamiques), nageoires (shader de vent)
- **Peau :** 4 influences maximum par sommet (limite conseillée pour le jeu), poids normalisés.

## Matières et textures

Peau nacrée humide (clearcoat 0,8, sub-surface), écailles en dégradé, nageoires translucides (transmission 0,35).

- **Alphas :** ÉCAILLE_poisson, NAGEOIRE_rayons, PEAU_nacre
- **Cartes PBR :** Base Color, Normal (cuite du haut-poly), ORM (AO, Roughness, Metallic dans un seul fichier), Emissive si besoin. 2048 px pour un monstre ordinaire, 4096 px pour un boss.
- **Variantes d'élément :** instances de matériau Unreal (teinte, émission, Fresnel) ; un changement de matériau seul ne suffit pas quand le monstre a une identité propre (voir les fiches).

## Budget polygonal (triangles)

LOD0 22000 · LOD1 11000 · LOD2 4500 · LOD3 1100. Haut-poly de sculpture : 2 à 8 millions de faces, jamais importé dans le jeu.

## Méthode de sculpture

1. **Blockout** : silhouette et proportions (squelette d'arêtes + modificateur Skin, ou sphères fusionnées), contrôlée de face, de profil et de trois quarts.
2. **Formes primaires** : volumes anatomiques principaux (voir le tableau d'anatomie), remaillage voxel à 1 cm.
3. **Formes secondaires** : muscles visibles, tendons, reliefs osseux, plis, plaques, griffes, cornes.
4. **Détails tertiaires** : alphas de la famille (ÉCAILLE_poisson, NAGEOIRE_rayons, PEAU_nacre), cicatrices, pores, rugosités, en suivant l'orientation des formes.
5. **Retopologie** : quads, boucles autour des articulations et de la bouche, au budget LOD0.
6. **UV, cuisson** normal/AO/courbure, **textures** PBR, **rig**, **animations**, **LOD**, **export FBX**.

## Animations partagées

flottement, déplacement ondulant, chant (incantation), vague, plongée, recul, mort (dissolution en écume).

## Références

Poissons de récif (dégradés), danseuses (port de bras), Waterhouse et peintres préraphaélites (silhouettes).

## Monstres de la famille

| Monstre | Biome | Taille | Ce qui le distingue |
|---|---|---|---|
| [Nérissa, reine des sirènes](boss_archipel.md) | Archipel des Sirènes (arc 7) | 4 m | Conque scellée de cire noire (source) |
| [Sirène de l'archipel](sirene.md) | Archipel des Sirènes | 2 m | Cheveux d'algues |
| [Sirène des brumes](sirene_brume.md) | Côte des Épaves, Marais | 2 m | Voile de brume |
