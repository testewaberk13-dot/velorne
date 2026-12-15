# Bralok, roi des brigands

`boss_plaines` · famille **ORC** (Orcs et nains maudits) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Bralok, roi des brigands |
| Famille | ORC — Orcs et nains maudits |
| Morphologie | humanoïde costaud |
| Biome d'origine | Plaines d'Or (arc 8) |
| Rôle | boss ; 13225 PV, 78 dégâts |
| Taille | 3,3 m |
| Poids estimé | 380 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Roi des brigands : orc de 3,3 m couronné de paille, manteau rapiécé de bannières volées.

**Ce qui le distingue de sa famille :**

- Couronne de paille cachant une mini-couronne de métal fendue (source)
- Manteau de bannières volées
- Fléau d'armes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert brun #5A5A3A |
| Couleur secondaire | paille #D8C080 |
| Yeux | jaune #E8C030 |
| Marques, cicatrices, motifs | mini-couronne de métal fendue #A8A0A0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | couronne de paille tressée |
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

Paille, tissus volés de toutes couleurs, fer.

**Base de famille :** Peau verte-grise à brune selon l'individu, pores marqués, cicatrices nombreuses ; cuir, fer battu, os.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_orc_pores, CICATRICE_lame, MÉTAL_martelé, CUIR_épais), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | ricane sur sa charrette |
| Agressif | rage, couronne qui glisse |
| Attaque | fléau tournoyant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,3 m |
| Longueur du corps | 0,89 m |
| Largeur épaules / torse | 1,37 m |
| Longueur des membres | 1,45 m |
| Taille de la tête | 0,48 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,6 |
| Géométrie | — |
| Accessoires | couronne, manteau, fléau |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (grogne), marche, course, frappe lourde, combo 3 coups, cri de guerre, garde au bouclier, recul, mort.

**Propres à ce monstre :** Signature : fléau tournoyant.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sur une charrette de butin |
| Effets visuels | Pièces qui volent |
| Moment signature | La couronne de paille tombe et révèle la couronne fendue |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « couronne de paille cachant une mini-couronne de métal fendue ».
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** comptes de Samir, familles de Nahlia, relais d'Odo, contrat de Rhovan, tournoi d'Iséria (facultatif), carte falsifiée de Theryn, bête des herbes hautes (facultative), double saisie, boss Bralok (13 225 PV, couronne de paille cachant une mini-couronne de métal fendue), Q025, Q`
- `**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distan`
- ` Couronne fendue  Tombe sans nom, médaillon de Bérick (1) ; Bralok (8) ; Lumenor (9) ; fragment du tournoi (12) ; inventaire de la Citadelle (13) ; sanctuaire (16)  Arc 17 : une mémoire, pas un sceptre ; la fonction technique reste ouverte `

## Références à étudier

Anatomie de bodybuilder lourd, sangliers (défenses), costumes tribaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
