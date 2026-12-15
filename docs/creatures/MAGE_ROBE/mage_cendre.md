# Mage de cendre

`mage_cendre` · famille **MAGE_ROBE** (Mages en robe) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Mage de cendre |
| Famille | MAGE_ROBE — Mages en robe |
| Morphologie | humanoïde (lanceur de sorts) |
| Biome d'origine | Cratère de Cendrefeu |
| Rôle | lanceur de sorts à distance ; 400 PV, 46 dégâts |
| Taille | 1,82 m |
| Poids estimé | 65 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Mage de cendre de Cendrefeu : robe grise brûlée aux ourlets, peau couverte de cendre, braises qui flottent autour des mains.

**Ce qui le distingue de sa famille :**

- Robe brûlée
- Cendre
- Braises aux mains

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris cendre #6A625C |
| Couleur secondaire | orange #C05A1A |
| Yeux | orange #FF8A30 |
| Parties lumineuses | braises #FF6A1A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | humain, émacié chez les morts-vivants |
| Yeux | lueur selon l'école de magie |
| Mâchoire et dentition | humaine |
| Cou et colonne | mince |
| Cage thoracique | masqué par la robe |
| Épaules | étroites |
| Bras et avant-bras | minces |
| Mains et doigts | longues, doigts osseux |
| Pieds | cachés par la robe |

## 4. Matières

Tissu brûlé (masque de brûlure, bords noirs émissifs), cendre en Base Color sur la peau.

**Base de famille :** Tissus épais (laine, velours) avec usure aux ourlets, broderies en relief (normal) et en métal (metallic 1), peau cireuse (sub-surface faible).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (TISSU_laine, BRODERIE_rune, PEAU_ride, OURLET_effiloché), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | braises qui tournent lentement |
| Agressif | braises qui s'avivent |
| Attaque | projection de cendre ardente |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,82 m |
| Longueur du corps | 0,39 m |
| Largeur épaules / torse | 0,54 m |
| Longueur des membres | 0,79 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (main qui crépite), marche, recul en lévitation, incantation courte, incantation longue, invocation, barrière, recul, mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.`
- `- *II — La galerie des disparus :* exploration d'une salle commémorative ; salamandres (2) et mage de cendre.`

## Références à étudier

Moines et prélats (drapés), costumes d'opéra, nécromanciens de la peinture symboliste ; anatomie humaine maigre.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
