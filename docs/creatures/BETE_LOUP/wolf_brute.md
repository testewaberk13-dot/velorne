# Loup-garou

`wolf_brute` · famille **BETE_LOUP** (Loups et grands prédateurs) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Loup-garou |
| Famille | BETE_LOUP — Loups et grands prédateurs |
| Morphologie | quadrupède digitigrade |
| Biome d'origine | Forêt de Brumeval |
| Rôle | chargeur (fonce au contact) ; 66 PV, 12 dégâts |
| Taille | 2,2 m |
| Poids estimé | 190 kg |
| Danger visuel | faible |

**Silhouette et posture.** Loup-garou bipède voûté de 2,2 m, bras longs, tête de loup, jambes digitigrades. Hybride : il ne marche à quatre pattes que pour charger.

**Ce qui le distingue de sa famille :**

- Seule bête bipède de la famille
- Lambeaux de vêtements humains encore accrochés aux épaules
- Yeux jaune soufre

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | brun charbon #3A2E26 |
| Couleur secondaire | gris fumée #5E5650 |
| Zones ventrales | brun clair #8A7A68 |
| Extrémités | noir #1B1714 |
| Yeux | jaune soufre #E3C33A |
| Griffes | noir corne #1A1612 |
| Marques, cicatrices, motifs | cicatrices roses sur les avant-bras #A0706A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête de loup élargie, crâne plus haut |
| Yeux | en amande, implantés de face à 35°, arcades saillantes qui ombrent l'œil |
| Mâchoire et dentition | longue, 42 dents, carnassières visibles quand les babines se retroussent |
| Cou et colonne | épais, court, fourrure plus longue qui forme une collerette |
| Cage thoracique | torse humain large couvert de fourrure |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | masses de trapèzes humains sous la fourrure |
| Bras et avant-bras | bras humains allongés, mains griffues à 5 doigts |
| Mains et doigts | paumes nues, griffes de 7 cm |
| Bassin | redressé à 70° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | digitigrades, jarret très haut |
| Pieds | digitigrades, coussinets noirs ovales |
| Griffes | non rétractiles, émoussées |
| Queue | touffue, portée basse au repos, horizontale en chasse |

## 4. Matières

Fourrure longue et emmêlée (cartes de 10 cm), paumes et visage nus, peau grise rugueuse. Boue sur les jambes.

**Base de famille :** Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | respiration lourde, épaules qui se soulèvent |
| Agressif | babines retroussées jusqu'aux gencives, oreilles couchées |
| Attaque | hurlement puis gueule en avant, bras écartés |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,2 m |
| Longueur du corps | 0,9 m |
| Largeur épaules / torse | 0,95 m |
| Longueur de la queue | 0,4 m |
| Longueur des membres | 1,52 m |
| Taille de la tête | 0,73 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tête, dentition, queue |
| Proportions | hauteur ×2,4, posture bipède |
| Géométrie | bassin réorienté, bras et mains humains (nouveau maillage) |
| Accessoires | lambeaux de chemise |
| Motifs de texture | cicatrices |

## 8. Animations

**Partagées avec la famille :** idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

**Propres à ce monstre :** Propres : marche bipède, charge à quatre pattes, double griffe, hurlement. Il suit une piste (quête de l'arc 1).

## Sources dans les textes du jeu

- *(source)* Arc 1 : « un loup-garou peut suivre une piste », il charge le panier d'herbes dans la prairie.
- `- **Acte II — La traque.** Piste par plusieurs zones de forêt (au moins 3 zones de rencontres différentes), suivi de traces (marques de pas, roues du convoi, sang) avec **embuscades** possibles (2 gobelins + 1 guerrier orc, en hauteur ou en lisière). Au premier tiers, **événement inattendu** : un lo`
- `La forêt contient plusieurs familles de créatures. Le joueur doit apprendre que toutes les rencontres ne se résolvent pas de la même façon. Un frelon géant protège son nid ; un loup-garou peut suivre une piste ; un squelette archer tient une ligne de tir ; un démon des ronces contrôle un espace étro`
- `8. **Combats/ennemis :** A-I : 5 gobelins ; A-II : gobelins, guerriers orcs, 1 loup-garou, chauves-souris, gelées ; A-III : guerriers orcs, lieutenant élite, gobelins de garde ; **pas d'archers** (aucune fiche « gobelin archer » : voir §4, D1). Raison de chaque groupe : gardes du camp, patrouilles, `
- `9. **Événement :** au retour, un loup-garou charge les herbes dans la prairie (courte défense du panier). 10. Secret : herbe doré cachée.`

## Références à étudier

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
