# Guerrier orc

`orc_warrior` · famille **ORC** (Orcs et nains maudits) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Guerrier orc |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Forêt de Brumeval |
| Rôle | combattant au corps à corps ; 80 PV, 15 dégâts |
| Taille | 2,05 m |
| Poids estimé | 140 kg |
| Danger visuel | faible |

**Silhouette et posture.** Guerrier orc de base, 2,05 m, penché en avant : hache à une main, bouclier rond cerclé de fer, peinture d'argile blanche en traits verticaux sur le torse.

**Ce qui le distingue de sa famille :**

- Défenses ivoire
- Peinture d'argile blanche en traits verticaux sur le torse
- Bouclier rond cerclé de fer

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert-gris #5E6A48 |
| Couleur secondaire | brun cuir #5A4028 |
| Zones ventrales | vert pâle #8A9A70 |
| Extrémités | vert sombre #33402A |
| Yeux | rouge orangé #D0502A |
| Griffes | ongles noirs #1A1612 |
| Cornes | défenses ivoire #E0D4B0 |
| Marques, cicatrices, motifs | peinture blanche d'argile #D8D0C0 |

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

Peau aux pores larges, cuir épais, fer martelé ébréché.

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | grogne, mâchoire en avant |
| Agressif | défenses découvertes, front plissé |
| Attaque | bouche grande ouverte, cri |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,05 m |
| Longueur du corps | 0,55 m |
| Largeur épaules / torse | 0,85 m |
| Longueur des membres | 0,9 m |
| Taille de la tête | 0,3 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | hache, bouclier |
| Motifs de texture | traits d'argile |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- *(source)* Arc 1 : embuscades « 2 gobelins + 1 guerrier orc ».
- `- **Acte II — La traque.** Piste par plusieurs zones de forêt (au moins 3 zones de rencontres différentes), suivi de traces (marques de pas, roues du convoi, sang) avec **embuscades** possibles (2 gobelins + 1 guerrier orc, en hauteur ou en lisière). Au premier tiers, **événement inattendu** : un lo`
- `- **Acte III — Le camp fortifié.** Camp (80,33), palissade, tours, archers, **zones de surveillance** (joueur repéré → alerte, renforts en 10–15 s), **pièges** (fosses à pieux, cordes piégées : visibles si le joueur observe), **ennemis plus forts** (guerriers orcs ×2, un **lieutenant** élite : « Bru`
- ` Guerrier orc  80  15  Frappe lourde (arc) `

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
