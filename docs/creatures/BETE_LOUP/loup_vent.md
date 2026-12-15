# Loup des hurlevents

`loup_vent` · famille **BETE_LOUP** (Loups et grands prédateurs) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Loup des hurlevents |
| Famille | BETE_LOUP — Loups et grands prédateurs |
| Morphologie | quadrupède digitigrade |
| Biome d'origine | Hurlevents |
| Rôle | chargeur (fonce au contact) ; 1300 PV, 82 dégâts |
| Taille | 0,9 m |
| Poids estimé | 44 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Loup maigre et nerveux, fourrure longue qui flotte toujours dans le vent, crinière dorsale en vagues.

**Ce qui le distingue de sa famille :**

- Crinière dorsale toujours soulevée par le vent
- Marques claires en virgules sur les flancs
- Yeux argentés, presque sans iris

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris ardoise #6E7782 |
| Couleur secondaire | bleu-gris orage #4E5A6B |
| Zones ventrales | gris clair #C3C9D0 |
| Extrémités | anthracite #2E3540 |
| Yeux | argent #D7DEE6 |
| Griffes | noir #1E2228 |
| Marques, cicatrices, motifs | traits clairs en forme de rafales sur les flancs #AEB8C4 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne en coin, stop marqué à 30° entre front et museau, crête sagittale sensible au toucher sous la fourrure |
| Yeux | en amande, implantés de face à 35°, arcades saillantes qui ombrent l'œil |
| Mâchoire et dentition | longue, 42 dents, carnassières visibles quand les babines se retroussent |
| Cou et colonne | crinière qui se prolonge jusqu'au milieu du dos |
| Cage thoracique | côtes devinées sous la fourrure |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | omoplates hautes, visibles au pas |
| Bras et avant-bras | avant-bras droits, carpe fin |
| Mains et doigts | 4 doigts porteurs + ergot |
| Bassin | incliné à 25° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | jarret long et sec |
| Pieds | digitigrades, coussinets noirs ovales |
| Griffes | non rétractiles, émoussées |
| Queue | longue, en panache |

## 4. Matières

Fourrure longue (10 cm) sur la crinière, rase sur les pattes ; cartes de poils animées par un vent constant (shader World Position Offset).

**Base de famille :** Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | museau levé, flaire le vent |
| Agressif | crinière dressée, gueule fermée et tendue |
| Attaque | hurlement court avant le bond |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,9 m |
| Longueur du corps | 1,7 m |
| Largeur épaules / torse | 0,42 m |
| Longueur de la queue | 0,5 m |
| Longueur des membres | 0,62 m |
| Taille de la tête | 0,3 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | squelette, tête |
| Proportions | corps −8 % de masse |
| Géométrie | crinière ajoutée (cartes longues) |
| Accessoires | aucun |
| Motifs de texture | marques en rafales |

## 8. Animations

**Partagées avec la famille :** idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

**Propres à ce monstre :** Bond porté par le vent : saut plus long que les autres loups ; hurlement d'appel de meute (Skald l'invoque).

## Sources dans les textes du jeu

- `**Bestiaire :** ombre errante 1 400, chevalier déchu 1 700, loup des hurlevents 1 300, boss Vaelor (31 050 PV), Skald (27 600 PV).`

## Références à étudier

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
