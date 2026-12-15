# Gardien du Silence

`gardien_silence` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien du Silence |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Îles flottantes d'Aether |
| Rôle | combattant au corps à corps ; 26000 PV, 165 dégâts, élément ombre |
| Taille | 2,83 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Gardien de 2,8 m sans bouche, plaques de marbre sur le visage, un doigt sur la place des lèvres.

**Ce qui le distingue de sa famille :**

- Pas de bouche
- Geste du silence
- Zone de silence (source)

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | marbre #E8E4DC |
| Couleur secondaire | or #C8A050 |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | zone de silence #D8E0FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage lisse de marbre, sans bouche |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | armure vide ou silhouette drapée |
| Jambes | chevalier : présentes ; ombre : se dissolvent en voile à mi-cuisse |

## 4. Matières

Marbre semi-translucide (sub-surface), incrustations d'or, aucune surface brillante sur le visage pour qu'il paraisse « muet » ; la zone de silence est un décalque au sol.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | doigt sur le visage |
| Agressif | bras écartés |
| Attaque | onde de silence |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,83 m |
| Longueur du corps | 0,65 m |
| Largeur épaules / torse | 1,02 m |
| Longueur des membres | 1,23 m |
| Taille de la tête | 0,38 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit ombre |
| Proportions | ×1,45 |
| Géométrie | visage de marbre |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Signature : zone de silence.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Tout le son se coupe |
| Effets visuels | Distorsion, silence |
| Moment signature | Geste du silence |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- `**Bestiaire :** harpie des tempêtes 1 100, gardien du silence 26 000 (élite), gardien du trône d'Aether 15 000, golem céleste 3 000, boss Tharz'ul (175 000), Séraphel (41 400 PV).`
- `- *III — La mécanique :* gardien du silence (26 000 PV) si combat ; zone de silence.`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
