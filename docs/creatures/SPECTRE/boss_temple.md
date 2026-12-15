# L'Oracle enfoui

`boss_temple` · famille **SPECTRE** (Spectres et ombres) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | L'Oracle enfoui |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Temple Enfoui |
| Rôle | boss ; 59800 PV, 176 dégâts, élément ombre |
| Taille | 4 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** L'Oracle enfoui : figure voilée de 4 m assise en tailleur, six mains qui tiennent chacune un œil ouvert. Le voile ne laisse jamais voir le visage.

**Ce qui le distingue de sa famille :**

- Six mains qui tiennent des yeux
- Voile qui ne montre jamais le visage
- Assis, ne se lève qu'en phase finale

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | lin #C8B890 |
| Couleur secondaire | or #C8A040 |
| Zones ventrales | ivoire #E8DCC0 |
| Extrémités | bronze #6A4A2A |
| Yeux | violet #B070FF |
| Parties lumineuses | yeux tenus #E0C0FF |
| Marques, cicatrices, motifs | glyphes #8A6A3A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage absent ou réduit à une forme sous le casque/la capuche |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | armure vide ou silhouette drapée |
| Bras et avant-bras | six mains |
| Jambes | chevalier : présentes ; ombre : se dissolvent en voile à mi-cuisse |

## 4. Matières

Lin, or, yeux humides (clearcoat) dans les paumes.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, voilé |
| Agressif | les six yeux s'ouvrent |
| Attaque | vision : tous les yeux fixent le héros |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4 m |
| Longueur du corps | 0,92 m |
| Largeur épaules / torse | 1,44 m |
| Longueur des membres | 1,74 m |
| Taille de la tête | 0,53 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig + 4 bras |
| Proportions | ×2 |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Signature : vision.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Assis au fond du temple englouti |
| Effets visuels | Visions, yeux flottants |
| Moment signature | Les six yeux fixent le héros |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Optionnel, 59 800 PV.
- `Chaîne principale : arc01_termine → a2… → arc02_termine → … → arc16_termine → a17_… → saga_conclue. Points sensibles : q058 → arc 17 (médaillon) ; q032 déplacée ; a9_envol → mission_vol (aerien.json) ; q024 revisite ; arc 15 (chaîne q062 → … → q072) ; Oracle (prérequis arc 15).`
- `- Dossiers : narratif/arcs/arc01_DOSSIER_RECONSTRUCTION_MISSIONS.md + narratif/refonte/arc02…arc17_refonte.md, 00_CONVENTIONS_ET_INCOHERENCES.md, arc17_region_confins.md, boss_nyrathos_oracle.md.`
- `- Données de boss : déplacer l'apparition de boss_corrompues (Nyrathos) vers le Foyer (Confins) ; recalculer les PV de Nyrathos, Nérissa, Varkharys, Néragor, Oracle (méthode des conventions).`
- `La phrase de l’Oracle est examinée dans son contexte. Elle peut orienter l’interprétation, mais ne doit pas servir de raccourci pour identifier le Sans-Nom à une figure connue.`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
