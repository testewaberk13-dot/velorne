# L'homme sans visage

`sans_visage` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | L'homme sans visage |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Forêt de Brumeval (souche noire) |
| Rôle | lanceur de sorts à distance ; 320 PV, 16 dégâts |
| Taille | 1,8 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Homme ordinaire vêtu comme un villageois, mais le visage est une peau lisse sans traits. Il ne parle pas.

**Ce qui le distingue de sa famille :**

- Visage sans traits
- Habits de villageois de Brumeval
- Copie déformée (source)

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | peau pâle #D8CCC0 |
| Couleur secondaire | brun #5A4636 |
| Marques, cicatrices, motifs | copie déformée #A09080 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage lisse sans yeux, nez ni bouche |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | armure vide ou silhouette drapée |
| Jambes | chevalier : présentes ; ombre : se dissolvent en voile à mi-cuisse |

## 4. Matières

Peau lisse sans pores (troublant), vêtements de villageois.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile |
| Agressif | tête qui penche |
| Attaque | copie déformée du héros |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,8 m |
| Longueur du corps | 0,42 m |
| Largeur épaules / torse | 0,65 m |
| Longueur des membres | 0,78 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig humanoïde |
| Proportions | — |
| Géométrie | visage lissé |
| Accessoires | vêtements |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Spécifique : se dissout, ne laisse rien (source).

## Sources dans les textes du jeu

- *(source)* Élite « Copie déformée » ; « Il ne parle pas. Il se dissout, ne laisse rien ». Ne pas expliquer son identité.
- `- *III — L'homme sans visage* : élite sans_visage (320 PV, caster, « Copie déformée »), apparaît quand le joueur touche à la souche. Combat d'arène autour de la souche (la souche limite les angles de tir). Il ne parle pas. Il se dissout, ne laisse rien. Retour Torven.`
- `Torven hésite avant de raconter l'homme sans visage. Ne pas montrer un flashback explicatif qui prouverait que sa mémoire est exacte.`
- `"but": "Trouver la souche noire et découvrir qui est « l'homme sans visage ».",`
- ` L'homme sans visage (élite)  320  16  Copie déformée `

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
