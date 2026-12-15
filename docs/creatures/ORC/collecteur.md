# Le Collecteur

`collecteur` · famille **ORC** (Orcs et nains maudits) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Le Collecteur |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Plaines d'Or (péage de fer) |
| Rôle | combattant au corps à corps ; 6200 PV, 74 dégâts |
| Taille | 2,56 m |
| Poids estimé | 220 kg |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Le Collecteur : orc de 2,6 m en longue cape noire, coffre de fer enchaîné sur le dos, registre de dettes à la ceinture, masse cloutée.

**Ce qui le distingue de sa famille :**

- Coffre de fer enchaîné sur le dos
- Défenses cerclées d'or
- Registre de dettes à la ceinture

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert gris #5A6448 |
| Couleur secondaire | noir #1A1A1E |
| Yeux | jaune #E8C83A |
| Cornes | défenses cerclées d'or #D8B050 |
| Marques, cicatrices, motifs | sceaux de cire rouge #A0201A |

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
| Bras et avant-bras | musclés, veines saillantes |
| Mains et doigts | larges, 5 doigts épais |
| Jambes | solides |
| Pieds | larges |

## 4. Matières

Cape de laine noire, fer noir du coffre (metallic 1, roughness 0,6) avec rivets polis, chaînes, cire rouge sur le registre, or des cercles de défenses.

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | compte des pièces |
| Agressif | cache le registre |
| Attaque | frappe à la masse |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,56 m |
| Longueur du corps | 0,69 m |
| Largeur épaules / torse | 1,06 m |
| Longueur des membres | 1,12 m |
| Taille de la tête | 0,37 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,25 |
| Géométrie | — |
| Accessoires | coffre, masse, registre |
| Motifs de texture | sceaux |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Spécifique : balayage avec la chaîne du coffre.

## Sources dans les textes du jeu

- *(source)* Q032, élite des Plaines d'Or (« le Collecteur »).
- `**Existant [ÉTABLI] :** comptes de Samir, familles de Nahlia, relais d'Odo, contrat de Rhovan, tournoi d'Iséria (facultatif), carte falsifiée de Theryn, bête des herbes hautes (facultative), double saisie, boss Bralok (13 225 PV, couronne de paille cachant une mini-couronne de métal fendue), Q025, Q`
- `- *II — Le péage de fer (236,262) :* **simple passage** (le Collecteur a été traité par q032, disponible depuis l'arc 8 ; s'il vit encore, il peut réapparaître comme élite de zone) [VALIDÉ 12/12].`
- `- **Fil commercial :** Q031 (route du sel) et Q032 (le Collecteur) jeu3d.`
- `2. Vaincre : Vaincre le Collecteur — 1 × collecteur (apparition collecteur)`

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
