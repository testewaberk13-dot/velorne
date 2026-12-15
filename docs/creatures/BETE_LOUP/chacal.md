# Chacal des dunes

`chacal` · famille **BETE_LOUP** (Loups et grands prédateurs) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Chacal des dunes |
| Famille | BETE_LOUP — Loups et grands prédateurs |
| Morphologie | quadrupède digitigrade |
| Biome d'origine | Désert d'Arkhan |
| Rôle | chargeur (fonce au contact) ; 150 PV, 19 dégâts |
| Taille | 0,62 m |
| Poids estimé | 18 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Canidé petit et sec, très grandes oreilles, pattes fines. Plus petit que tous les loups.

**Ce qui le distingue de sa famille :**

- Oreilles démesurées
- Dos tiqueté noir et argent
- Taille plus réduite que tout le reste de la famille

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | sable doré #C9A26B |
| Couleur secondaire | roux #A8693A |
| Zones ventrales | crème #EADBB8 |
| Extrémités | brun foncé #5A4026 |
| Yeux | ambre clair #E0B050 |
| Griffes | brun #3F3022 |
| Marques, cicatrices, motifs | dos tiqueté noir et argent #4C4A46 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | museau fin et pointu |
| Yeux | en amande, implantés de face à 35°, arcades saillantes qui ombrent l'œil |
| Mâchoire et dentition | longue, 42 dents, carnassières visibles quand les babines se retroussent |
| Cou et colonne | épais, court, fourrure plus longue qui forme une collerette |
| Cage thoracique | cage profonde et étroite (en carène), plus haute que large |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | omoplates hautes, visibles au pas |
| Bras et avant-bras | avant-bras droits, carpe fin |
| Mains et doigts | 4 doigts porteurs + ergot |
| Bassin | incliné à 25° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | fines, os apparents |
| Pieds | digitigrades, coussinets noirs ovales |
| Griffes | non rétractiles, émoussées |
| Queue | mince, touffue au bout |
| Oreilles | très grandes (12 cm), pointues |

## 4. Matières

Fourrure rase (2 cm), poussière de sable aux pattes, peau des oreilles fine et translucide à contre-jour (transmission 0,2).

**Base de famille :** Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | oreilles orientées vers chaque bruit |
| Agressif | rictus en ricanement, tête rentrée |
| Attaque | gueule grande ouverte, oreilles plaquées |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,62 m |
| Longueur du corps | 1,17 m |
| Largeur épaules / torse | 0,29 m |
| Longueur de la queue | 0,34 m |
| Longueur des membres | 0,43 m |
| Taille de la tête | 0,21 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | squelette (mise à l'échelle 0,69) |
| Proportions | tête −10 %, pattes affinées |
| Géométrie | oreilles agrandies |
| Accessoires | aucun |
| Motifs de texture | dos tiqueté |

## 8. Animations

**Partagées avec la famille :** idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

**Propres à ce monstre :** Trot sautillant ; tourne autour de la cible avant de mordre.

## Sources dans les textes du jeu

- Aucune mention visuelle : apparence entièrement proposée.

## Références à étudier

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
