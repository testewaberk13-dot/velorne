# Chauve-souris ardente

`chauve_ardente` · famille **CHAUVE_SOURIS** (Chauves-souris) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chauve-souris ardente |
| Famille | CHAUVE_SOURIS — Chauves-souris |
| Morphologie | volant (chiroptère) |
| Biome d'origine | Cratère de Cendrefeu |
| Rôle | volant harceleur ; 200 PV, 32 dégâts, élément feu |
| Taille | 0,45 m |
| Poids estimé | 2,5 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Chauve-souris de cendre de Cendrefeu : corps sec et carbonisé, bord de fuite des ailes qui brûle en permanence. Silhouette identique au modèle de base mais lisible par ses flammes.

**Ce qui le distingue de sa famille :**

- Bord des ailes en flammes
- Fissures lumineuses sur le torse
- Laisse des étincelles en vol

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir charbonneux #241C18 |
| Couleur secondaire | brun brûlé #4A2A1C |
| Zones ventrales | gris cendre #6A605A |
| Extrémités | noir #120E0C |
| Yeux | orange vif #FF8A2A |
| Griffes | noir #0E0A08 |
| Parties lumineuses | braise #FF6A1A |
| Marques, cicatrices, motifs | fissures orangées #E2551A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | court, museau retroussé (feuille nasale) |
| Yeux | petits, noirs et brillants |
| Mâchoire et dentition | petite gueule, canines en aiguilles |
| Cou et colonne | très court |
| Cage thoracique | peau fendillée qui laisse voir une lueur orange |
| Abdomen | petit |
| Épaules | larges, muscles pectoraux énormes |
| Bras et avant-bras | humérus court, avant-bras long |
| Mains et doigts | 4 doigts allongés tenant la membrane, pouce libre griffu |
| Bassin | étroit |
| Jambes | grêles, tournées vers l'arrière |
| Pieds | 5 griffes crochues |
| Queue | courte, prise dans la membrane |
| Ailes | bord de fuite en braises incandescentes |

## 4. Matières

Peau carbonisée (roughness 0,9) avec émission orange dans les fissures (masque de cavité) ; flammes Niagara sur le bord des ailes.

**Base de famille :** Corps en fourrure rase (cartes courtes) ; membrane : peau fine, transmission 0,25, veines peintes en Base Color et normal léger.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (MEMBRANE_veines, FUR_ras), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | ailes repliées qui rougeoient comme un tison |
| Agressif | braises du torse qui s'avivent, ailes ouvertes |
| Attaque | cri strident, flammes deux fois plus hautes en piqué |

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
| Conservé | tout le rig |
| Proportions | — |
| Géométrie | membrane recoupée en bord déchiqueté |
| Accessoires | — |
| Motifs de texture | fissures émissives |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol plané, piqué, morsure en vol, repli suspendu, recul, chute-mort.

**Propres à ce monstre :** Partagées. Spécifique : pluie d'étincelles en piqué.

## Sources dans les textes du jeu

- `**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.`

## Références à étudier

Pteropus (roussette) pour l'aile, Desmodus pour la face, photos rasantes de membranes alaires.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
