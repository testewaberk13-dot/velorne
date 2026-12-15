# Vaelor le Déchu

`boss_ombres` · famille **SPECTRE** (Spectres et ombres) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Vaelor le Déchu |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Vallée des Ombres (arc 14) |
| Rôle | boss ; 31050 PV, 126 dégâts, élément ombre |
| Taille | 3,9 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Vaelor le Déchu : chevalier spectral de 3,9 m, armure brisée, écu effacé ; son nom est gratté sur chaque pièce d'armure. Il cherche son nom.

**Ce qui le distingue de sa famille :**

- Son nom gratté sur chaque pièce
- Écu effacé
- Armure fendue

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | acier noir #22242A |
| Couleur secondaire | violet #3A2A50 |
| Zones ventrales | gris #6A6A70 |
| Extrémités | noir #0E0E10 |
| Yeux | violet #B080FF |
| Parties lumineuses | ombres #6A40A0 |
| Marques, cicatrices, motifs | noms grattés #8A8A8A |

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

Armure spectrale fendue, rayures sculptées partout (Crease), écu effacé.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | agenouillé, tête basse |
| Agressif | se redresse, lueurs |
| Attaque | frappe de l'écu |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,9 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 1,4 m |
| Longueur des membres | 1,7 m |
| Taille de la tête | 0,52 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit chevalier |
| Proportions | ×2 |
| Géométrie | — |
| Accessoires | écu |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Signature : réclame son nom.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Agenouillé |
| Effets visuels | Ombres |
| Moment signature | Frappe l'écu effacé |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « Il m'a promis de me rendre mon nom… ».
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- ` 14  Le Pacte des peuples libres  Vallée des Ombres, Hurlevents  Conférence organisée par Édran, faction du contrôle, expédition disparue, trahison interne, Morwen et la borne du Voile, Vaelor : « Il m'a promis de me rendre mon nom… », attaque sur le Pacte, vision des trois lumières de Selyne.  PROP`
- ` Le don (sceau offert)  Fiole de Grakhul (1) ; « Contre la peur » (2) ; médaille de Kragh (3) ; remède de Grisebrume (4) ; enclume d'Ignaroth (5) ; « premier à dire oui » (13) ; nom promis de Vaelor (14) ; chronique d'Édran Q060  Arc 17 : un intermédiaire ancien ; son identité reste ouverte `
- `**Existant [ÉTABLI] :** conférence organisée par Édran, faction du contrôle, expédition disparue, trahison interne, Morwen et la borne du Voile, Vaelor (« Il m'a promis de me rendre mon nom… »), attaque sur le Pacte, vision des trois lumières de Selyne, Q050, Q010 (Skald), Q062.`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
