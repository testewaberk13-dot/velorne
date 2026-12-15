# Orc de la forge

`orc_forge` · famille **ORC** (Orcs et nains maudits) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Orc de la forge |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Cratère de Cendrefeu |
| Rôle | combattant au corps à corps ; 640 PV, 54 dégâts |
| Taille | 2,1 m |
| Poids estimé | 155 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Orc de la forge de Cendrefeu : peau rougie par la chaleur, tablier de cuir brûlé, marteau dont la tête est encore rouge, avant-bras énormes.

**Ce qui le distingue de sa famille :**

- Tête de marteau encore rougie
- Tablier brûlé
- Défenses noircies par la suie

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert brun rougi #6A5A3A |
| Couleur secondaire | cuir brûlé #3A2418 |
| Yeux | orange #FF8A30 |
| Cornes | défenses noircies #6A5A4A |
| Marques, cicatrices, motifs | brûlures #A04A2A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | front bas et large, arcades lourdes |
| Yeux | petits, enfoncés |
| Mâchoire et dentition | large, 2 défenses inférieures de 6 cm |
| Cou et colonne | épais |
| Cage thoracique | large et profond |
| Abdomen | musclé |
| Épaules | larges et hautes |
| Bras et avant-bras | avant-bras énormes, brûlures |
| Mains et doigts | larges, 5 doigts épais |
| Jambes | solides |
| Pieds | larges |

## 4. Matières

Peau luisante de sueur (roughness 0,4), cuir brûlé, métal chaud (émission sur la tête du marteau).

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | souffle court |
| Agressif | grogne |
| Attaque | coup de marteau |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,1 m |
| Longueur du corps | 0,56 m |
| Largeur épaules / torse | 0,87 m |
| Longueur des membres | 0,92 m |
| Taille de la tête | 0,31 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | +2 % |
| Géométrie | avant-bras +10 % |
| Accessoires | marteau, pince, tablier |
| Motifs de texture | brûlures |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Spécifique : frappe au marteau (étincelles).

## Sources dans les textes du jeu

- `**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.`

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
