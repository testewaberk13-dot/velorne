# Démon des ronces

`demon_brute` · famille **DEMON_BRUTE** (Démons brutes) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Démon des ronces |
| Famille | DEMON_BRUTE — Démons brutes |
| Morphologie | humanoïde massif |
| Biome d'origine | Forêt de Brumeval |
| Rôle | combattant au corps à corps ; 170 PV, 20 dégâts |
| Taille | 2,3 m |
| Poids estimé | 350 kg |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Démon des ronces de 2,3 m : brute voûtée dont les ronces sortent de la peau des épaules et des avant-bras. Sa silhouette hérissée occupe les passages étroits de la forêt.

**Ce qui le distingue de sa famille :**

- Ronces qui sortent de la peau
- Cornes en racines
- Sève verte lumineuse

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | brun écorce #4A3A2A |
| Couleur secondaire | vert mousse #4E6A34 |
| Zones ventrales | ocre terne #8A7450 |
| Extrémités | noir humide #1A1612 |
| Yeux | vert vif #8FE04A |
| Griffes | noir #121010 |
| Cornes | bois sombre #3A2C1E |
| Parties lumineuses | sève lumineuse #B8F05A |
| Marques, cicatrices, motifs | épines rouges #7A2A22 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bas et large, front fuyant, arcades proéminentes |
| Yeux | petits, profondément enfoncés, lueur interne |
| Mâchoire et dentition | prognathe, crocs inférieurs qui dépassent |
| Cou et colonne | court, noyé dans les trapèzes |
| Cage thoracique | large, sternum bombé |
| Abdomen | dur, muscles visibles |
| Épaules | ronces qui sortent des trapèzes |
| Bras et avant-bras | avant-bras gainés d'écorce |
| Mains et doigts | 4 doigts griffus, paume épaisse |
| Bassin | étroit par rapport au torse |
| Cuisses | épaisses |
| Jambes | courtes, arquées |
| Pieds | digitigrades, 3 orteils griffus |
| Griffes | épaisses, noircies |
| Cornes | cornes en bois noueux, comme des racines |

## 4. Matières

Peau-écorce (alphas BOIS_grain et PEAU_démon), ronces en meshs instanciés le long de courbes, sève émissive verte dans les fissures (intensité 3).

**Base de famille :** Peau épaisse et craquelée (rugosité 0,75), plaques kératinisées sur les avant-bras et les épaules, sous-surface rouge sombre dans les fissures.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_démon_craquelée, CORNE_annelée, CICATRICE_brûlure, PLAQUE_kératine), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête basse, ronces qui frémissent |
| Agressif | rugissement, ronces dressées |
| Attaque | gueule ouverte, bras tendus |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,3 m |
| Longueur du corps | 0,86 m |
| Largeur épaules / torse | 1,15 m |
| Longueur des membres | 1,15 m |
| Taille de la tête | 0,36 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | ronces, cornes remplacées |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle voûté, marche lourde, course (appui des mains au sol), frappe en marteau, balayage, saisie, rugissement, recul, mort (à genoux puis face contre terre).

**Propres à ce monstre :** Spécifique : fouet de ronces (contrôle de zone).

## Sources dans les textes du jeu

- *(source)* Arc 1 : « un démon des ronces contrôle un espace étroit ».
- `Le catalogue associe à la région gelées vertes, frelons géants, gobelins, chauves-souris, squelettes archers, guerriers orcs, hommes-lézards, vipères, loups-garous, yeux errants, nécromancien, démon des ronces et Grakhul. Leur présence doit être répartie selon les zones et la progression. Ne pas pla`
- `La forêt contient plusieurs familles de créatures. Le joueur doit apprendre que toutes les rencontres ne se résolvent pas de la même façon. Un frelon géant protège son nid ; un loup-garou peut suivre une piste ; un squelette archer tient une ligne de tir ; un démon des ronces contrôle un espace étro`
- `- *II — La récolte* : 3 herbes rares dispersées dans trois petits sites (un avec 2 vipères, un avec des frelons, un avec un démon des ronces **élite** 170 PV optionnel : s'il est vaincu, 2ᵉ herbe de meilleure qualité). Choix de risque.`
- `8. **Ennemis :** gelée corrompue, vipères, frelons, démon des ronces (optionnel). Raison : la brume renforce les créatures près de la source.`

## Références à étudier

Anatomie du gorille (proportions de bras), bodybuilders (trapèzes), cornes de mouflon et de koudou.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
