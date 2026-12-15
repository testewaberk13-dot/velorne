# Dragon du seuil

`dragon_seuil` · famille **DRAGON** (Dragons) · élite

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Dragon du seuil |
| Famille | DRAGON — Dragons |
| Morphologie | quadrupède ailé (hexapode : 4 pattes + 2 ailes) |
| Biome d'origine | Seuil du Monde des Dragons (q072) |
| Rôle | combattant au corps à corps ; 90000 PV, 230 dégâts, élément feu |
| Taille | 2,6 m |
| Poids estimé | 9 t |
| Danger visuel | élevé (élite) |

**Silhouette et posture.** Dragon gardien plus petit que les trois frères (2,6 m au garrot), trapu, couvert de plaques comme une forteresse ; vole peu.

**Ce qui le distingue de sa famille :**

- Front en bélier gravé de runes
- Queue en massue
- Plaques comme une muraille

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | pierre rouge #7A3A2A |
| Couleur secondaire | basalte #3A3230 |
| Zones ventrales | ocre #B08A5A |
| Extrémités | noir #181414 |
| Yeux | orange #FF9A3A |
| Griffes | noir #121010 |
| Cornes | os gris #A89C8C |
| Parties lumineuses | souffle #FF7A2A |
| Marques, cicatrices, motifs | runes du seuil #E8B060 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête massive, front en bélier |
| Yeux | fente verticale, paupière nictitante |
| Mâchoire et dentition | longue, deux rangées de dents irrégulières |
| Cou et colonne | long (7 vertèbres visibles), en S |
| Cage thoracique | profond, sternum en carène pour les muscles du vol |
| Abdomen | plaques ventrales transversales |
| Épaules | plaques d'armure naturelles |
| Bras et avant-bras | pattes avant puissantes |
| Mains et doigts | 4 doigts griffus |
| Bassin | large |
| Cuisses | musculeuses |
| Jambes | digitigrades |
| Pieds | 4 orteils, ergot arrière |
| Griffes | noires, 30 cm |
| Queue | massue osseuse |
| Ailes | ailes courtes et épaisses |
| Cornes | variables par individu |

## 4. Matières

Plaques rocheuses (alpha PIERRE + ÉCAILLE_L), runes gravées émissives sur le front.

**Base de famille :** Écailles en 3 niveaux : grandes plaques dorsales sculptées, écailles moyennes en alpha, micro-écailles en normal map de détail. Ventre en plaques lisses. Membranes translucides (transmission 0,2).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_dragon_L/M/S, PLAQUE_ventrale, MEMBRANE_veines, CORNE_annelée), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | couché devant le seuil |
| Agressif | se dresse, runes allumées |
| Attaque | souffle du seuil |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,6 m |
| Longueur du corps | 11 m |
| Largeur épaules / torse | 2,11 m |
| Envergure | 12 m |
| Longueur de la queue | 4,5 m |
| Longueur des membres | 1,95 m |
| Taille de la tête | 1,14 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig dragon |
| Proportions | ×0,8, plus trapu |
| Géométrie | plaques, massue de queue, ailes courtes |
| Accessoires | — |
| Motifs de texture | runes |

## 8. Animations

**Partagées avec la famille :** idle, marche, course, envol, vol battu, vol plané, piqué, atterrissage, morsure, griffes, coup de queue, souffle (feu/eau/foudre), rugissement, recul, retrait (pas de mort : le dragon se retire, décision du créateur).

**Propres à ce monstre :** Signature : souffle du seuil. Combat après la négociation (décision du créateur).

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Statue qui s'anime devant la porte |
| Effets visuels | Poussière de pierre, runes |
| Moment signature | Souffle qui trace une ligne de feu devant la porte |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* « Gardien ultime du seuil » ; mécanique : souffle du seuil.
- `**Bestiaire :** gardiens de Glaçâme 42 000, Sable Rouge 46 000, Âmes 50 000, Volcan 54 000, Astres 58 000 ; dragon du seuil 90 000 ; Varkharys 150 000 ; Néragor 165 000.`
- `6. **Le « Dragon du seuil »** de jeu3d (q072) reste un combat, après la négociation. Décision du créateur (02/12).`
- `- *II — Le dragon du seuil (90 000 PV) :* « gardien ultime du seuil » ; mécanique : souffle du seuil.`

## Références à étudier

Crocodile du Nil (écailles, plaques), varan de Komodo (démarche), chauve-souris et ptérosaures (aile), aigle (atterrissage), cheval (masse des épaules).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
