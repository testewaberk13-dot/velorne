# Malvorak, Seigneur démon

`boss_malvorak` · famille **SPECTRE** (Spectres et ombres) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Malvorak, Seigneur démon |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Citadelle de Malvorak (arc 13) |
| Rôle | boss ; 24000 PV, 100 dégâts, élément ombre |
| Taille | 5 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Malvorak, Seigneur démon : spectre couronné de 5 m, armure noire et rouge, cornes immenses qui traversent la couronne, sceaux noirs scellés dans la poitrine. Le boss final : il doit écraser l'écran.

**Ce qui le distingue de sa famille :**

- Couronne percée par les cornes
- Cercle de sceaux noirs sur la poitrine
- Ombre qui s'étend au sol autour de lui

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #0E0A0E |
| Couleur secondaire | rouge sang #8A1218 |
| Zones ventrales | or terni #8A6E3A |
| Extrémités | noir #050405 |
| Yeux | rouge #FF3A2A |
| Cornes | noir corne #141010 |
| Parties lumineuses | sceaux #B070FF |
| Marques, cicatrices, motifs | cercle brisé #C8A050 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage absent ou réduit à une forme sous le casque/la capuche |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | sceaux noirs scellés en cercle |
| Jambes | se dissolvent en ombre au sol |
| Cornes | deux cornes de 2 m qui percent la couronne |

## 4. Matières

Armure spectrale noire et rouge, cornes en corne réelle (opaque), sceaux en obsidienne émissive, ombre au sol.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | assis, menton sur la main |
| Agressif | se lève, les sceaux s'allument |
| Attaque | cri, ombre qui envahit l'arène |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 5 m |
| Longueur du corps | 1,15 m |
| Largeur épaules / torse | 1,79 m |
| Longueur des membres | 2,18 m |
| Taille de la tête | 0,67 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit chevalier spectral |
| Proportions | ×2,6 |
| Géométrie | cornes, couronne, cercle de sceaux |
| Accessoires | épée |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Signature : invocation des chevaliers démons et des cultistes, ombre qui envahit l'arène.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sur son trône au fond de la Citadelle |
| Effets visuels | Ombre, braises, sceaux |
| Moment signature | Le cercle de sceaux s'allume un par un |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Le « premier oui » de Malvorak (arc 17). Sceau final.
- `**Existant [ÉTABLI] :** 12 chapitres, 60 unités (bible) ; Premier Souffle, Aether (ce qui demeure), Nyx (ce qui se transforme), Couronne d'Aube (« mémoire, pas un sceptre »), sceaux noirs, « premier oui » de Malvorak, Aldaran, Sans-Nom (« premier refus »), menace sans visage, dernier combat en trois`
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- ` 17  Le premier souffle  —  12 chapitres, 60 unités : Premier Souffle (« première différence »), Aether (ce qui demeure) et Nyx (ce qui se transforme), Couronne d'Aube (« mémoire, pas un sceptre »), Sceaux noirs (prix de la séparation), le « premier oui » de Malvorak, Aldaran, Sans-Nom (« premier re`
- `**Existant [ÉTABLI] :** Kaelor guide (chevalier repenti, libéré à sa chute selon la bible), chevaliers déchus, quatre « Échos du Sceau noir » (obéissance, peur, ambition, protection devenue contrôle), Esprit d'Aldaran (souvenirs limités), archives (Couronne d'Aube dans un inventaire), boss Malvorak `

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
