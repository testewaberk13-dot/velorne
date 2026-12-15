# Chauve-souris de mithral

`chauve_mithral` · famille **CHAUVE_SOURIS** (Chauves-souris) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chauve-souris de mithral |
| Famille | CHAUVE_SOURIS — Chauves-souris |
| Morphologie | volant (chiroptère) |
| Biome d'origine | Mines de Mithral |
| Rôle | volant harceleur ; 2600 PV, 128 dégâts |
| Taille | 0,45 m |
| Poids estimé | 4 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Chauve-souris des Mines de Mithral, argentée, dont les nervures des ailes sont devenues du métal à force de vivre près des filons. Elle tinte en volant.

**Ce qui le distingue de sa famille :**

- Nervures de mithral qui brillent dans le noir des mines
- Feuille nasale cristalline
- Reflets bleutés

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris argent #A8AEB6 |
| Couleur secondaire | bleu acier #5E6B7C |
| Zones ventrales | gris perle #C8CDD3 |
| Extrémités | argent sombre #6E747C |
| Yeux | bleu clair #A8D8FF |
| Griffes | mithral #D4DCE6 |
| Parties lumineuses | éclats bleutés #BDE6FF |
| Marques, cicatrices, motifs | veines de mithral #E2E8F0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | feuille nasale cristalline |
| Yeux | petits, noirs et brillants |
| Mâchoire et dentition | petite gueule, canines en aiguilles |
| Cou et colonne | très court |
| Cage thoracique | bombé, sternum en carène pour les muscles du vol |
| Abdomen | petit |
| Épaules | larges, muscles pectoraux énormes |
| Bras et avant-bras | humérus court, avant-bras long |
| Mains et doigts | 4 doigts allongés tenant la membrane, pouce libre griffu |
| Bassin | étroit |
| Jambes | grêles, tournées vers l'arrière |
| Pieds | 5 griffes crochues |
| Queue | courte, prise dans la membrane |
| Ailes | nervures métalliques dans la membrane |

## 4. Matières

Fourrure rase gris perle ; nervures alaires en mesh séparé métallique (metallic 1, roughness 0,2) ; membrane grise semi-opaque (transmission 0,15).

**Base de famille :** Corps en fourrure rase (cartes courtes) ; membrane : peau fine, transmission 0,25, veines peintes en Base Color et normal léger.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (MEMBRANE_veines, FUR_ras), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | suspendue, tintement métallique |
| Agressif | nervures qui s'illuminent |
| Attaque | cri ultrasonique visible (onde) |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,45 m |
| Longueur du corps | 0,45 m |
| Largeur épaules / torse | 0,25 m |
| Envergure | 1,4 m |
| Longueur de la queue | 0,1 m |
| Longueur des membres | 0,2 m |
| Taille de la tête | 0,12 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | nervures et feuille nasale |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol plané, piqué, morsure en vol, repli suspendu, recul, chute-mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Pteropus (roussette) pour l'aile, Desmodus pour la face, photos rasantes de membranes alaires.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
