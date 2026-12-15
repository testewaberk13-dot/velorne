# Harpie des tempêtes

`harpie_tempete` · famille **VOLANT_HUMANOIDE** (Humanoïdes ailés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Harpie des tempêtes |
| Famille | VOLANT_HUMANOIDE — Humanoïdes ailés |
| Morphologie | volant (humanoïde ailé) |
| Biome d'origine | Hurlevents, Monde des Dragons |
| Rôle | volant en piqué ; 1100 PV, 78 dégâts, élément poison |
| Taille | 1,8 m |
| Poids estimé | 45 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Harpie des tempêtes des Hurlevents : plumes grises d'orage, bords d'ailes qui crépitent d'éclairs, plus grande que la harpie des cols.

**Ce qui le distingue de sa famille :**

- Plumes grises d'orage
- Éclairs sur le bord des ailes
- Plus grande que la harpie des cols

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris orage #6A7080 |
| Couleur secondaire | blanc #E8ECF0 |
| Zones ventrales | gris clair #B0B6C0 |
| Extrémités | serres grises #8A8A80 |
| Yeux | bleu électrique #8AD0FF |
| Griffes | noir #141416 |
| Parties lumineuses | arcs #9AE0FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage humain aux traits durs (harpies) ou lisse et androgyne (sylphes) |
| Yeux | d'oiseau, iris jaune (harpies) / lumineux (sylphes) |
| Mâchoire et dentition | fine |
| Cou et colonne | long |
| Cage thoracique | sternum en carène |
| Épaules | muscles du vol très développés |
| Bras et avant-bras | fins |
| Mains et doigts | harpie : doigts terminés par des griffes ; sylphe : longs doigts fins |
| Cuisses | emplumées (harpie) |
| Jambes | pattes d'oiseau écailleuses (harpie) |
| Pieds | serres à 4 doigts (harpie) |
| Ailes | envergure 3,6 m |

## 4. Matières

Plumes grises, arcs électriques émissifs sur le bord des ailes.

**Base de famille :** Plumes en cartes alpha (3 rangs + duvet), peau tannée ; sylphes : peau lisse lumineuse et ailes translucides.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PLUME_primaire, PLUME_duvet, ÉCAILLE_patte_oiseau, CRISTAL_facette), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | plane dans le vent |
| Agressif | éclairs |
| Attaque | piqué |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,42 m |
| Largeur épaules / torse | 0,53 m |
| Envergure | 3,81 m |
| Longueur des membres | 0,79 m |
| Taille de la tête | 0,23 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol battu, piqué, serres (saisie), cri, plané, recul, chute-mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** harpie des tempêtes 1 100, gardien du silence 26 000 (élite), gardien du trône d'Aether 15 000, golem céleste 3 000, boss Tharz'ul (175 000), Séraphel (41 400 PV).`

## Références à étudier

Aigle royal, gypaète barbu, grand duc (ailes et serres) ; danseurs pour le haut du corps.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
