# Archer gelé

`squelette_gele` · famille **SQUELETTE** (Squelettes et noyés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Archer gelé |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Pics de Givrenuit |
| Rôle | tireur à distance ; 250 PV, 30 dégâts |
| Taille | 1,78 m |
| Poids estimé | 14 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Archer gelé des Pics de Givrenuit : squelette blanc couvert de givre, glaçons aux coudes, arc de glace.

**Ce qui le distingue de sa famille :**

- Givre sur tout le corps
- Arc de glace
- Glaçons aux coudes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | os blanc #E8ECF0 |
| Couleur secondaire | bleu #6AA0D0 |
| Yeux | bleu #8AE0FF |
| Marques, cicatrices, motifs | givre #DFF0FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne humain, orbites profondes, sutures visibles |
| Yeux | flammes froides au fond des orbites |
| Mâchoire et dentition | mobile, quelques dents manquantes |
| Cou et colonne | vertèbres cervicales |
| Cage thoracique | cage thoracique complète |
| Abdomen | vide (colonne lombaire visible) |
| Bras et avant-bras | radius et cubitus séparés |
| Mains et doigts | phalanges complètes |
| Bassin | os iliaques |
| Jambes | fémur, tibia, péroné |
| Pieds | métatarses |

## 4. Matières

Os blanchi, givre en vertex color, arc en glace (transmission 0,5).

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile |
| Agressif | craquement |
| Attaque | tir |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,78 m |
| Longueur du corps | 0,35 m |
| Largeur épaules / torse | 0,47 m |
| Longueur des membres | 0,79 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | arc |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.`

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
