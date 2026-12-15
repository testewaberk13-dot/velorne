# Nérissa, reine des sirènes

`boss_archipel` · famille **SIRENE** (Sirènes) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Nérissa, reine des sirènes |
| Famille | SIRENE — Sirènes |
| Morphologie | hybride aquatique (humanoïde à queue de poisson) |
| Biome d'origine | Archipel des Sirènes (arc 7) |
| Rôle | boss ; 16500 PV, 140 dégâts, élément eau |
| Taille | 4 m |
| Poids estimé | 400 kg |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Nérissa, reine des sirènes : sirène de 4 m dressée sur sa queue, couronne de corail rouge, trident de nacre, conque scellée de cire noire pendue à la ceinture. Sa chevelure flotte comme sous l'eau.

**Ce qui le distingue de sa famille :**

- Conque scellée de cire noire (source)
- Couronne de corail rouge
- Chevelure qui flotte comme sous l'eau

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | peau nacrée #E8F0F0 |
| Couleur secondaire | bleu profond #1A4A7A |
| Zones ventrales | nacre rosée #F0E0E0 |
| Extrémités | violet #4A2A6A |
| Yeux | bleu lumineux #8AE0FF |
| Cornes | corail rouge #C8402A |
| Parties lumineuses | chant visible #A0F0FF |
| Marques, cicatrices, motifs | cire noire de la conque #121212 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage d'une beauté froide, branchies sur le cou |
| Yeux | grands, iris lumineux, troisième paupière |
| Mâchoire et dentition | fine, dents pointues derrière les lèvres |
| Cou et colonne | long, ouïes sur les côtés |
| Cage thoracique | buste fin, côtes discrètes |
| Abdomen | écailles qui montent jusqu'au nombril |
| Bras et avant-bras | bras longs, palmures nacrées |
| Mains et doigts | doigts longs palmés |
| Queue | queue de 3,5 m, écailles bleu profond qui virent au violet au bout |
| Cheveux | chevelure bleu nuit en 12 chaînes, toujours flottante |
| Appendices particuliers | nageoires dorsale et caudale membraneuses |

## 4. Matières

Peau nacrée (sub-surface + clearcoat), écailles en dégradé bleu-violet, couronne de corail (sub-surface orangée), trident de nacre iridescente, cire noire très brillante.

**Base de famille :** Peau nacrée humide (clearcoat 0,8, sub-surface), écailles en dégradé, nageoires translucides (transmission 0,35).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ÉCAILLE_poisson, NAGEOIRE_rayons, PEAU_nacre), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | visage serein, yeux clos, chante |
| Agressif | yeux qui s'allument, bouche qui s'ouvre sur des dents fines |
| Attaque | cri de chant, chevelure dressée |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4 m |
| Longueur du corps | 6 m |
| Largeur épaules / torse | 1 m |
| Longueur de la queue | 4,4 m |
| Longueur des membres | 1,5 m |
| Taille de la tête | 0,5 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit sirène |
| Proportions | ×2 |
| Géométrie | couronne, chevelure longue, queue allongée |
| Accessoires | trident, conque |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement ondulant, chant (incantation), vague, plongée, recul, mort (dissolution en écume).

**Propres à ce monstre :** Signature : chant (les sirènes alentour reprennent la vague chantée), plongée et vague.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Le chant précède son arrivée ; elle se dresse hors de l'eau au centre de la crique |
| Effets visuels | Vagues chantées, brume, ondes visibles du chant |
| Moment signature | Elle porte la conque à ses lèvres sans briser la cire : la mer se soulève |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Source : conque de Nérissa scellée de cire noire ; PV à équilibrer (pic de 37 950 signalé).
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** chant dans le brouillard (conque de Nérissa scellée de cire noire), Vess (méfiante), Neroth (courants, règles de mer), bateau immobilisé, grotte des marées, dispute des filets, créature marine territoriale, manifeste incomplet, boss Nérissa (37 950 PV), Écho de la marée (q024`
- `1. **PV des boss :** pas d'augmentation systématique ; équilibrage **boss par boss** (niveau recommandé, difficulté réelle, mécaniques, mobilité/résistance, durée cible, place dans la progression). Grisebrume peut avoir moins de PV que Kragh. **Nérissa à vérifier** (pic artificiel).`
- `"offre": "« Quelque chose qui chante »… La <b>conque de Nérissa</b>. Elle chante encore, alors que sa reine est morte. Ce n'était pas Nérissa qui chantait : c'était ce qu'on avait caché dedans. Va l'écouter. Et sois prêt.",`

## Références à étudier

Poissons de récif (dégradés), danseuses (port de bras), Waterhouse et peintres préraphaélites (silhouettes).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
