# Durgrim, roi des mines

`boss_mines` · famille **ORC** (Orcs et nains maudits) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Durgrim, roi des mines |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Mines de Mithral |
| Rôle | boss ; 50600 PV, 160 dégâts |
| Taille | 3 m |
| Poids estimé | 600 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Roi des mines : nain-orc colossal (3,0 m), barbe de cristal, armure de mithral, deux pioches.

**Ce qui le distingue de sa famille :**

- Barbe de cristal
- Deux pioches
- Couronne-lanterne

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris #6A6A6A |
| Couleur secondaire | mithral #C8D2DE |
| Yeux | bleu #8AD0FF |
| Parties lumineuses | cristaux #BDE6FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | barbe de cristaux de mithral |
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

Armure de mithral poli (metallic 1, roughness 0,2), barbe de cristaux (transmission 0,6, émission bleue faible), peau grise poussiéreuse, lanterne-couronne émissive.

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | silencieux, cristaux éteints |
| Agressif | les cristaux de la barbe s'allument |
| Attaque | frappe double des pioches |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3 m |
| Longueur du corps | 0,8 m |
| Largeur épaules / torse | 1,24 m |
| Longueur des membres | 1,32 m |
| Taille de la tête | 0,44 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig nain |
| Proportions | ×1,5 |
| Géométrie | barbe de cristal |
| Accessoires | pioches, couronne-lanterne |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Signature : éboulement.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Descend par le puits sur une benne |
| Effets visuels | Éboulis |
| Moment signature | Éboulement des plafonds |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Aucune description : proposition.
- `"name": "Durgrim, roi des mines",`

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
