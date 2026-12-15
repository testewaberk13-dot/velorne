# Mineur maudit

`mineur_maudit` · famille **ORC** (Orcs et nains maudits) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Mineur maudit |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Mines de Mithral |
| Rôle | combattant au corps à corps ; 3200 PV, 134 dégâts |
| Taille | 1,55 m |
| Poids estimé | 110 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Mineur maudit des Mines de Mithral : nain-orc trapu de 1,55 m, casque à lanterne, pioche ébréchée, cristaux de mithral qui poussent hors de ses épaules.

**Ce qui le distingue de sa famille :**

- Lanterne de casque
- Cristaux sur le dos
- Pioche ébréchée

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris pierre #6A6A6A |
| Couleur secondaire | bleu #4A6A9A |
| Yeux | bleu pâle #A0D8FF |
| Parties lumineuses | lanterne #FFD080 |
| Marques, cicatrices, motifs | cristaux #C8E0FF |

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
| Appendices particuliers | cristaux de mithral qui sortent des épaules |

## 4. Matières

Peau grise poussiéreuse, cristaux (transmission), lanterne émissive.

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | regard vide |
| Agressif | tête qui tremble |
| Attaque | coup de pioche |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,55 m |
| Longueur du corps | 0,42 m |
| Largeur épaules / torse | 0,64 m |
| Longueur des membres | 0,68 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig (proportions naines) |
| Proportions | −24 %, plus large |
| Géométrie | cristaux |
| Accessoires | casque, lanterne, pioche |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Spécifique : coup de pioche au sol.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
