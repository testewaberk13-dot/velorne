# Ombre du Sans-Nom

`ombre_sans_nom` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ombre du Sans-Nom |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Crypte du dernier bastion |
| Rôle | lanceur de sorts à distance ; 13500 PV, 128 dégâts, élément ombre |
| Taille | 2,4 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Ombre du Sans-Nom, 2,4 m : à la place de la tête, une cavité noire ; une couronne d'épines d'ombre flotte au-dessus.

**Ce qui le distingue de sa famille :**

- Cavité à la place du visage
- Couronne d'épines d'ombre
- Lien au Sans-Nom (« premier refus »)

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #08080A |
| Couleur secondaire | violet #2A1A40 |
| Parties lumineuses | épines #9A60D0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | vide, cavité noire |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | armure vide ou silhouette drapée |
| Jambes | chevalier : présentes ; ombre : se dissolvent en voile à mi-cuisse |

## 4. Matières

Noir absolu sans reflet pour le corps, cavité de tête en noir plus profond (pas de lumière renvoyée), épines d'ombre émissives violettes.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile |
| Agressif | épines qui s'allongent |
| Attaque | cri sans bouche |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,4 m |
| Longueur du corps | 0,55 m |
| Largeur épaules / torse | 0,86 m |
| Longueur des membres | 1,05 m |
| Taille de la tête | 0,32 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit ombre |
| Proportions | ×1,3 |
| Géométrie | tête creusée |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `- *V — La crypte du dernier bastion (268,418) :* donjon de 3 salles ; cultistes de Nyx ; ombre du Sans-Nom (élite).`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
