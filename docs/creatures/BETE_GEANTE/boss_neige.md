# Kragh l'Alpha blanc

`boss_neige` · famille **BETE_GEANTE** (Bêtes géantes du Nord) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Kragh l'Alpha blanc |
| Famille | BETE_GEANTE — Bêtes géantes du Nord |
| Morphologie | quadrupède massif (plantigrade) avec variante bipède |
| Biome d'origine | Pics de Givrenuit (arc 3) |
| Rôle | boss ; 7600 PV, 66 dégâts, élément glace |
| Taille | 2,4 m |
| Poids estimé | 1,8 t |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Loup blanc colossal de 2,4 m au garrot, crinière de glace, porte au cou une médaille. Jamais un simple loup agrandi : épaules de bison, cou très long.

**Ce qui le distingue de sa famille :**

- Médaille au cou (source : « médaille de Kragh »)
- Œil gauche laiteux traversé d'une cicatrice
- Crinière de glace qui se reforme quand elle casse

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc pur #F4F6F8 |
| Couleur secondaire | gris argent #C4CDD6 |
| Zones ventrales | blanc crème #EDE6DA |
| Extrémités | gris bleu #8E9DAD |
| Yeux | bleu glacier #6FB6E8 |
| Griffes | noir #15171A |
| Parties lumineuses | éclats de givre #CFEFFF |
| Marques, cicatrices, motifs | médaille de bronze terni #8C6A3A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | allongé, cicatrice qui traverse l'œil gauche |
| Yeux | œil gauche aveugle (laiteux) |
| Mâchoire et dentition | puissante, canines de 8 cm |
| Cou et colonne | long et musclé, collier de fourrure de 40 cm |
| Cage thoracique | tonneau, plus large que haut |
| Abdomen | lourd, suspendu |
| Épaules | bosse type bison |
| Bras et avant-bras | avant-bras courts et épais |
| Mains et doigts | pattes larges, 5 doigts |
| Bassin | plus bas que le garrot |
| Cuisses | massives |
| Jambes | courtes |
| Pieds | plantigrades, voûte plantaire nue |
| Griffes | longues (12 cm), recourbées, non rétractiles |
| Queue | longue, pointe givrée |

## 4. Matières

Fourrure très longue (cartes 15 cm) avec givre en vertex color, cicatrice sculptée (Crease) sans poil, médaille en métal (metallic 1, roughness 0,45) sur lanière de cuir.

**Base de famille :** Fourrure longue et dense par cartes de poils ; givre accroché aux pointes par masque de courbure (vertex color) ; peau nue gris-noir sur museau et paumes.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_long_A/B, GIVRE_cristaux, PEAU_plantaire), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | immobile, souffle visible, regard droit |
| Agressif | crinière hérissée, babines blanches retroussées |
| Attaque | hurlement qui gèle l'air, gueule de 60 cm |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 2,4 m |
| Longueur du corps | 4,35 m |
| Largeur épaules / torse | 1,65 m |
| Longueur de la queue | 0,3 m |
| Longueur des membres | 1,5 m |
| Taille de la tête | 0,82 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | rig loup |
| Proportions | ×2,7 en hauteur, cou +40 % |
| Géométrie | épaules de bison, tête allongée, crinière de glace |
| Accessoires | médaille sur lanière |
| Motifs de texture | cicatrice |

## 8. Animations

**Partagées avec la famille :** idle, marche quadrupède, course (amble), dressé, coup de patte, double frappe dressé, charge, rugissement, recul, mort.

**Propres à ce monstre :** Signature : hurlement d'appel (loups des neiges), bond par-dessus l'arène, coup de crinière gelée.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Arrive en marchant lentement depuis le blizzard, la meute s'écarte |
| Effets visuels | Blizzard local, souffle gelé, éclats de crinière |
| Moment signature | Hurlement qui fige l'écran une demi-seconde ; vaincu, il s'allonge et la médaille tombe |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* « Médaille de Kragh » : sceau porté comme un don (registre des dons, arc 3).
- `1. **Courbe de PV des boss non monotone :** Zahrak 3 200 (arc 2), Kragh 7 600 (3), Grisebrume **5 200** (4, plus faible que l'arc 3), Ignaroth 10 500 (5), Morne 10 350 (6), puis Nérissa **37 950** (7, saut ×3,7), Bralok 13 225 (8), Lumenor 16 675 (9), Ssyrath 18 975 (10), Azhar 20 125 (11), Gorvak 2`
- `**Existant [ÉTABLI] :** Orélia (veilleuse), cloche de Tavik, Sœur Brume, col fermé par Yrsa, cordes gelées, cairns déplacés et faux signal (signaux sabotés contre paiement), registre des passages (destination Grisebrume), Brise-crête (facultatif), écho sous la glace, boss Kragh l'Alpha blanc (7 600 `
- `**Cohérence avec les arcs :** les gardiens/boss ayant porté un sceau « comme un don » (Kragh, Ignaroth, Bralok, Malvorak…) sont des **tentatives de retenir** ; Nyrathos est ce qui reste quand la rétention échoue. Les dragons (Varkharys, Néragor, Tharz'ul) ont été troublés par une même fuite à distan`
- ` Le don (sceau offert)  Fiole de Grakhul (1) ; « Contre la peur » (2) ; médaille de Kragh (3) ; remède de Grisebrume (4) ; enclume d'Ignaroth (5) ; « premier à dire oui » (13) ; nom promis de Vaelor (14) ; chronique d'Édran Q060  Arc 17 : un intermédiaire ancien ; son identité reste ouverte `

## Références à étudier

Ursus maritimus et Ursus arctos (anatomie, démarche plantigrade), loup arctique pour Kragh, guerriers vikings et capes de fourrure pour Hrafn.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
