# Skald, géant des vents

`boss_hurlevents` · famille **ORC** (Orcs et nains maudits) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Skald, géant des vents |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Hurlevents |
| Rôle | boss ; 27600 PV, 118 dégâts |
| Taille | 4,1 m |
| Poids estimé | 700 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Géant des vents de 4,1 m, maigre et immense, cheveux et barbe qui flottent toujours, cornes de bélier, totem de plumes.

**Ce qui le distingue de sa famille :**

- Cheveux qui flottent
- Cornes de bélier
- Totem de plumes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris bleu #6A7A8A |
| Couleur secondaire | blanc #E8ECF0 |
| Yeux | blanc #F4F8FF |
| Cornes | corne #8A7A60 |
| Parties lumineuses | vent #CFE8FF |
| Marques, cicatrices, motifs | peintures bleues #3A5AA0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | front bas et large, arcades lourdes |
| Yeux | petits, enfoncés |
| Mâchoire et dentition | large, 2 défenses inférieures de 6 cm |
| Cou et colonne | épais |
| Cage thoracique | mince, côtes visibles |
| Abdomen | musclé |
| Épaules | larges et hautes |
| Bras et avant-bras | musclés, veines saillantes |
| Mains et doigts | larges, 5 doigts épais |
| Jambes | solides |
| Pieds | larges |
| Cornes | cornes de bélier enroulées |

## 4. Matières

Peau burinée grise (alpha PEAU_ride), laine et plumes du totem en cartes, cheveux et barbe en cartes longues animées par le vent, peintures bleues en Base Color.

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | yeux fermés, écoute le vent |
| Agressif | les yeux s'ouvrent, blancs |
| Attaque | souffle qui déforme l'air |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4,1 m |
| Longueur du corps | 1,1 m |
| Largeur épaules / torse | 1,7 m |
| Longueur des membres | 1,8 m |
| Taille de la tête | 0,6 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×2 |
| Géométrie | silhouette très mince |
| Accessoires | totem |
| Motifs de texture | peintures |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Signature : bourrasque qui pousse le héros, appel des loups des hurlevents et du géant des rocs.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sort de la tempête |
| Effets visuels | Vent, plumes |
| Moment signature | Bourrasque qui pousse le héros |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Q010 (Skald, 27 600 PV).
- `**Existant [ÉTABLI] :** conférence organisée par Édran, faction du contrôle, expédition disparue, trahison interne, Morwen et la borne du Voile, Vaelor (« Il m'a promis de me rendre mon nom… »), attaque sur le Pacte, vision des trois lumières de Selyne, Q050, Q010 (Skald), Q062.`
- `- q049 (8 ombres), q010 (Skald, 27 600 PV ; à relier à Hurlevents). **Dépendances :** M1→M2→M3→M4→M5→M6→M7. **Vérification :** Vaelor sans identité ✔ ; actes politiques sans cutscenes lourdes ✔.`
- `Distribution — Morwen, les Veilleurs du Voile, Vaelor, Skald, les représentants régionaux et le rival récurrent. Les rôles politiques précis restent des propositions.`
- `**Bestiaire :** ombre errante 1 400, chevalier déchu 1 700, loup des hurlevents 1 300, boss Vaelor (31 050 PV), Skald (27 600 PV).`

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
