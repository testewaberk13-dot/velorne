# Panthère d'ombre

`panthere` · famille **BETE_LOUP** (Loups et grands prédateurs) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Panthère d'ombre |
| Famille | BETE_LOUP — Loups et grands prédateurs |
| Morphologie | quadrupède digitigrade |
| Biome d'origine | Jungle Sangvert |
| Rôle | chargeur (fonce au contact) ; 640 PV, 56 dégâts |
| Taille | 0,72 m |
| Poids estimé | 70 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Félin long et bas, dos souple, queue plus longue que le corps. Le squelette du loup est réutilisé mais les proportions et la tête sont entièrement refaites.

**Ce qui le distingue de sa famille :**

- Rosettes cachées qui n'apparaissent qu'en lumière rasante
- Yeux verts lumineux dans l'ombre
- Queue plus longue que le corps

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir profond #121214 |
| Couleur secondaire | noir bleuté #1B2130 |
| Zones ventrales | gris anthracite #2C2C30 |
| Extrémités | noir #0B0B0D |
| Yeux | vert jade #4FCB7E |
| Griffes | ivoire #D8D2C4 |
| Marques, cicatrices, motifs | rosettes visibles seulement à la lumière rasante #262833 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | rond, museau court (refonte complète) |
| Yeux | ronds, pupille ronde qui se rétracte |
| Mâchoire et dentition | courte, canines de 6 cm |
| Cou et colonne | épais, court, fourrure plus longue qui forme une collerette |
| Cage thoracique | cage profonde et étroite (en carène), plus haute que large |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | omoplates qui roulent très haut au pas |
| Bras et avant-bras | avant-bras droits, carpe fin |
| Mains et doigts | 4 doigts porteurs + ergot |
| Bassin | incliné à 25° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | jarret long et sec |
| Pieds | pattes rondes, coussinets larges |
| Griffes | rétractiles (os de griffe animable) |
| Queue | 1,0 m, épaisse, toujours en mouvement |

## 4. Matières

Fourrure très courte et brillante (roughness 0,35, anisotropie) ; rosettes noires sur noir visibles en spéculaire seulement.

**Base de famille :** Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | paupières lentes, regard fixe |
| Agressif | oreilles plaquées, feulement gueule ouverte |
| Attaque | gueule ouverte au maximum, pattes en avant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,72 m |
| Longueur du corps | 1,9 m |
| Largeur épaules / torse | 0,34 m |
| Longueur de la queue | 1 m |
| Longueur des membres | 0,5 m |
| Taille de la tête | 0,24 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | squelette (os de griffe ajouté) |
| Proportions | corps allongé +15 %, hauteur −20 % |
| Géométrie | tête, pattes et queue remodelées |
| Accessoires | clochette possible en quête (Q033–Q036) |
| Motifs de texture | rosettes en spéculaire |

## 8. Animations

**Partagées avec la famille :** idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

**Propres à ce monstre :** Spécifiques : marche féline, affût couché, bond, coup de patte, se lécher (idle). Rien n'est partagé avec les loups sauf le rig.

## Sources dans les textes du jeu

- `- *II — Le prédateur :* panthère d'ombre territoriale (640 PV, bond depuis le feuillage) ; le joueur doit **la repérer avant le bond**.`
- `**Bestiaire :** serpent de Sangvert 520, panthère d'ombre 640, moustique géant 110, boss Ssyrath.`

## Références à étudier

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
