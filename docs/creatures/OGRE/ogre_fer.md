# Ogre des forges

`ogre_fer` · famille **OGRE** (Ogres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ogre des forges |
| Famille | OGRE — Ogres |
| Morphologie | humanoïde massif |
| Biome d'origine | Monts de Fer |
| Rôle | combattant au corps à corps ; 1100 PV, 72 dégâts |
| Taille | 3 m |
| Poids estimé | 800 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Ogre des forges des Monts de Fer, 3 m : tablier de cuir, avant-bras brûlés, marteau de forge à deux mains. Plus musclé que gras.

**Ce qui le distingue de sa famille :**

- Tablier
- Marteau
- Brûlures

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | peau grise #8A8078 |
| Couleur secondaire | cuir #4A3020 |
| Yeux | brun #4A3426 |
| Marques, cicatrices, motifs | brûlures #A04A2A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | petit par rapport au corps, front bas |
| Yeux | petits et rapprochés |
| Mâchoire et dentition | lourde, sous-mâchoire saillante, défenses courtes |
| Cou et colonne | double menton, sans cou visible |
| Cage thoracique | torse large |
| Abdomen | ventre énorme et dur |
| Épaules | arrondies |
| Bras et avant-bras | très épais |
| Mains et doigts | larges, doigts boudinés |
| Cuisses | massives |
| Jambes | courtes |
| Pieds | plats et larges |

## 4. Matières

Peau grise brûlée par endroits, cuir épais, fer du marteau.

**Base de famille :** Peau épaisse, pores dilatés, taches, cicatrices ; matériaux d'équipement selon l'individu.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_pores_larges, CICATRICE, VERGETURE), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | souffle lourd |
| Agressif | lève le marteau |
| Attaque | frappe verticale |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3 m |
| Longueur du corps | 1,3 m |
| Largeur épaules / torse | 1,7 m |
| Longueur des membres | 1,3 m |
| Taille de la tête | 0,4 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | marteau |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (souffle), marche lourde, frappe verticale, balayage horizontal, piétinement, recul, mort (chute arrière).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** brigand 380, loup des plaines 420, harpie des cols 760, golem de fer 1 400 (élite), ogre des forges 1 100, géant des rocs 1 800, collecteur 6 200, boss Gorvak.`

## Références à étudier

Lutteurs de sumo, hommes forts, ogres des contes (Gustave Doré).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
