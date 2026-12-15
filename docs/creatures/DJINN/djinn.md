# Djinn des sables

`djinn` · famille **DJINN** (Djinns) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Djinn des sables |
| Famille | DJINN — Djinns |
| Morphologie | humanoïde éthéré (hybride) |
| Biome d'origine | Oasis des Mirages |
| Rôle | lanceur de sorts à distance ; 620 PV, 64 dégâts, élément feu |
| Taille | 2,1 m |
| Poids estimé | — |
| Danger visuel | moyen |

**Silhouette et posture.** Djinn des sables de 2,1 m : buste sec et bronzé, le bas du corps est un tourbillon de sable. Sa main droite se transforme en lame de sable.

**Ce qui le distingue de sa famille :**

- Queue de sable
- Lame de sable
- Tatouages de sable qui bougent

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | peau bronze #9A6A3E |
| Couleur secondaire | sable doré #D8B06A |
| Zones ventrales | bronze clair #C08A58 |
| Extrémités | bronze sombre #5A3A22 |
| Yeux | or lumineux #FFD27A |
| Griffes | ongles dorés #D8A84A |
| Parties lumineuses | lignes de feu #FF9A3A |
| Marques, cicatrices, motifs | tatouages sable #E8C890 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | allongé vers l'arrière, crâne lisse |
| Yeux | sans pupille, entièrement lumineux |
| Mâchoire et dentition | fine, sourire figé |
| Cou et colonne | long et mince |
| Cage thoracique | svelte, côtes visibles sous la peau |
| Abdomen | se dissout en fumée à partir du nombril |
| Épaules | étroites |
| Bras et avant-bras | longs et fins |
| Mains et doigts | main droite qui forme une lame de sable |
| Appendices particuliers | queue en tourbillon de sable |

## 4. Matières

Peau bronze satinée (roughness 0,35), lignes gravées émissives (#FF9A3A), queue de sable en particules Niagara sur une chaîne de 6 os.

**Base de famille :** Peau satinée (roughness 0,35) avec émission dans des lignes gravées ; bas du corps : maillage dégradé en opacité vers une fumée gérée par Niagara.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (RUNE_gravée, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | sourire figé, yeux clos |
| Agressif | yeux qui s'allument |
| Attaque | bouche ouverte, sable qui s'en échappe |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,1 m |
| Longueur du corps | 0,7 m |
| Largeur épaules / torse | 0,8 m |
| Longueur des membres | 0,85 m |
| Taille de la tête | 0,28 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | queue en sable au lieu de fumée |
| Accessoires | bracelets |
| Motifs de texture | tatouages |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, incantation, lancer de lame de sable, dispersion (téléportation), recul, mort (s'éparpille en sable).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- *(source)* Bestiaire de l'arc 2 : « djinn 620 (lame de sable) ».

## Références à étudier

Miniatures persanes (silhouettes), danseurs (port de bras), simulations de fumée Blender (Mantaflow) pour la queue.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
