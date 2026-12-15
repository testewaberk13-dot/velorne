# Gorvak, golem-roi des forges

`boss_monts` · famille **GOLEM** (Golems et élémentaires) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gorvak, golem-roi des forges |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Monts de Fer (arc 12) |
| Rôle | boss ; 24150 PV, 110 dégâts |
| Taille | 4,4 m |
| Poids estimé | 25 t |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Gorvak, golem-roi des forges : golem de 4,4 m, corps de machine de forge (soufflet sur la poitrine), couronne de rivets, sceau-rivet planté au milieu du front.

**Ce qui le distingue de sa famille :**

- Sceau-rivet sur le front (source)
- Couronne de rivets
- Soufflet de forge sur la poitrine

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | fer #3A3C40 |
| Couleur secondaire | or #C8A050 |
| Extrémités | noir #141618 |
| Yeux | orange #FF9030 |
| Parties lumineuses | foyer #FF7020 |
| Marques, cicatrices, motifs | sceau #8A5AC0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | couronne en rivets |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | soufflet de forge |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | longs, poings-masses |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Fer riveté (metallic 1, roughness 0,5), or de la couronne usé sur les rivets, soufflet en cuir craquelé qui se gonfle (morph), sceau-rivet en obsidienne violette émissive.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | le soufflet respire lentement |
| Agressif | le foyer s'allume |
| Attaque | souffle de forge |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4,4 m |
| Longueur du corps | 1,73 m |
| Largeur épaules / torse | 2,51 m |
| Longueur des membres | 2,04 m |
| Taille de la tête | 0,71 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,6 |
| Géométrie | couronne, soufflet |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Signature : souffle de forge.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Trône-forge qui se lève |
| Effets visuels | Vapeur |
| Moment signature | Souffle de forge |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « piste vers Gorvak (sceau-rivet) ».
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** retour aux Plaines, tournoi d'Iséria, rival récurrent (sans nom), fragment de Couronne volé pendant la finale, piste vers la Forêt de Cristal (quatre notes des sylphes) et vers Gorvak (sceau-rivet), boss Gorvak (24 150 PV), péage de fer (q032), harpies (q029). Theryn construi`
- ` 12  Le tournoi des peuples libres  Plaines d'Or, Arène des Échos  Retour aux Plaines, tournoi d'Iséria, rival récurrent, fragment de Couronne volé pendant la finale, piste vers la Forêt de Cristal (quatre notes des sylphes) et vers Gorvak (sceau-rivet).  PROPOSITION `
- `- q029 (8 harpies), q032 (péage ; **déplacée** vers l'arc 8–10, niveau 38). **Dépendances :** M1→M2→M3→(M4,M5)→M6. **Vérification :** rival non nommé ✔ ; fragment volé ✔ ; Gorvak sceau-rivet ✔.`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
