# Spectre du dernier roi

`king_specter` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Spectre du dernier roi |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Citadelle de Malvorak |
| Rôle | combattant au corps à corps ; 760 PV, 19 dégâts, élément ombre |
| Taille | 1,98 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Chevalier spectral en armure royale ancienne, couronne de fer posée sur un heaume vide, manteau en lambeaux qui ne touche jamais le sol.

**Ce qui le distingue de sa famille :**

- Couronne de fer, seule partie solide
- Heaume vide avec deux lueurs
- Manteau qui flotte sans toucher le sol

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | acier terni spectral #6A7A8A |
| Couleur secondaire | bleu fantôme #3A5A7A |
| Extrémités | noir #121620 |
| Yeux | blanc bleuté #CFE8FF |
| Parties lumineuses | contour Fresnel #8AC8FF |
| Marques, cicatrices, motifs | couronne de fer rouillé #6A4A3A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | heaume fermé, rien à l'intérieur sauf deux lueurs |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | armure vide ou silhouette drapée |
| Jambes | présentes mais translucides sous les genouillères |

## 4. Matières

Armure translucide à 60 %, couronne opaque (seul objet solide), manteau en Chaos Cloth à faible gravité.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête inclinée, comme en deuil |
| Agressif | lueurs des yeux qui s'allongent |
| Attaque | heaume renversé en arrière, cri muet |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,98 m |
| Longueur du corps | 0,46 m |
| Largeur épaules / torse | 0,71 m |
| Longueur des membres | 0,86 m |
| Taille de la tête | 0,26 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit chevalier |
| Proportions | — |
| Géométrie | — |
| Accessoires | couronne, épée longue |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Spécifique : salut royal avant de frapper.

## Sources dans les textes du jeu

- `**Bestiaire :** chevalier démon 1 000 (élite), garde d'ossements 460, cultiste de Malvorak 520, spectre du dernier roi 760, chevalier déchu 1 700, écho de l'Éclipse 9 500, boss Malvorak.`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
