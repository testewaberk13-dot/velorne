# Tharz'ul, le Briseur des cieux

`boss_tharzul` · famille **DRAGON** (Dragons) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Tharz'ul, le Briseur des cieux |
| Famille | DRAGON — Dragons |
| Morphologie | quadrupède ailé (hexapode : 4 pattes + 2 ailes) |
| Biome d'origine | Îles flottantes d'Aether (147, 384) |
| Rôle | dragon légendaire ; 175000 PV, 270 dégâts, élément foudre |
| Taille | 3,2 m |
| Poids estimé | 12 t |
| Danger visuel | ultime (dragon légendaire) |

**Silhouette et posture.** Dragon d'orage très ailé : corps fin, 4 ailes (2 grandes, 2 petites arrière), 26 m d'envergure. Le plus léger et le plus aérien des trois.

**Ce qui le distingue de sa famille :**

- Quatre ailes
- Cornes en fourche qui attirent la foudre
- Nervures lumineuses dans les ailes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris orage #4A5260 |
| Couleur secondaire | bleu électrique #3A6AD8 |
| Zones ventrales | blanc nuageux #DCE2EA |
| Extrémités | anthracite #22262E |
| Yeux | bleu blanc #CFE8FF |
| Griffes | argent #B8C0CC |
| Cornes | argent #C8D0DC |
| Parties lumineuses | arcs électriques #8FD8FF |
| Marques, cicatrices, motifs | nervures lumineuses #5AB0FF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête effilée, mâchoire fine |
| Yeux | fente verticale, paupière nictitante |
| Mâchoire et dentition | longue, deux rangées de dents irrégulières |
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
| Queue | fine, avec un fouet de plaques conductrices |
| Ailes | 4 ailes : paire principale 26 m, paire arrière 9 m |
| Cornes | 2 cornes en fourche qui conduisent la foudre |

## 4. Matières

Écailles fines (micro-écailles en normal), membranes semi-opaques grises, nervures émissives qui suivent les os des ailes.

**Base de famille :** Écailles en 3 niveaux : grandes plaques dorsales sculptées, écailles moyennes en alpha, micro-écailles en normal map de détail. Ventre en plaques lisses. Membranes translucides (transmission 0,2).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_dragon_L/M/S, PLAQUE_ventrale, MEMBRANE_veines, CORNE_annelée), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | en vol stationnaire, regard en bas |
| Agressif | arcs entre les cornes |
| Attaque | gueule ouverte, foudre |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,2 m |
| Longueur du corps | 13 m |
| Largeur épaules / torse | 2,6 m |
| Envergure | 26 m |
| Longueur de la queue | 6,5 m |
| Longueur des membres | 2,4 m |
| Taille de la tête | 1,4 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig dragon + 2 ailes |
| Proportions | corps −20 % de masse |
| Géométrie | paire d'ailes arrière, cornes en fourche |
| Accessoires | — |
| Motifs de texture | nervures |

## 8. Animations

**Partagées avec la famille :** idle, marche, course, envol, vol battu, vol plané, piqué, atterrissage, morsure, griffes, coup de queue, souffle (feu/eau/foudre), rugissement, recul, retrait (pas de mort : le dragon se retire, décision du créateur).

**Propres à ce monstre :** Signature : Jugement (foudre au sol), vent tournant. Garde ses distances.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Sort des nuages d'orage, foudre en arrière-plan |
| Effets visuels | Paratonnerres au sol, vent, éclairs en chaîne |
| Moment signature | Foudre qui frappe ses propres cornes avant le souffle |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Bible 16.24 : la tempête qui coupe les routes aériennes, c'est Tharz'ul. Faiblesse terre.
- `**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distan`
- `- Boss 022 Varkharys (arc 15, débloque l'épreuve du volcan), 023 Néragor (arc 15, débloque le seuil) et 024 Tharz'ul (arc 16, débloque les trois clans). Quêtes secondaires obligatoires données par Maître Odran. Détail et points à trancher : DRAGONS_LEGENDAIRES.md (PROPOSITION).`
- `**Existant [ÉTABLI] :** clans du silence, de la mémoire et de la révélation ; créature du passage ancien (trois issues) ; mémoires d'Aether et de Nyx (lampe d'Azhar) ; Couronne d'Aube ; Gardiens et Veilleurs ; lieu de mémoire ; Tharz'ul (obligatoire).`
- `"arg": "Tharz'ul vaincu — Tharz'ul se pose enfin. « Le ciel s'est tu. Je t'en remercie, et mes frères aussi. » Il remonte au-dessus des nuages ; le vent d'Aether retombe et les routes aériennes se rouvrent."`

## Références à étudier

Crocodile du Nil (écailles, plaques), varan de Komodo (démarche), chauve-souris et ptérosaures (aile), aigle (atterrissage), cheval (masse des épaules).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
