# Serpent des sables

`serpent_sable` · famille **SERPENT** (Serpents) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Serpent des sables |
| Famille | SERPENT — Serpents |
| Morphologie | rampant (ophidien) |
| Biome d'origine | Désert d'Arkhan |
| Rôle | frappe en bond ; 90 PV, 16 dégâts, élément poison |
| Taille | 0,8 m |
| Poids estimé | 25 kg |
| Danger visuel | faible |

**Silhouette et posture.** Serpent des sables, 4 m : couleur sable, deux cornes au-dessus des yeux, il s'enfouit et ne laisse sortir que les yeux.

**Ce qui le distingue de sa famille :**

- Cornes supra-oculaires
- S'enfouit dans le sable
- Taches brunes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | sable #D8B07A |
| Couleur secondaire | brun #8A6A40 |
| Zones ventrales | crème #EAD8B8 |
| Yeux | noir #121010 |
| Cornes | cornes #A88A5A |
| Marques, cicatrices, motifs | taches #8A6A40 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | deux cornes supra-oculaires |
| Yeux | pupille fendue, écaille supra-oculaire |
| Mâchoire et dentition | crochets repliables |
| Cou et colonne | étranglement net derrière la tête |
| Abdomen | écailles ventrales transversales larges |
| Queue | effilée |

## 4. Matières

Écailles granuleuses (alpha), cornes en kératine, sable accroché.

**Base de famille :** Écailles dorsales en losange (alpha) avec carène centrale, ventrales lisses et brillantes ; motif de robe en Base Color.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_serpent_carénée, ÉCAILLE_ventrale), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | enfoui, seuls les yeux dépassent |
| Agressif | sort du sable |
| Attaque | frappe |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,8 m |
| Longueur du corps | 4 m |
| Largeur épaules / torse | 0,2 m |
| Longueur de la queue | 0,6 m |
| Taille de la tête | 0,17 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | — |
| Géométrie | cornes |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle lové, reptation, dressé, frappe (lunger), constriction, sifflement, recul, mort.

**Propres à ce monstre :** Spécifique : sortie du sable.

## Sources dans les textes du jeu

- `**Bestiaire :** pillard 130 PV, guerrier des sables 190, serpent des sables 90, chacal 150, djinn 620 (lame de sable), momie archère 120, momie ancienne 700 ; boss Zahrak.`

## Références à étudier

Vipère du Gabon (motifs), cobra royal (collerette), anaconda (masse), serpent marin (Hydrophis) pour la queue aplatie.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
