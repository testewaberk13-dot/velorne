# Gardien de Glaçâme

`gardien_givre` · famille **BETE_GEANTE** (Bêtes géantes du Nord) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gardien de Glaçâme |
| Famille | BETE_GEANTE — Bêtes géantes du Nord |
| Morphologie | quadrupède massif (plantigrade) avec variante bipède |
| Biome d'origine | Sanctuaire de Glaçâme (première lumière, arc 15) |
| Rôle | chargeur (fonce au contact) ; 42000 PV, 175 dégâts, élément glace |
| Taille | 2,6 m |
| Poids estimé | 2,5 t |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Bête de glace et d'os semi-quadrupède de 2,6 m : corps d'ours, tête de cerf sans peau, ramure de cristal.

**Ce qui le distingue de sa famille :**

- Ramure de glace géante
- Poitrine ouverte avec la lumière de Glaçâme
- Runes gravées sur le crâne

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc bleuté #DCEAF5 |
| Couleur secondaire | bleu profond #3B6E9E |
| Zones ventrales | gris os #CFC8BA |
| Extrémités | bleu nuit #1F3550 |
| Yeux | blanc lumineux #F2FBFF |
| Griffes | os jauni #BFB49C |
| Cornes | glace cristalline #BEE6FF |
| Parties lumineuses | lueur cyan #7FE3FF |
| Marques, cicatrices, motifs | runes gravées #5FA8D8 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne de cervidé nu, blanc |
| Yeux | petits, enfoncés, très écartés |
| Mâchoire et dentition | puissante, canines de 8 cm |
| Cou et colonne | presque absent, noyé dans la bosse |
| Cage thoracique | cage thoracique ouverte où brille la lumière de Glaçâme |
| Abdomen | lourd, suspendu |
| Épaules | bosse musculaire au-dessus des omoplates |
| Bras et avant-bras | avant-bras courts et épais |
| Mains et doigts | pattes larges, 5 doigts |
| Bassin | plus bas que le garrot |
| Cuisses | massives |
| Jambes | pattes avant longues (posture de gorille) |
| Pieds | plantigrades, voûte plantaire nue |
| Griffes | longues (12 cm), recourbées, non rétractiles |
| Queue | aucune |
| Cornes | ramure de glace à 12 pointes, 1,8 m d'envergure |

## 4. Matières

Fourrure glacée figée (cartes rigides), os nu (alpha OS_pores), cristal de glace (transmission 0,6, dispersion), lumière émissive dans la poitrine.

**Base de famille :** Fourrure longue et dense par cartes de poils ; givre accroché aux pointes par masque de courbure (vertex color) ; peau nue gris-noir sur museau et paumes.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_long_A/B, GIVRE_cristaux, PEAU_plantaire), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête immobile, buée bleue |
| Agressif | ramure baissée comme une lance |
| Attaque | rugissement silencieux, cristaux qui vibrent |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,6 m |
| Longueur du corps | 4,71 m |
| Largeur épaules / torse | 1,79 m |
| Envergure | 1,8 m |
| Longueur de la queue | 0,33 m |
| Longueur des membres | 1,62 m |
| Taille de la tête | 0,89 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig de la famille |
| Proportions | +60 % de hauteur |
| Géométrie | tête, ramure et cage ouverte entièrement nouvelles |
| Accessoires | runes |
| Motifs de texture | lumière interne |

## 8. Animations

**Partagées avec la famille :** idle, marche quadrupède, course (amble), dressé, coup de patte, double frappe dressé, charge, rugissement, recul, mort.

**Propres à ce monstre :** Signature : cercle de gel (frappe la ramure au sol). Gardien d'une épreuve : pas de mort, il se fige en statue.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Apparaît depuis une statue de glace qui craque |
| Effets visuels | Cercle de gel au sol, éclats qui gravitent |
| Moment signature | Ramure plantée dans le sol, la lumière quitte sa poitrine quand il est vaincu |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- `1. Vaincre : Vaincre le Gardien de Glaçâme — 1 × gardien_givre (apparition gardien_givre)`
- `"texte": "Vaincre le Gardien de Glaçâme",`

## Références à étudier

Ursus maritimus et Ursus arctos (anatomie, démarche plantigrade), loup arctique pour Kragh, guerriers vikings et capes de fourrure pour Hrafn.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
