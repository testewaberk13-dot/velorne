# Chauve-souris

`bat` · famille **CHAUVE_SOURIS** (Chauves-souris) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chauve-souris |
| Famille | CHAUVE_SOURIS — Chauves-souris |
| Morphologie | volant (chiroptère) |
| Biome d'origine | Forêt de Brumeval (grottes, ossuaire) |
| Rôle | volant harceleur ; 16 PV, 6 dégâts |
| Taille | 0,45 m |
| Poids estimé | 3 kg |
| Danger visuel | faible |

**Silhouette et posture.** Chauve-souris morte-vivante (fiche : « undead ») : oreilles immenses, corps décharné où la peau colle aux os, membrane percée. Elle pend en grappes au plafond des grottes de Brumeval.

**Ce qui le distingue de sa famille :**

- Membrane percée de trous
- Côtes visibles
- Yeux rouges qui luisent dans le noir

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | brun-gris #5B514C |
| Couleur secondaire | gris violacé #4A4352 |
| Zones ventrales | gris clair #8E8480 |
| Extrémités | noir #1C1A1C |
| Yeux | rouge sombre #8E1E22 |
| Griffes | os jauni #CDBF9E |
| Marques, cicatrices, motifs | trous de membrane bordés de rose #B07A7A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | court, museau retroussé (feuille nasale) |
| Yeux | petits, noirs et brillants |
| Mâchoire et dentition | petite gueule, canines en aiguilles |
| Cou et colonne | très court |
| Cage thoracique | côtes visibles sous une peau tirée |
| Abdomen | petit |
| Épaules | larges, muscles pectoraux énormes |
| Bras et avant-bras | humérus court, avant-bras long |
| Mains et doigts | 4 doigts allongés tenant la membrane, pouce libre griffu |
| Bassin | étroit |
| Jambes | grêles, tournées vers l'arrière |
| Pieds | 5 griffes crochues |
| Queue | courte, prise dans la membrane |
| Ailes | membrane trouée par endroits |

## 4. Matières

Fourrure rase clairsemée (densité 50 %), peau parcheminée sur les côtes (alpha PEAU_parchemin), membrane trouée par masque d'opacité avec bords rosés.

**Base de famille :** Corps en fourrure rase (cartes courtes) ; membrane : peau fine, transmission 0,25, veines peintes en Base Color et normal léger.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (MEMBRANE_veines, FUR_ras), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | suspendue tête en bas, ailes en cape |
| Agressif | oreilles pivotées vers le héros, cri aigu, gueule fendue |
| Attaque | piqué bouche grande ouverte, crocs en aiguilles devant |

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
| Géométrie | trous de membrane |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol plané, piqué, morsure en vol, repli suspendu, recul, chute-mort.

**Propres à ce monstre :** Toutes partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.`
- `8. **Ennemis :** gelée verte, chauve-souris, frelon, feu follet de brume (feu_brume). Raison : la brume leur donne un territoire autour des lanternes.`
- `8. **Ennemis :** squelette archer, nécromancien, chauve-souris. Raison : le cimetière est un lieu de la brume.`
- ` Frelon géant, Chauve-souris  18 / 16  6  Piqué (volants) `

## Références à étudier

Pteropus (roussette) pour l'aile, Desmodus pour la face, photos rasantes de membranes alaires.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
