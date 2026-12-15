# Gobelin

`goblin_rogue` · famille **GOBELIN_BRIGAND** (Gobelins et brigands) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Gobelin |
| Famille | GOBELIN_BRIGAND — Gobelins et brigands |
| Morphologie | humanoïde (petit à moyen) |
| Biome d'origine | Forêt de Brumeval |
| Rôle | combattant au corps à corps ; 42 PV, 9 dégâts |
| Taille | 1,1 m |
| Poids estimé | 30 kg |
| Danger visuel | faible |

**Silhouette et posture.** Gobelin de 1,10 m, tête énorme (un tiers de sa hauteur), oreilles de 15 cm, dos courbé. Deux couteaux et une ceinture pleine de butin volé ; il fuit dès qu'il est blessé.

**Ce qui le distingue de sa famille :**

- Oreilles de 15 cm
- Peinture rouge en travers du visage
- Butin volé accroché à la ceinture

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | vert-gris #6A7A4E |
| Couleur secondaire | brun cuir #5A4230 |
| Zones ventrales | vert pâle #A0AA80 |
| Extrémités | vert sombre #3E4A2A |
| Yeux | jaune #E8C83A |
| Griffes | noir #1A1612 |
| Marques, cicatrices, motifs | peinture de guerre rouge #9A2A1A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | tête énorme (1/3 de la hauteur) |
| Yeux | gobelin : grands, jaunes ; brigand : humains |
| Mâchoire et dentition | gobelin : dents irrégulières |
| Cou et colonne | normal |
| Cage thoracique | maigre (gobelin) / normal (brigand) |
| Épaules | tombantes |
| Bras et avant-bras | gobelin : longs par rapport au corps |
| Mains et doigts | 4 doigts aux ongles noirs |
| Jambes | arquées (gobelin) |
| Pieds | nus et larges (gobelin) / bottes (humain) |

## 4. Matières

Peau vert-gris verruqueuse (alpha PEAU_verrue), cuir rapiécé et cousu grossièrement, couteaux rouillés (alpha MÉTAL_rouille).

**Base de famille :** Cuir usé, tissus rapiécés, métal oxydé. Peau gobelin : vert-gris, rugueuse, verrues et taches par alphas.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (CUIR_usure, TISSU_maille, PEAU_verrue, MÉTAL_rouille), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | ricanement, yeux qui bougent partout |
| Agressif | grimace, dents pointues |
| Attaque | cri aigu, bond |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,1 m |
| Longueur du corps | 0,22 m |
| Largeur épaules / torse | 0,31 m |
| Longueur des membres | 0,48 m |
| Taille de la tête | 0,15 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit gobelin |
| Proportions | — |
| Géométrie | — |
| Accessoires | couteaux, ceinture de butin |
| Motifs de texture | peinture |

## 8. Animations

**Partagées avec la famille :** idle méfiant, marche, course, attaque rapide, combo 2 coups, esquive roulade, fuite (retraite à 30 % PV), recul, mort.

**Propres à ce monstre :** Spécifique : fuite à 30 % PV.

## Sources dans les textes du jeu

- *(source)* Arc 1 : 5 gobelins attaquent les villageois et fuient quand ils sont affaiblis.
- `- **Acte I — L'attaque dans la forêt.** *Ouverture dynamique :* en allant chercher Bérick, le joueur tombe sur 4 villageois encerclés par 5 gobelins. Les gobelins attaquent les villageois et le joueur ; **ils fuient dès qu'ils sont affaiblis** (comportement « retraite » à ~30 % PV) pour ne pas être `
- `- **Acte II — La traque.** Piste par plusieurs zones de forêt (au moins 3 zones de rencontres différentes), suivi de traces (marques de pas, roues du convoi, sang) avec **embuscades** possibles (2 gobelins + 1 guerrier orc, en hauteur ou en lisière). Au premier tiers, **événement inattendu** : un lo`
- `Étang de Sylwen (26,37) · Chêne des serments (42,30) · borne de l'est (60,35) · souche noire (22,29) · source (23,44) · tombe sans nom (12,9) · stèle de l'Éclipse (21,15) · ossuaire (9,19) · cercle de la brume (17,12) · butin du camp gobelin (80,33) · lanternes N (49,48) / O (28,59) / E (70,57) · Pu`
- `Le catalogue associe à la région gelées vertes, frelons géants, gobelins, chauves-souris, squelettes archers, guerriers orcs, hommes-lézards, vipères, loups-garous, yeux errants, nécromancien, démon des ronces et Grakhul. Leur présence doit être répartie selon les zones et la progression. Ne pas pla`

## Références à étudier

Anatomie humaine (proportions 7,5 têtes pour le brigand, 4 têtes pour le gobelin), costumes de corsaires du XVIIᵉ, nomades du désert, pillards scandinaves.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
