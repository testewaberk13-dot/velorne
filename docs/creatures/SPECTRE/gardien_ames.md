# Gardien des Âmes

`gardien_ames` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien des Âmes |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Épreuve des âmes (arc 15) |
| Rôle | combattant au corps à corps ; 50000 PV, 188 dégâts, élément ombre |
| Taille | 3,1 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Gardien de 3,1 m portant une lanterne-cage où tournent des âmes ; robe longue, visage voilé.

**Ce qui le distingue de sa famille :**

- Lanterne-cage d'âmes
- Voile sur le visage
- Chaînes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris spectral #8A90A0 |
| Couleur secondaire | bleu nuit #1A2238 |
| Yeux | bleu pâle #C8E0FF |
| Parties lumineuses | âmes #E0F0FF |
| Marques, cicatrices, motifs | chaînes #6A6A70 |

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

Tissu spectral, lanterne en fer (opaque), âmes en particules.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tient la lanterne haute |
| Agressif | ouvre la cage |
| Attaque | âmes lancées |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,1 m |
| Longueur du corps | 0,72 m |
| Largeur épaules / torse | 1,11 m |
| Longueur des membres | 1,35 m |
| Taille de la tête | 0,41 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit ombre |
| Proportions | ×1,6 |
| Géométrie | — |
| Accessoires | lanterne, chaînes |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Signature : libère les âmes.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Apparaît au bout d'un pont de brume |
| Effets visuels | Âmes en orbite |
| Moment signature | Ouvre la lanterne |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- `1. Vaincre : Vaincre le Gardien des Âmes — 1 × gardien_ames (apparition gardien_ames)`
- `"texte": "Vaincre le Gardien des Âmes",`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
