# Braise vivante

`braise_vive` · famille **CHAUVE_SOURIS** (Chauves-souris) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Braise vivante |
| Famille | CHAUVE_SOURIS — Chauves-souris |
| Morphologie | volant (chiroptère) |
| Biome d'origine | Cratère de Cendrefeu et Cavernes de Lave (proposition) |
| Rôle | volant harceleur ; 2700 PV, 128 dégâts, élément feu |
| Taille | 0,35 m |
| Poids estimé | 1 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Créature volante faite uniquement de braise : un cœur de charbon de 30 cm avec deux ailes de flammes. Elle reprend la silhouette des chauves-souris, sans chair ni os.

**Ce qui le distingue de sa famille :**

- Aucune chair, seulement braise et flammes
- Change d'intensité quand elle va attaquer
- Plus petite de la famille

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | charbon #1E1612 |
| Couleur secondaire | rouge braise #A3260E |
| Extrémités | noir #0C0908 |
| Yeux | blanc-jaune #FFF2A8 |
| Parties lumineuses | flamme #FF8C1A |
| Marques, cicatrices, motifs | étincelles #FFD15A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | masse de braise sans traits sauf deux yeux |
| Yeux | petits, noirs et brillants |
| Mâchoire et dentition | petite gueule, canines en aiguilles |
| Cou et colonne | très court |
| Cage thoracique | charbon ardent |
| Abdomen | petit |
| Épaules | larges, muscles pectoraux énormes |
| Bras et avant-bras | humérus court, avant-bras long |
| Mains et doigts | 4 doigts allongés tenant la membrane, pouce libre griffu |
| Bassin | étroit |
| Jambes | grêles, tournées vers l'arrière |
| Pieds | 5 griffes crochues |
| Queue | courte, prise dans la membrane |
| Ailes | flammes en forme d'ailes (cartes animées, pas de membrane) |

## 4. Matières

Charbon (roughness 1) à émission animée par un bruit (pulse 1,5 s) ; ailes en cartes de flammes simulées dans Blender (Mantaflow) puis exportées en flipbook 8×8.

**Base de famille :** Corps en fourrure rase (cartes courtes) ; membrane : peau fine, transmission 0,25, veines peintes en Base Color et normal léger.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (MEMBRANE_veines, FUR_ras), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | lueur lente qui respire |
| Agressif | deux points blancs éblouissants s'ouvrent |
| Attaque | explosion de flammes devant elle |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,35 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,19 m |
| Envergure | 1,09 m |
| Longueur de la queue | 0,08 m |
| Longueur des membres | 0,16 m |
| Taille de la tête | 0,09 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig (os des ailes réutilisés pour les flammes) |
| Proportions | −20 % |
| Géométrie | maillage de corps remplacé par un charbon |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol plané, piqué, morsure en vol, repli suspendu, recul, chute-mort.

**Propres à ce monstre :** Partagées ; mort : s'éteint en fumée.

## Sources dans les textes du jeu

- *(source)* Aucune description existante : proposition entière.

## Références à étudier

Pteropus (roussette) pour l'aile, Desmodus pour la face, photos rasantes de membranes alaires.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
