# Forgeron des sceaux

`forgeron_sceaux` · famille **DEMON_BRUTE** (Démons brutes) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Forgeron des sceaux |
| Famille | DEMON_BRUTE — Démons brutes |
| Morphologie | humanoïde massif |
| Biome d'origine | Confins du Premier Souffle (forge des sceaux, proposition) |
| Rôle | combattant au corps à corps ; 17000 PV, 150 dégâts, élément ombre |
| Taille | 3 m |
| Poids estimé | 700 kg |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Démon forgeron de 3 m, bras droit transformé en marteau-enclume, tablier de cuir brûlé, sceaux noirs rivés sur la peau.

**Ce qui le distingue de sa famille :**

- Bras-marteau
- Sceaux noirs rivés sur la poitrine
- Lunettes de forge fondues sur le visage

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | peau brun-rouge #5A2E22 |
| Couleur secondaire | cuir brûlé #3A2418 |
| Zones ventrales | gris cendre #6A625C |
| Extrémités | noir #121010 |
| Yeux | ombre violette #9A60D0 |
| Griffes | fer noir #24242A |
| Cornes | noir #161214 |
| Parties lumineuses | sceaux luisants #B070FF |
| Marques, cicatrices, motifs | brûlures orange #D26A2A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bas et large, front fuyant, arcades proéminentes |
| Yeux | yeux couverts de lunettes de forge fondues |
| Mâchoire et dentition | prognathe, crocs inférieurs qui dépassent |
| Cou et colonne | court, noyé dans les trapèzes |
| Cage thoracique | sceaux noirs rivés dans la poitrine |
| Abdomen | dur, muscles visibles |
| Épaules | trapèzes monumentaux, dos voûté |
| Bras et avant-bras | bras droit terminé par un marteau fondu dans la chair |
| Mains et doigts | 4 doigts griffus, paume épaisse |
| Bassin | étroit par rapport au torse |
| Cuisses | épaisses |
| Jambes | courtes, arquées |
| Pieds | digitigrades, 3 orteils griffus |
| Griffes | épaisses, noircies |
| Cornes | 2 cornes vrillées vers l'arrière |

## 4. Matières

Cuir brûlé, fer forgé, peau brûlée, sceaux en obsidienne (roughness 0,1) avec émission d'ombre.

**Base de famille :** Peau épaisse et craquelée (rugosité 0,75), plaques kératinisées sur les avant-bras et les épaules, sous-surface rouge sombre dans les fissures.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_démon_craquelée, CORNE_annelée, CICATRICE_brûlure, PLAQUE_kératine), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | frappe dans le vide en rythme régulier |
| Agressif | étincelles noires, souffle rauque |
| Attaque | marteau levé à deux mains au-dessus de la tête |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3 m |
| Longueur du corps | 1,12 m |
| Largeur épaules / torse | 1,5 m |
| Longueur des membres | 1,5 m |
| Taille de la tête | 0,47 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,25 |
| Géométrie | bras droit remplacé, tablier, lunettes |
| Accessoires | marteau, sceaux |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle voûté, marche lourde, course (appui des mains au sol), frappe en marteau, balayage, saisie, rugissement, recul, mort (à genoux puis face contre terre).

**Propres à ce monstre :** Spécifique : coup de forge (onde d'ombre).

## Sources dans les textes du jeu

- *(source)* Aucune description existante : proposition entière, reliée aux sceaux noirs.

## Références à étudier

Anatomie du gorille (proportions de bras), bodybuilders (trapèzes), cornes de mouflon et de koudou.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
