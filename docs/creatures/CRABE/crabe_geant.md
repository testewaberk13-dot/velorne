# Crabe géant

`crabe_geant` · famille **CRABE** (Crabes) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Crabe géant |
| Famille | CRABE — Crabes |
| Morphologie | crustacé décapode (rampant) |
| Biome d'origine | Archipel des Sirènes |
| Rôle | sauteur ; 2400 PV, 112 dégâts |
| Taille | 1,2 m |
| Poids estimé | 400 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Crabe géant de 1,2 m de haut dont la carapace porte un récif vivant. Pince gauche énorme (70 cm), pince droite fine et coupante : asymétrie lisible de loin.

**Ce qui le distingue de sa famille :**

- Récif vivant sur le dos
- Pinces très asymétriques
- Anémones luminescentes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | bleu-violet #3E3A6E |
| Couleur secondaire | orange corail #E2774A |
| Zones ventrales | crème #E8DCC8 |
| Extrémités | violet sombre #2A2448 |
| Yeux | jaune #E8D23A |
| Griffes | noir #141414 |
| Parties lumineuses | anémones luminescentes #6AF0D2 |
| Marques, cicatrices, motifs | taches blanches #EEEAE0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | céphalothorax fusionné, front dentelé |
| Yeux | sur pédoncules mobiles, noir brillant |
| Mâchoire et dentition | maxillipèdes qui remuent en continu |
| Cage thoracique | carapace ovale large |
| Abdomen | replié sous le corps |
| Bras et avant-bras | pince gauche énorme (70 cm), droite fine et coupante |
| Jambes | 8 pattes marcheuses articulées en 4 segments |
| Carapaces | récif vivant sur le dos (corail, anémones) |

## 4. Matières

Chitine brillante bleu-violet (roughness 0,3) ; corail en meshs instanciés à sub-surface orangée ; anémones en cartes animées et émissives.

**Base de famille :** Chitine : roughness 0,35 sur le dessus usé, 0,6 dans les creux ; vernis humide (clearcoat 0,4). Bernacles et algues en alphas.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CHITINE_tubercules, BERNACLE_amas, ALGUE_fil), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | posé, ressemble à un rocher couvert de corail |
| Agressif | se relève, pinces ouvertes, yeux dressés |
| Attaque | pince géante abattue en marteau |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,2 m |
| Longueur du corps | 1,54 m |
| Largeur épaules / torse | 1,9 m |
| Longueur des membres | 1,37 m |
| Taille de la tête | 0,34 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,7 |
| Géométrie | pince gauche agrandie, récif |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pinces qui claquent), marche latérale, saut (hopper), pince double, garde (pinces devant), recul, mort (sur le dos).

**Propres à ce monstre :** Spécifique : coup de pince géante au sol (onde d'eau).

## Sources dans les textes du jeu

- `**Bestiaire :** corsaire 2 100, crabe géant 2 400, sirène 2 000, serpent des mers 1 500, écho de la marée 11 000 (élite), boss Nérissa. *(Ces PV ne correspondent pas au niveau 27–30 : voir conventions, incohérence 1.)*`

## Références à étudier

Crabe tourteau (Cancer pagurus), crabe royal, crabe-araignée japonais pour les longueurs de pattes.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
