# Loup des neiges

`loup_neiges` · famille **BETE_LOUP** (Loups et grands prédateurs) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Loup des neiges |
| Famille | BETE_LOUP — Loups et grands prédateurs |
| Morphologie | quadrupède digitigrade |
| Biome d'origine | Pics de Givrenuit |
| Rôle | chargeur (fonce au contact) ; 340 PV, 34 dégâts |
| Taille | 0,88 m |
| Poids estimé | 62 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Loup trapu et épais, fourrure double qui arrondit toute la silhouette, pattes larges comme des raquettes.

**Ce qui le distingue de sa famille :**

- Collerette massive qui double le volume du cou
- Givre accroché aux sourcils et aux moustaches
- Yeux bleu glacé, seuls yeux clairs de la famille

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc cassé #E9ECEF |
| Couleur secondaire | gris perle #B9C2CC |
| Zones ventrales | blanc pur #F7F8FA |
| Extrémités | gris bleuté #8C99A8 |
| Yeux | bleu pâle glacé #9CC6E4 |
| Griffes | gris corne #5C6470 |
| Marques, cicatrices, motifs | givre aux pointes #DDEFFF |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne en coin, stop marqué à 30° entre front et museau, crête sagittale sensible au toucher sous la fourrure |
| Yeux | en amande, implantés de face à 35°, arcades saillantes qui ombrent l'œil |
| Mâchoire et dentition | longue, 42 dents, carnassières visibles quand les babines se retroussent |
| Cou et colonne | collerette épaisse qui couvre le poitrail |
| Cage thoracique | cage profonde et étroite (en carène), plus haute que large |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | omoplates hautes, visibles au pas |
| Bras et avant-bras | avant-bras droits, carpe fin |
| Mains et doigts | 4 doigts porteurs + ergot |
| Bassin | incliné à 25° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | jarret long et sec |
| Pieds | très larges, poils entre les coussinets |
| Griffes | non rétractiles, émoussées |
| Queue | touffue, portée basse au repos, horizontale en chasse |
| Oreilles | courtes et arrondies (perte de chaleur réduite) |

## 4. Matières

Fourrure longue et dense (cartes de 8 cm), givre en vertex color aux pointes (spéculaire plus vif, roughness 0,3 sur les cristaux). Haleine visible (Niagara).

**Base de famille :** Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | paupières mi-closes, buée qui sort des naseaux |
| Agressif | tête basse, poils du dos hérissés |
| Attaque | gueule ouverte, givre qui tombe des babines |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,88 m |
| Longueur du corps | 1,66 m |
| Largeur épaules / torse | 0,41 m |
| Longueur de la queue | 0,49 m |
| Longueur des membres | 0,61 m |
| Taille de la tête | 0,29 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | squelette, dentition |
| Proportions | torse +10 %, pattes −5 % |
| Géométrie | oreilles réduites, pieds élargis, volume de fourrure +40 % |
| Accessoires | aucun |
| Motifs de texture | pelage uniforme sans selle |

## 8. Animations

**Partagées avec la famille :** idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

**Propres à ce monstre :** Démarche plus lourde, pattes qui s'enfoncent ; s'ébroue au repos (neige qui tombe).

## Sources dans les textes du jeu

- `**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.`

## Références à étudier

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
