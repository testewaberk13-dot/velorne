# Ogre des glaces

`ogre_glace` · famille **OGRE** (Ogres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ogre des glaces |
| Famille | OGRE — Ogres |
| Morphologie | humanoïde massif |
| Biome d'origine | Pics de Givrenuit |
| Rôle | combattant au corps à corps ; 520 PV, 42 dégâts |
| Taille | 3,1 m |
| Poids estimé | 850 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Ogre des glaces des Pics de Givrenuit, 3,1 m : peau bleu pâle, fourrure blanche sur les épaules, massue de glace, givre dans la barbe.

**Ce qui le distingue de sa famille :**

- Massue de glace
- Fourrure
- Givre dans la barbe

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | peau bleu pâle #A8B8C8 |
| Couleur secondaire | fourrure #E8E8E0 |
| Yeux | bleu #6AB0E8 |
| Marques, cicatrices, motifs | givre #DFF0FF |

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

Peau bleu pâle (sub-surface), fourrure en cartes, massue de glace (transmission 0,5).

**Base de famille :** Peau épaisse, pores dilatés, taches, cicatrices ; matériaux d'équipement selon l'individu.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_pores_larges, CICATRICE, VERGETURE), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | souffle de buée |
| Agressif | rugissement |
| Attaque | balayage de massue |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,1 m |
| Longueur du corps | 1,34 m |
| Largeur épaules / torse | 1,76 m |
| Longueur des membres | 1,34 m |
| Taille de la tête | 0,41 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | +3 % |
| Géométrie | — |
| Accessoires | massue |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (souffle), marche lourde, frappe verticale, balayage horizontal, piétinement, recul, mort (chute arrière).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.`
- `- a3_brisecrete (ogre des glaces provisoire, choix achever/repousser). Dépendances : M1→M2/M3→M4→M5→M6. Transition : descente vers les marais, registre « Grisebrume ».`

## Références à étudier

Lutteurs de sumo, hommes forts, ogres des contes (Gustave Doré).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
