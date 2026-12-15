# Écho de la Brume

`echo_brume` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Écho de la Brume |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Forêt de Brumeval (cercle de la brume) |
| Rôle | combattant au corps à corps ; 1400 PV, 24 dégâts, élément ombre |
| Taille | 2 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Silhouette de brume condensée en forme de chevalier, contours flous qui s'effilochent.

**Ce qui le distingue de sa famille :**

- Contours qui s'effilochent
- Voile condensé au sol (source)
- Disparaît dans la brume ambiante

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc brume #D8DCDC |
| Couleur secondaire | gris #9AA0A0 |
| Extrémités | gris clair #C0C4C4 |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | halo #E8F0F0 |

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

Volume de brume (opacité 0,4) avec bruit défilant, aucune surface solide.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, se fond dans la brume |
| Agressif | se densifie |
| Attaque | se projette en avant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2 m |
| Longueur du corps | 0,46 m |
| Largeur épaules / torse | 0,72 m |
| Longueur des membres | 0,87 m |
| Taille de la tête | 0,27 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit chevalier |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Spécifique : voile condensé (marquage au sol).

## Sources dans les textes du jeu

- *(source)* Élite de 1 400 PV ; « Voile condensé (marquage au sol) ».
- ` Écho de la Brume (élite)  1400  24  Voile condensé (marquage au sol) `
- `11. **Boss :** écho de la brume (mécanique ci-dessus).`
- `"texte": "Vaincre l'Écho de la Brume",`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
