# Nyrathos, rejeton de Nyx

`boss_corrompues` · famille **DEMON_BRUTE** (Démons brutes) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Nyrathos, rejeton de Nyx |
| Famille | DEMON_BRUTE — Démons brutes |
| Morphologie | humanoïde massif |
| Biome d'origine | Confins du Premier Souffle (le Foyer) |
| Rôle | boss ; 64000 PV, 154 dégâts, élément ombre |
| Taille | 4,8 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Nyrathos, rejeton de Nyx : masse de 4,8 m qui change de forme selon ses quatre phases (le Voilé, puis deux formes intermédiaires, puis le Sans-Visage). La base est le démon brute, mais il doit sembler fait de ce que les sceaux ont retenu.

**Ce qui le distingue de sa famille :**

- Sceaux noirs fissurés partout sur le corps
- Forme qui change à chaque phase
- Forme finale sans visage

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | noir violacé #0A080C |
| Couleur secondaire | violet de Nyx #5A2A8A |
| Zones ventrales | gris de cendre #4A4650 |
| Extrémités | noir #050406 |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | lumière contraire #E0C0FF / ombre #3A1A5A |
| Marques, cicatrices, motifs | sceaux fissurés #8A60C0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | phase I : voile ; phase IV : visage lisse sans traits |
| Yeux | petits, profondément enfoncés, lueur interne |
| Mâchoire et dentition | prognathe, crocs inférieurs qui dépassent |
| Cou et colonne | court, noyé dans les trapèzes |
| Cage thoracique | sceaux noirs incrustés partout, fissurés |
| Abdomen | dur, muscles visibles |
| Épaules | trapèzes monumentaux, dos voûté |
| Bras et avant-bras | nombre de bras variable (2 à 4) selon la phase |
| Mains et doigts | 4 doigts griffus, paume épaisse |
| Bassin | étroit par rapport au torse |
| Cuisses | épaisses |
| Jambes | courtes, arquées |
| Pieds | digitigrades, 3 orteils griffus |
| Griffes | épaisses, noircies |
| Cornes | 2 cornes vrillées vers l'arrière |
| Appendices particuliers | filaments d'ombre qui le relient au sol |

## 4. Matières

Matériau d'ombre changeant (bruit animé), sceaux en obsidienne fissurée, alternance lumière/ombre par paramètre de phase.

**Base de famille :** Peau épaisse et craquelée (rugosité 0,75), plaques kératinisées sur les avant-bras et les épaules, sous-surface rouge sombre dans les fissures.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PEAU_démon_craquelée, CORNE_annelée, CICATRICE_brûlure, PLAQUE_kératine), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | phase I : voilé, immobile |
| Agressif | phases II-III : bouches multiples |
| Attaque | phase IV : visage lisse |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4,8 m |
| Longueur du corps | 1,8 m |
| Largeur épaules / torse | 2,4 m |
| Longueur des membres | 2,4 m |
| Taille de la tête | 0,76 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig démon brute |
| Proportions | ×2 |
| Géométrie | quatre maillages de phase (morphs + remplacement) |
| Accessoires | — |
| Motifs de texture | sceaux |

## 8. Animations

**Partagées avec la famille :** idle voûté, marche lourde, course (appui des mains au sol), frappe en marteau, balayage, saisie, rugissement, recul, mort (à genoux puis face contre terre).

**Propres à ce monstre :** Signature : alternance lumière/ombre, « tenir ensemble » en phase IV.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Se forme à partir des ombres du Foyer, sceaux qui convergent |
| Effets visuels | Alternance lumière/ombre, trois piliers |
| Moment signature | Passage au Sans-Visage |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Origine proposée : l'effet des sceaux noirs, pas Nyx elle-même (« rejeton » = sous-produit). Rapport avec le Sans-Nom : non tranché.
- `**Méthode :** PV = DPS_de_référence(niveau recommandé) × durée_cible × part_de_temps_où_le_boss_est_touchable. Le DPS de référence se **mesure au test** (aucun chiffre inventé ici). Durées cibles [PROPOSITION] : boss d'arc 4–6 min (arcs 2–6), 6–9 min (arcs 7–14), 9–14 min (dragons, Nyrathos). Mécani`
- `**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distan`
- `**Origine proposée (à valider) :** Nyrathos est l'**effet** des sceaux noirs, pas Nyx elle-même. Chaque sceau retenait une part de « ce qui se transforme » ; accumulée aux Terres Corrompues, cette part a pris corps. « Rejeton » = sous-produit, pas descendant. **Rapport avec le Sans-Nom : non tranché`
- `- Révélations dans l'ordre ✔ ; points À ARBITRER laissés ouverts ✔ ; Nyrathos cohérent ✔ ; région inédite sans modifier l'existant ✔ ; coordonnées de données (Terres Corrompues, choix à (262,414)) à **déplacer dans les Confins** à l'intégration (changement de données à valider) ✔.`

## Références à étudier

Anatomie du gorille (proportions de bras), bodybuilders (trapèzes), cornes de mouflon et de koudou.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
