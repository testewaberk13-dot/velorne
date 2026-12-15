# Hrafn, roi des pillards du fjord

`boss_fjord` · famille **BETE_GEANTE** (Bêtes géantes du Nord) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Hrafn, roi des pillards du fjord |
| Famille | BETE_GEANTE — Bêtes géantes du Nord |
| Morphologie | quadrupède massif (plantigrade) avec variante bipède |
| Biome d'origine | Fjord des Baleines |
| Rôle | boss ; 34500 PV, 134 dégâts, élément glace |
| Taille | 3,4 m |
| Poids estimé | 600 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Pillard géant bipède de 3,4 m, mi-homme mi-bête, couvert d'une peau d'ours entière dont la tête lui sert de casque. Silhouette en triangle (épaules énormes, jambes courtes).

**Ce qui le distingue de sa famille :**

- Tête d'ours portée en casque
- Corbeaux tatoués sur le bras (Hrafn = corbeau)
- Hache à deux mains de 1,8 m

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | brun ours #5A4636 |
| Couleur secondaire | rouge rouille #8E3B22 |
| Zones ventrales | peau tannée #B08868 |
| Extrémités | fourrure grise #7B7C7E |
| Yeux | gris acier #8C98A6 |
| Marques, cicatrices, motifs | tatouages bleu-noir #23324A, suie #1A1A1A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage humain barbu sous la gueule d'ours |
| Yeux | gris acier, peints de suie |
| Mâchoire et dentition | puissante, canines de 8 cm |
| Cou et colonne | presque absent, noyé dans la bosse |
| Cage thoracique | tonneau, plus large que haut |
| Abdomen | lourd, suspendu |
| Épaules | bosse musculaire au-dessus des omoplates |
| Bras et avant-bras | un bras gauche couvert de tatouages de corbeaux |
| Mains et doigts | 5 doigts, bagues de fer |
| Bassin | plus bas que le garrot |
| Cuisses | massives |
| Jambes | courtes |
| Pieds | bottes de fourrure |
| Griffes | longues (12 cm), recourbées, non rétractiles |
| Queue | moignon caché dans la fourrure |

## 4. Matières

Peau d'ours portée (cartes longues), cuir huilé, fer martelé, peau humaine burinée avec pores et rides ; tresses de barbe en mesh.

**Base de famille :** Fourrure longue et dense par cartes de poils ; givre accroché aux pointes par masque de courbure (vertex color) ; peau nue gris-noir sur museau et paumes.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_long_A/B, GIVRE_cristaux, PEAU_plantaire), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | mâchoire serrée, regard au loin |
| Agressif | cri de guerre, barbe tressée qui bat |
| Attaque | grimace de rage, suie qui coule |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,4 m |
| Longueur du corps | 1 m |
| Largeur épaules / torse | 1,6 m |
| Longueur des membres | 2,12 m |
| Taille de la tête | 1,17 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig humanoïde partagé avec la famille via retargeting |
| Proportions | bipède permanent |
| Géométrie | maillage entièrement nouveau (le loup de base n'est pas utilisé) |
| Accessoires | hache, peau d'ours, bagues |
| Motifs de texture | tatouages |

## 8. Animations

**Partagées avec la famille :** idle, marche quadrupède, course (amble), dressé, coup de patte, double frappe dressé, charge, rugissement, recul, mort.

**Propres à ce monstre :** Spécifiques : moulinet de hache, cri qui appelle les pillards, coup d'épaule.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Descend d'un drakkar échoué entouré de ses pillards |
| Effets visuels | Vapeur de souffle, éclats de glace à chaque coup |
| Moment signature | Coup de hache qui fend la banquise |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Proposition : la fiche technique le range avec les bêtes (apparence « wolf_brute »), mais son nom (« roi des pillards ») fait de lui un humain. Proposition : berserker vêtu d'une bête.
- `"name": "Hrafn, roi des pillards du fjord",`

## Références à étudier

Ursus maritimus et Ursus arctos (anatomie, démarche plantigrade), loup arctique pour Kragh, guerriers vikings et capes de fourrure pour Hrafn.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
