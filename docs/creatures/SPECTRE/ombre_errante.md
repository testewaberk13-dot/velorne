# Ombre errante

`ombre_errante` · famille **SPECTRE** (Spectres et ombres) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ombre errante |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Vallée des Ombres, Confins |
| Rôle | lanceur de sorts à distance ; 1400 PV, 90 dégâts, élément ombre |
| Taille | 1,85 m |
| Poids estimé | — |
| Danger visuel | moyen |

**Silhouette et posture.** Ombre errante : humanoïde plat comme une ombre projetée qui se serait levée, sans aucun trait. De profil, elle disparaît presque.

**Ce qui le distingue de sa famille :**

- Plate de profil
- Pas de traits
- Se colle aux murs

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir #0E0E12 |
| Couleur secondaire | gris violacé #2A2632 |
| Yeux | blanc #E8E8F0 |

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

Noir plat, épaisseur quasi nulle de profil.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile |
| Agressif | s'étire |
| Attaque | se projette |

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
| Géométrie | maillage aplati |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Spécifique : glisse sur les murs.

## Sources dans les textes du jeu

- `**Bestiaire :** ombre errante 1 400, chevalier déchu 1 700, loup des hurlevents 1 300, boss Vaelor (31 050 PV), Skald (27 600 PV).`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
