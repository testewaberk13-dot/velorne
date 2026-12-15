# Ombre du marais

`ombre_marais` · famille **SPECTRE** (Spectres et ombres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ombre du marais |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Marais de Grisebrume |
| Rôle | lanceur de sorts à distance ; 210 PV, 26 dégâts |
| Taille | 1,85 m |
| Poids estimé | — |
| Danger visuel | moyen |

**Silhouette et posture.** Ombre du marais : silhouette noire qui sort de l'eau en ruisselant, cheveux d'algues, griffes longues.

**Ce qui le distingue de sa famille :**

- Ruisselle
- Algues
- Sort de l'eau

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir vert #141A14 |
| Couleur secondaire | vert vase #3A4A2A |
| Yeux | vert pâle #A0D080 |
| Marques, cicatrices, motifs | algues #2A3A1E |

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

Matériau d'ombre humide (clearcoat 0,6 sur noir), eau qui ruisselle (masque animé), algues en cartes alpha.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête penchée |
| Agressif | se lève |
| Attaque | griffe |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,85 m |
| Longueur du corps | 0,43 m |
| Largeur épaules / torse | 0,66 m |
| Longueur des membres | 0,81 m |
| Taille de la tête | 0,25 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit ombre |
| Proportions | — |
| Géométrie | — |
| Accessoires | algues |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Spécifique : émerge de l'eau.

## Sources dans les textes du jeu

- `**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.`
- `- a4_veilleur (ombre du marais provisoire, choix tuer/détruire ce qui l'attire).`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
