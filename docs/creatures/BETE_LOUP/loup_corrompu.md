# Loup corrompu

`loup_corrompu` · famille **BETE_LOUP** (Loups et grands prédateurs) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Loup corrompu |
| Famille | BETE_LOUP — Loups et grands prédateurs |
| Morphologie | quadrupède digitigrade |
| Biome d'origine | Terres Corrompues, Confins du Premier Souffle |
| Rôle | chargeur (fonce au contact) ; 2800 PV, 128 dégâts |
| Taille | 0,95 m |
| Poids estimé | 55 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Loup déformé : échine bossue, une épaule plus haute que l'autre, fourrure arrachée par plaques où sortent des excroissances noires.

**Ce qui le distingue de sa famille :**

- Asymétrie des épaules visible de loin
- Pointes noires qui sortent de la colonne
- Veines violettes lumineuses sous la peau nue

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | gris-brun malade #5A5048 |
| Couleur secondaire | noir violacé #2B2230 |
| Zones ventrales | gris cendre #8A8078 |
| Extrémités | noir #171418 |
| Yeux | violet corrompu #9A4FD1 |
| Griffes | noir brillant #0E0C10 |
| Parties lumineuses | veines violettes #B266FF |
| Marques, cicatrices, motifs | plaques de peau nue rosée #A27A7A |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne en coin, stop marqué à 30° entre front et museau, crête sagittale sensible au toucher sous la fourrure |
| Yeux | en amande, implantés de face à 35°, arcades saillantes qui ombrent l'œil |
| Mâchoire et dentition | dents trop nombreuses, mâchoire qui ne ferme plus |
| Cou et colonne | épais, court, fourrure plus longue qui forme une collerette |
| Cage thoracique | côtes visibles par plaques sans poil |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | épaule gauche surélevée de 6 cm, omoplate qui perce la peau |
| Bras et avant-bras | avant-bras droits, carpe fin |
| Mains et doigts | 4 doigts porteurs + ergot |
| Bassin | incliné à 25° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | jarret long et sec |
| Pieds | digitigrades, coussinets noirs ovales |
| Griffes | non rétractiles, émoussées |
| Queue | touffue, portée basse au repos, horizontale en chasse |
| Appendices particuliers | excroissances cristallines noires le long de la colonne |

## 4. Matières

Fourrure clairsemée (densité 40 %) ; peau nue luisante (roughness 0,35) ; excroissances type obsidienne (roughness 0,15) avec émission violette faible dans les fissures.

**Base de famille :** Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | tête penchée de côté, bave constante |
| Agressif | grognement continu, yeux qui s'illuminent |
| Attaque | mâchoire désaxée grande ouverte |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,95 m |
| Longueur du corps | 1,79 m |
| Largeur épaules / torse | 0,44 m |
| Longueur de la queue | 0,53 m |
| Longueur des membres | 0,65 m |
| Taille de la tête | 0,32 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | squelette, base de tête |
| Proportions | épaule gauche +6 cm, échine voûtée |
| Géométrie | plaques de peau nue sculptées, excroissances ajoutées |
| Accessoires | aucun |
| Motifs de texture | veines lumineuses |

## 8. Animations

**Partagées avec la famille :** idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

**Propres à ce monstre :** Démarche boiteuse (cycle asymétrique spécifique) ; tressaillements nerveux au repos.

## Sources dans les textes du jeu

- `- **Reflets :** ennemis connus (loup corrompu, horreur corrompue, cultiste de Nyx, chevalier déchu, golem de cristal) avec **visuel de reflet** (traits miroir) ; mêmes patterns, jamais plus de 3 simultanés.`

## Références à étudier

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
