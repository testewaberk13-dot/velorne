# Grakhul, Chef de guerre orc

`boss_orc_chief` · famille **ORC** (Orcs et nains maudits) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Grakhul, Chef de guerre orc |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Forêt de Brumeval (48, 7), arc 1 |
| Rôle | boss ; 1100 PV, 22 dégâts |
| Taille | 3,4 m |
| Poids estimé | 400 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Chef de guerre orc de 3,4 m, cape de peau de loup, bouclier gravé d'un cercle brisé avec une fiole vide attachée.

**Ce qui le distingue de sa famille :**

- Bouclier au cercle brisé et fiole vide (source)
- Cape de loup
- Épaulière de crâne d'ours

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert sombre #3E4A2E |
| Couleur secondaire | rouge sang #7A1A14 |
| Yeux | rouge #E04A2A |
| Cornes | défenses ivoire #E8DCC0 |
| Marques, cicatrices, motifs | cercle brisé gravé #C8A050 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne rasé, crête de cheveux tressés |
| Yeux | petits, enfoncés |
| Mâchoire et dentition | large, 2 défenses inférieures de 6 cm |
| Cou et colonne | épais |
| Cage thoracique | large et profond |
| Abdomen | musclé |
| Épaules | épaulière de crâne d'ours |
| Bras et avant-bras | musclés, veines saillantes |
| Mains et doigts | larges, 5 doigts épais |
| Jambes | solides |
| Pieds | larges |

## 4. Matières

Peau épaisse cicatrisée, fourrure, fer, bois.

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | toise le héros, cape sur l'épaule |
| Agressif | cri de guerre, frappe le bouclier |
| Attaque | charge au bouclier |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,4 m |
| Longueur du corps | 0,91 m |
| Largeur épaules / torse | 1,41 m |
| Longueur des membres | 1,49 m |
| Taille de la tête | 0,5 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,65 |
| Géométrie | — |
| Accessoires | bouclier, hache, cape |
| Motifs de texture | cercle brisé |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Signature : charge au bouclier, cri qui rallie les gobelins.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sort de sa tente au milieu du camp |
| Effets visuels | Poussière, fumée de camp |
| Moment signature | Brise la fiole vide sur son bouclier |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « Sur son bouclier : cercle brisé gravé et fiole vide » (courage en bouteille).
- `Grakhul, chef de guerre orc, est localisé en (48,7). Sur son bouclier : cercle brisé gravé et fiole vide. Cette preuve indique qu'une personne lui avait donné du courage en bouteille ; elle ne permet pas, à elle seule, de révéler l'identité du donateur.`
- `**Adversaires :** gobelins, squelettes du cimetière, le souffle du cercle de la brume, Grakhul, chef de guerre orc.`
- `"name": "Grakhul, Chef de guerre orc",`

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
