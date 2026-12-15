# Sirène des brumes

`sirene_brume` · famille **SIRENE** (Sirènes) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Sirène des brumes |
| Famille | SIRENE — Sirènes |
| Morphologie | hybride aquatique (humanoïde à queue de poisson) |
| Biome d'origine | Côte des Épaves, Marais |
| Rôle | lanceur de sorts à distance ; 280 PV, 32 dégâts, élément eau |
| Taille | 2 m |
| Poids estimé | 85 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Sirène des brumes : pâle, presque grise, voilée d'une brume qui la cache à moitié, queue gris argent.

**Ce qui le distingue de sa famille :**

- Voile de brume
- Queue gris argent
- Visage à moitié caché

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc gris #D8DCDC |
| Couleur secondaire | gris #8A9090 |
| Yeux | blanc #FFFFFF |
| Parties lumineuses | brume #E8ECEC |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage fin, pommettes hautes |
| Yeux | grands, iris lumineux, troisième paupière |
| Mâchoire et dentition | fine, dents pointues derrière les lèvres |
| Cou et colonne | long, ouïes sur les côtés |
| Cage thoracique | buste fin, côtes discrètes |
| Abdomen | écailles qui montent jusqu'au nombril |
| Bras et avant-bras | longs, palmures entre les doigts |
| Mains et doigts | doigts longs palmés |
| Queue | musculeuse, écailles fines |
| Appendices particuliers | nageoires dorsale et caudale membraneuses |

## 4. Matières

Peau pâle sans brillance, brume en particules, écailles argentées.

**Base de famille :** Peau nacrée humide (clearcoat 0,8, sub-surface), écailles en dégradé, nageoires translucides (transmission 0,35).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_poisson, NAGEOIRE_rayons, PEAU_nacre), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile dans la brume |
| Agressif | sort de la brume |
| Attaque | chant |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2 m |
| Longueur du corps | 3 m |
| Largeur épaules / torse | 0,5 m |
| Longueur de la queue | 2,2 m |
| Longueur des membres | 0,75 m |
| Taille de la tête | 0,25 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement ondulant, chant (incantation), vague, plongée, recul, mort (dissolution en écume).

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.`

## Références à étudier

Poissons de récif (dégradés), danseuses (port de bras), Waterhouse et peintres préraphaélites (silhouettes).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
