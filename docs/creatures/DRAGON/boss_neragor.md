# Néragor, le Fléau des abysses

`boss_neragor` · famille **DRAGON** (Dragons) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Néragor, le Fléau des abysses |
| Famille | DRAGON — Dragons |
| Morphologie | quadrupède ailé (hexapode : 4 pattes + 2 ailes) |
| Biome d'origine | Archipel des Sirènes (33, 388) |
| Rôle | dragon légendaire ; 165000 PV, 250 dégâts, élément eau |
| Taille | 3 m |
| Poids estimé | 22 t |
| Danger visuel | ultime (dragon légendaire) |

**Silhouette et posture.** Dragon marin sans vol (fiche : fly 0), long et serpentin, 3,0 m au garrot, 20 m de long. Ailes réduites en nageoires, collerette d'épines.

**Ce qui le distingue de sa famille :**

- Photophores qui clignotent avant la plongée
- Collerette d'épines
- Ailes devenues nageoires

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | bleu abyssal #0E2A3E |
| Couleur secondaire | vert-bleu #1E5A5A |
| Zones ventrales | blanc nacré #D8E6E4 |
| Extrémités | noir bleuté #081820 |
| Yeux | noir à reflet bleu #1A3A5A |
| Griffes | os gris #8A9298 |
| Parties lumineuses | photophores #3AF0E0 |
| Marques, cicatrices, motifs | rayures sombres #06141E |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | large et plat, barbillons de 2 m, ouïes sur le cou |
| Yeux | grands, noirs avec reflet bleu (vision abyssale) |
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
| Queue | aplatie en rame, nageoire caudale verticale |
| Ailes | ailes atrophiées transformées en grandes nageoires pectorales |
| Cornes | variables par individu |
| Appendices particuliers | collerette d'épines reliées par une membrane |

## 4. Matières

Écailles humides (clearcoat 1, roughness 0,15), photophores émissifs le long des flancs, barbillons en chaînes dynamiques.

**Base de famille :** Écailles en 3 niveaux : grandes plaques dorsales sculptées, écailles moyennes en alpha, micro-écailles en normal map de détail. Ventre en plaques lisses. Membranes translucides (transmission 0,2).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_dragon_L/M/S, PLAQUE_ventrale, MEMBRANE_veines, CORNE_annelée), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | à demi immergé, seuls les yeux dépassent |
| Agressif | collerette déployée |
| Attaque | gueule ouverte, jet d'eau |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3 m |
| Longueur du corps | 20 m |
| Largeur épaules / torse | 2,44 m |
| Longueur de la queue | 8 m |
| Longueur des membres | 2,25 m |
| Taille de la tête | 1,31 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig dragon (os d'ailes réutilisés en nageoires) |
| Proportions | longueur +40 %, cou −15 % |
| Géométrie | ailes, queue et tête refaites |
| Accessoires | — |
| Motifs de texture | photophores |

## 8. Animations

**Partagées avec la famille :** idle, marche, course, envol, vol battu, vol plané, piqué, atterrissage, morsure, griffes, coup de queue, souffle (feu/eau/foudre), rugissement, recul, retrait (pas de mort : le dragon se retire, décision du créateur).

**Propres à ce monstre :** Signature : Plongée et surgissement, Tourbillon. Ondulation de nage.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Une colonne d'eau se soulève, puis la collerette |
| Effets visuels | Vagues en anneaux, tourbillon |
| Moment signature | Surgissement vertical sous le héros |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Faiblesse foudre, n'est jamais invincible même plongé (DRAGONS_LEGENDAIRES.md).
- `**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distan`
- `- Boss 022 Varkharys (arc 15, débloque l'épreuve du volcan), 023 Néragor (arc 15, débloque le seuil) et 024 Tharz'ul (arc 16, débloque les trois clans). Quêtes secondaires obligatoires données par Maître Odran. Détail et points à trancher : DRAGONS_LEGENDAIRES.md (PROPOSITION).`
- `**Existant [ÉTABLI] :** les trois lumières (Glaçâme, Sable Rouge, Forêt Astrale), Maître Odran, Ysgarath (négociation, décision créateur 02/12), épreuves Q067–Q071, dragons Varkharys et Néragor (obligatoires, texte PROPOSITION), seuil du Monde des Dragons (Q072).`
- `"arg": "Néragor vaincu — Néragor reste un long moment à la surface, immobile. « J'entendais la mer hurler. C'était moi. Merci. » Il redescend dans les profondeurs ; les tempêtes de l'Archipel s'espacent."`

## Références à étudier

Crocodile du Nil (écailles, plaques), varan de Komodo (démarche), chauve-souris et ptérosaures (aile), aigle (atterrissage), cheval (masse des épaules).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
