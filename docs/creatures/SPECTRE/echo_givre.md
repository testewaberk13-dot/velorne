# Écho du givre

`echo_givre` · famille **SPECTRE** (Spectres et ombres) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Écho du givre |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Pics de Givrenuit (« l'écho sous la glace ») |
| Rôle | combattant au corps à corps ; 2600 PV, 42 dégâts, élément glace |
| Taille | 2 m |
| Poids estimé | — |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Chevalier pris dans la glace : armure gelée, glaçons pendants, buste légèrement penché comme figé en marche.

**Ce qui le distingue de sa famille :**

- Glaçons pendants aux bras
- Fissures lumineuses
- Mouvements par à-coups (dégel)

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | glace #BFE0F0 |
| Couleur secondaire | bleu #3A6A9A |
| Extrémités | bleu sombre #1E3A5A |
| Yeux | blanc bleu #E8F8FF |
| Parties lumineuses | cercle de gel #8AE0FF |
| Marques, cicatrices, motifs | fissures #6AB0E0 |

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

Armure spectrale sous une couche de glace (transmission 0,5), fissures émissives.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | figé |
| Agressif | la glace craque |
| Attaque | cercle de gel |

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
| Géométrie | coque de glace |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Spécifique : cycles de gel (source : « survivre à 2 cycles de gel puis le briser »).

## Sources dans les textes du jeu

- `**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.`
- `- *IV — L'écho sous la glace [ÉTABLI] :* en sortant, la glace craque ; écho du givre (élite 2 600 PV, cercle de gel) : survivre à 2 cycles de gel puis le briser.`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
