# Capitaine Morne, le noyé

`boss_cote` · famille **SQUELETTE** (Squelettes et noyés) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Capitaine Morne, le noyé |
| Famille | SQUELETTE — Squelettes et noyés |
| Morphologie | humanoïde mort-vivant |
| Biome d'origine | Côte des Épaves (arc 6) |
| Rôle | boss ; 10350 PV, 70 dégâts, élément eau |
| Taille | 3,6 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Capitaine Morne, le noyé : squelette de capitaine de 3,6 m dans un grand manteau trempé, tricorne, ancre rouillée enchaînée au bras droit. Il était un homme ; on doit encore reconnaître un marin.

**Ce qui le distingue de sa famille :**

- Ancre enchaînée au bras
- Œil de verre dans l'orbite
- Registre de bord à la ceinture (lien avec le phare éteint)

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | os verdâtre #B8B49A |
| Couleur secondaire | bleu marine délavé #1E2A40 |
| Zones ventrales | algue #3A5A3A |
| Extrémités | fer rouillé #6A3A2A |
| Yeux | vert noyé #8AF0C0 |
| Parties lumineuses | œil de verre #A0E0FF |
| Marques, cicatrices, motifs | bernacles #E0DCD0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne avec des restes de barbe et un œil de verre resté dans l'orbite gauche |
| Yeux | flammes froides au fond des orbites |
| Mâchoire et dentition | mobile, quelques dents manquantes |
| Cou et colonne | vertèbres cervicales |
| Cage thoracique | cage thoracique complète |
| Abdomen | vide (colonne lombaire visible) |
| Bras et avant-bras | bras droit enchaîné à une ancre de 1,8 m |
| Mains et doigts | phalanges complètes |
| Bassin | os iliaques |
| Jambes | fémur, tibia, péroné |
| Pieds | métatarses |

## 4. Matières

Os humide, manteau gorgé d'eau (roughness 0,3, Base Color sombre), ancre rouillée, bernacles et algues.

**Base de famille :** Os vieilli : jaune-gris, pores et micro-fissures (alpha), taches de terre/sel/algues selon le biome ; roughness 0,7.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (OS_pores, OS_fissure, ALGUE_fil, SEL_cristaux), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | regarde l'horizon |
| Agressif | la mâchoire s'ouvre, eau qui s'écoule |
| Attaque | cri, ancre levée |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 3,6 m |
| Longueur du corps | 0,7 m |
| Largeur épaules / torse | 0,96 m |
| Longueur des membres | 1,6 m |
| Taille de la tête | 0,46 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit squelette |
| Proportions | ×2 |
| Géométrie | manteau, ancre |
| Accessoires | tricorne, ancre, registre |
| Motifs de texture | bernacles |

## 8. Animations

**Partagées avec la famille :** idle (claquement de mâchoire), marche saccadée, tir à l'arc, coup d'épée, garde, recul (os qui s'écartent), mort (s'effondre en tas puis tente de se relever).

**Propres à ce monstre :** Signature : lancer d'ancre et ramené de la chaîne.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Remonte de la mer sur le pont de l'épave |
| Effets visuels | Eau qui ruisselle, brouillard, pirates noyés |
| Moment signature | Ancre lancée qui accroche le décor |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* « Morne et moi, on a commencé sur le même pont. Il n'était pas mauvais homme. Quelque chose l'a changé. » Épave de la Fortune grise.
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** Nyméa (capitaine du port), Corven, Sira (vigie/charpentière), Néria voyageuse (soupçonnée d'avoir vendu une route : elle a caché un passage pour protéger un témoin, « J'ai caché une route, pas vendu des vies »), manifestes falsifiés, navire aux voiles grises, capitaine captur`
- `"offre": "Morne et moi, on a commencé sur le même pont. Il n'était pas mauvais homme. Quelque chose l'a changé. Retrouve l'<b>épave de la Fortune grise</b>, au sud-est de la côte, et lis le registre du <b>phare éteint</b>. Puis va voir <b>Maelor</b>, au Fjord des Baleines : il achetait la cargaison `
- ` Cercle brisé  Souche, cire et bouclier de Grakhul (1) ; plaque de la borne (2) ; cire de la barque (4) ; poinçon (5) ; goudron, caisse de Morne (6) ; carte de l'oasis (11) ; porte des trois voix (Abysses)  Jamais la preuve automatique d'une faction bible `

## Références à étudier

Squelette humain (planches anatomiques), ossuaires, archers médiévaux.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
