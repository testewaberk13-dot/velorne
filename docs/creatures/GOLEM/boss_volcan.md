# Ignaroth, gardien de braise

`boss_volcan` · famille **GOLEM** (Golems et élémentaires) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Ignaroth, gardien de braise |
| Famille | GOLEM — Golems et élémentaires |
| Morphologie | humanoïde massif construit (rigide) |
| Biome d'origine | Cratère de Cendrefeu (arc 5) |
| Rôle | boss ; 10500 PV, 82 dégâts, élément feu |
| Taille | 4 m |
| Poids estimé | 15 t |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Gardien de braise de 4 m portant une enclume enchaînée dans le dos ; forgeron-golem.

**Ce qui le distingue de sa famille :**

- Enclume d'Ignaroth (source)
- Forge dans le ventre
- Chaînes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | fonte #3A3230 |
| Couleur secondaire | rouge braise #B03A10 |
| Extrémités | noir #141210 |
| Yeux | jaune #FFD060 |
| Parties lumineuses | forge #FF7A1A |
| Marques, cicatrices, motifs | chaînes #6A6A6A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | bloc sans cou, fente horizontale pour les yeux |
| Yeux | lueur de cœur, sans globe |
| Mâchoire et dentition | absente ou bloc inférieur mobile |
| Cage thoracique | forge ouverte dans le ventre |
| Abdomen | étranglement de petits blocs |
| Épaules | énormes rochers |
| Bras et avant-bras | avant-bras en enclume |
| Mains et doigts | 3 doigts épais + pouce |
| Bassin | bloc large |
| Jambes | courtes, piliers |
| Pieds | socles plats |

## 4. Matières

Fonte (metallic 0,8, roughness 0,6) noircie, braises émissives dans les joints, forge du ventre en émission animée, chaînes en acier rouillé, enclume en fer poli sur la face de frappe.

**Base de famille :** Pierre/minéral/métal selon l'individu ; fissures sculptées (Crease + Scrape), arêtes usées (masque de courbure), émission dans les fissures pour les élémentaires.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PIERRE_fissure, PIERRE_éclat, MÉTAL_rivet, CRISTAL_facette, MAGMA_croûte), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile dans la lave |
| Agressif | le ventre-forge s'allume |
| Attaque | enclume abattue |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4 m |
| Longueur du corps | 1,57 m |
| Largeur épaules / torse | 2,29 m |
| Longueur des membres | 1,86 m |
| Taille de la tête | 0,64 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig |
| Proportions | ×1,4 |
| Géométrie | enclume, forge |
| Accessoires | enclume |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle (pulsation du cœur), marche lourde (sol qui tremble), frappe double poing, onde de choc, charge, recul (blocs qui se décalent), mort (effondrement en blocs).

**Propres à ce monstre :** Signature : frappe d'enclume.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Se lève du lit de lave |
| Effets visuels | Braises, coulées |
| Moment signature | Enclume abattue au sol |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : « enclume d'Ignaroth » (sceau porté comme un don).
- `if (st === 0 && G.flags.dead_boss_volcan) return dialog(n.name, "Depuis qu'Ignaroth est tombé, la montagne respire autrement. Au cœur du cratère, sur le grand plateau à l'est de la coulée, j'ai vu une coquille rouge battre comme un cœur. Un œuf de dragon. Rapporte-le-moi : ma forge est le seul foyer`
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** Kaïra (gardienne de la forge), Dorn (contremaître qui a caché un accident), Pyra (technicienne/marchande), Ember (maître runique ; apprenti vengeur selon la bible, CHOIX n° 94), conduite fendue, marteau perdu, traces dans la scorie, Fendeur de basalte (facultatif), noms effac`
- `**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distan`

## Références à étudier

Éboulis et falaises de basalte, statues anciennes, forges et fonte en fusion, géodes de quartz.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
