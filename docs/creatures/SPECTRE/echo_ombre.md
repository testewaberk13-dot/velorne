# Écho de l'Éclipse

`echo_ombre` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Écho de l'Éclipse |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Citadelle de Malvorak (dernière garde) |
| Rôle | combattant au corps à corps ; 9500 PV, 108 dégâts, élément ombre |
| Taille | 2,1 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Chevalier d'éclipse : armure noire bordée d'un anneau de lumière, comme un soleil masqué.

**Ce qui le distingue de sa famille :**

- Anneau de lumière autour de la silhouette
- Noir sans aucun reflet
- Reflets de chevaliers déchus autour de lui

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #0A0A0E |
| Couleur secondaire | violet #2A1A3A |
| Extrémités | noir #050507 |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | anneau d'éclipse #FFE8C0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage absent ou réduit à une forme sous le casque/la capuche |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | armure vide ou silhouette drapée |
| Jambes | chevalier : présentes ; ombre : se dissolvent en voile à mi-cuisse |

## 4. Matières

Noir absolu (roughness 1, sans reflet) avec contour émissif or pâle.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile |
| Agressif | anneau qui s'élargit |
| Attaque | éclipse |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,1 m |
| Longueur du corps | 0,48 m |
| Largeur épaules / torse | 0,75 m |
| Longueur des membres | 0,92 m |
| Taille de la tête | 0,28 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit chevalier |
| Proportions | +8 % |
| Géométrie | — |
| Accessoires | épée |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Spécifique : reflets (source : « 3 reflets de chevaliers déchus + écho de l'Éclipse »).

## Sources dans les textes du jeu

- `**Bestiaire :** chevalier démon 1 000 (élite), garde d'ossements 460, cultiste de Malvorak 520, spectre du dernier roi 760, chevalier déchu 1 700, écho de l'Éclipse 9 500, boss Malvorak.`
- ` 1 — Obéissance  « les rangs »  rester en formation avec des reflets  3 reflets de chevaliers déchus + écho de l'Éclipse  clé 1 `
- `- *III — La Citadelle (215,100) :* revenir ; l'écho de l'Éclipse en dernière garde.`
- `- **Écho de l'Éclipse** (élite 9 500 PV) : garde du premier palier.`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
