# Varkharys, le Dévoreur de soleils

`boss_varkharys` · famille **DRAGON** (Dragons) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Varkharys, le Dévoreur de soleils |
| Famille | DRAGON — Dragons |
| Morphologie | quadrupède ailé (hexapode : 4 pattes + 2 ailes) |
| Biome d'origine | Cratère de Cendrefeu (160, 95) |
| Rôle | dragon légendaire ; 150000 PV, 260 dégâts, élément feu |
| Taille | 3,6 m |
| Poids estimé | 18 t |
| Danger visuel | ultime (dragon légendaire) |

**Silhouette et posture.** Dragon solaire long et élancé, 3,6 m au garrot, 16 m de long, 22 m d'envergure. Crête dorsale en rayons, ailes larges qui forment un disque quand il plane au-dessus du héros.

**Ce qui le distingue de sa famille :**

- Couronne de 9 cornes en soleil
- Ailes qui s'illuminent à contre-jour
- Gorge qui s'allume avant le rayon solaire

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | rouge cuivré #9A3A1E |
| Couleur secondaire | or #D89A2A |
| Zones ventrales | jaune pâle #F0D48A |
| Extrémités | brun brûlé #4A1E10 |
| Yeux | blanc solaire #FFF8E0 |
| Griffes | noir #141010 |
| Cornes | or vieilli #C8902E |
| Parties lumineuses | cœur solaire #FFD24A |
| Marques, cicatrices, motifs | écailles brûlées #2A1A14 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête étroite, couronne de 9 cornes rayonnantes autour de la nuque (évoque un soleil) |
| Yeux | blancs aveuglants, sans pupille |
| Mâchoire et dentition | gorge qui rougeoie à travers les écailles du cou |
| Cou et colonne | long (7 vertèbres visibles), en S |
| Cage thoracique | profond, sternum en carène pour les muscles du vol |
| Abdomen | plaques ventrales transversales |
| Épaules | deux ceintures distinctes, masse énorme au départ des ailes |
| Bras et avant-bras | pattes avant puissantes |
| Mains et doigts | 4 doigts griffus |
| Bassin | large |
| Cuisses | musculeuses |
| Jambes | digitigrades |
| Pieds | 4 orteils, ergot arrière |
| Griffes | noires, 30 cm |
| Queue | terminée par une palme de plaques en éventail |
| Ailes | membrane orange translucide, très large, bord lisse |
| Cornes | 9 cornes dorées rayonnantes |

## 4. Matières

Grandes écailles cuivrées à reflets métalliques (metallic 0,3), membranes à forte transmission (0,45) qui laissent passer la lumière du soleil, gorge émissive.

**Base de famille :** Écailles en 3 niveaux : grandes plaques dorsales sculptées, écailles moyennes en alpha, micro-écailles en normal map de détail. Ventre en plaques lisses. Membranes translucides (transmission 0,2).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_dragon_L/M/S, PLAQUE_ventrale, MEMBRANE_veines, CORNE_annelée), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête haute, yeux mi-clos, chaleur qui ondule |
| Agressif | cornes qui s'illuminent, gueule qui fume |
| Attaque | gueule ouverte, rayon blanc |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,6 m |
| Longueur du corps | 16 m |
| Largeur épaules / torse | 2,93 m |
| Envergure | 22 m |
| Longueur de la queue | 7,31 m |
| Longueur des membres | 2,7 m |
| Taille de la tête | 1,57 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig dragon |
| Proportions | +12 % hauteur, cou +10 % |
| Géométrie | couronne, palme de queue, ailes larges |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** idle, marche, course, envol, vol battu, vol plané, piqué, atterrissage, morsure, griffes, coup de queue, souffle (feu/eau/foudre), rugissement, recul, retrait (pas de mort : le dragon se retire, décision du créateur).

**Propres à ce monstre :** Signature : Zénith, piqué solaire. Pas de mort : il se pose, sa lumière s'éteint, il se retire et remercie (décision du créateur).

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Descend du soleil, d'abord une ombre au sol |
| Effets visuels | Ondes de chaleur, sol brûlant, trois ombres refuges |
| Moment signature | Zénith : ailes déployées en disque devant le soleil |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Statistiques et attaques : DRAGONS_LEGENDAIRES.md (proposition). Faiblesse glace. Se retire et remercie après le combat.
- `**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distan`
- `- Boss 022 Varkharys (arc 15, débloque l'épreuve du volcan), 023 Néragor (arc 15, débloque le seuil) et 024 Tharz'ul (arc 16, débloque les trois clans). Quêtes secondaires obligatoires données par Maître Odran. Détail et points à trancher : DRAGONS_LEGENDAIRES.md (PROPOSITION).`
- `**Existant [ÉTABLI] :** les trois lumières (Glaçâme, Sable Rouge, Forêt Astrale), Maître Odran, Ysgarath (négociation, décision créateur 02/12), épreuves Q067–Q071, dragons Varkharys et Néragor (obligatoires, texte PROPOSITION), seuil du Monde des Dragons (Q072).`
- `- **Dragons :** dr_varkharys (150 000 PV) et dr_neragor (165 000 PV) sont déclarés « difficulté ultime » : leurs PV seront **recalculés pour le niveau recommandé** (80 / 88) selon la durée cible (voir conventions), et non conservés aveuglément.`

## Références à étudier

Crocodile du Nil (écailles, plaques), varan de Komodo (démarche), chauve-souris et ptérosaures (aile), aigle (atterrissage), cheval (masse des épaules).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
