# Ours des glaces

`ours_glace` · famille **BETE_GEANTE** (Bêtes géantes du Nord) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ours des glaces |
| Famille | BETE_GEANTE — Bêtes géantes du Nord |
| Morphologie | quadrupède massif (plantigrade) avec variante bipède |
| Biome d'origine | Fjord des Baleines, Pics de Givrenuit |
| Rôle | chargeur (fonce au contact) ; 2200 PV, 104 dégâts |
| Taille | 1,6 m |
| Poids estimé | 900 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Ours polaire de base, encore plus massif, des plaques de glace soudées à la fourrure des épaules et du dos.

**Ce qui le distingue de sa famille :**

- Plaques de glace sur les épaules et le dos
- Stalactites sous le ventre qui tintent
- Museau noir, seule partie sombre

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc crème #EEE9DC |
| Couleur secondaire | gris-bleu #A9B8C6 |
| Zones ventrales | blanc jauni #E2D7BF |
| Extrémités | noir peau #1E2024 |
| Yeux | noir #121316 |
| Griffes | gris-noir #2C2E32 |
| Marques, cicatrices, motifs | glace translucide bleue #9FD3F0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | large et bombé, museau court et carré |
| Yeux | petits, enfoncés, très écartés |
| Mâchoire et dentition | puissante, canines de 8 cm |
| Cou et colonne | presque absent, noyé dans la bosse |
| Cage thoracique | tonneau, plus large que haut |
| Abdomen | lourd, suspendu |
| Épaules | bosse couverte de plaques de glace |
| Bras et avant-bras | avant-bras courts et épais |
| Mains et doigts | pattes larges, 5 doigts |
| Bassin | plus bas que le garrot |
| Cuisses | massives |
| Jambes | courtes |
| Pieds | larges, poils entre les coussinets |
| Griffes | longues (12 cm), recourbées, non rétractiles |
| Queue | moignon caché dans la fourrure |
| Appendices particuliers | stalactites de glace sous le ventre |

## 4. Matières

Fourrure longue (cartes 12 cm), glace en mesh séparé : transmission 0,5, IOR 1,31, bulles internes en alpha.

**Base de famille :** Fourrure longue et dense par cartes de poils ; givre accroché aux pointes par masque de courbure (vertex color) ; peau nue gris-noir sur museau et paumes.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_long_A/B, GIVRE_cristaux, PEAU_plantaire), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête basse qui se balance |
| Agressif | se dresse, gueule ouverte |
| Attaque | se laisse retomber de tout son poids |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,6 m |
| Longueur du corps | 2,9 m |
| Largeur épaules / torse | 1,1 m |
| Longueur de la queue | 0,2 m |
| Longueur des membres | 1 m |
| Taille de la tête | 0,55 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout le corps de base |
| Proportions | aucune |
| Géométrie | plaques de glace et stalactites ajoutées |
| Accessoires | aucun |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle, marche quadrupède, course (amble), dressé, coup de patte, double frappe dressé, charge, rugissement, recul, mort.

**Propres à ce monstre :** Partagées avec la famille. Spécifique : secoue la glace (onde de froid).

## Sources dans les textes du jeu

- *(source)* Élite de zone des Pics de Givrenuit (bestiaire de l'arc 3).
- `**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.`
- `- *I — L'avalanche (220,60) :* déblayer (inspect répété) ; ours des glaces élite attiré (2 200 PV, balayage de patte, lent mais lourd) : **combat de zone** avec 2 pylônes d'abri.`

## Références à étudier

Ursus maritimus et Ursus arctos (anatomie, démarche plantigrade), loup arctique pour Kragh, guerriers vikings et capes de fourrure pour Hrafn.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
