# Crabe des épaves

`crabe_epave` · famille **CRABE** (Crabes) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Crabe des épaves |
| Famille | CRABE — Crabes |
| Morphologie | crustacé décapode (rampant) |
| Biome d'origine | Côte des Épaves |
| Rôle | sauteur ; 260 PV, 28 dégâts |
| Taille | 0,6 m |
| Poids estimé | 80 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Crabe de 0,6 m de haut qui s'est construit une carapace avec les débris des naufrages : une planche cloutée sur le dos, une lanterne éteinte accrochée à une patte.

**Ce qui le distingue de sa famille :**

- Planche de coque sur le dos
- Vieille lanterne accrochée
- Bernacles partout

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | rouge brique #8E3A2A |
| Couleur secondaire | brun bois mouillé #4A3A2C |
| Zones ventrales | beige #D8C2A0 |
| Extrémités | rouge sombre #5E2218 |
| Yeux | noir #121212 |
| Griffes | pointe noire #1E1A18 |
| Parties lumineuses | lanterne éteinte #6A6A4A |
| Marques, cicatrices, motifs | bernacles blanches #E8E4DA |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | céphalothorax fusionné, front dentelé |
| Yeux | sur pédoncules mobiles, noir brillant |
| Mâchoire et dentition | maxillipèdes qui remuent en continu |
| Cage thoracique | carapace ovale large |
| Abdomen | replié sous le corps |
| Bras et avant-bras | pince droite plus grosse (broyeuse) |
| Jambes | 8 pattes marcheuses articulées en 4 segments |
| Carapaces | morceaux de coque cloutés sur le dos |

## 4. Matières

Chitine humide (clearcoat 0,5) ; bois pourri gorgé d'eau (roughness 0,85, Base Color sombre) ; clous rouillés ; bernacles en alpha.

**Base de famille :** Chitine : roughness 0,35 sur le dessus usé, 0,6 dans les creux ; vernis humide (clearcoat 0,4). Bernacles et algues en alphas.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CHITINE_tubercules, BERNACLE_amas, ALGUE_fil), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | pédoncules qui scrutent par-dessus la planche |
| Agressif | pinces levées, maxillipèdes qui s'agitent |
| Attaque | pince droite qui claque en avant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,6 m |
| Longueur du corps | 0,77 m |
| Largeur épaules / torse | 0,94 m |
| Longueur des membres | 0,69 m |
| Taille de la tête | 0,17 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | accessoires de carapace |
| Accessoires | débris, lanterne |
| Motifs de texture | bernacles |

## 8. Animations

**Partagées avec la famille :** idle (pinces qui claquent), marche latérale, saut (hopper), pince double, garde (pinces devant), recul, mort (sur le dos).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** pirate noyé 300 (archer), crabe des épaves 260, serpent des mers 1 500 (zone d'eau), capitaine Morne.`
- `- q017 (6 pirates noyés), q023 (journal), a6_croc (crabe des épaves provisoire).`

## Références à étudier

Crabe tourteau (Cancer pagurus), crabe royal, crabe-araignée japonais pour les longueurs de pattes.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
