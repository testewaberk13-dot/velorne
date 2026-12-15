# Loup des plaines

`loup_dore` · famille **BETE_LOUP** (Loups et grands prédateurs) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Loup des plaines |
| Famille | BETE_LOUP — Loups et grands prédateurs |
| Morphologie | quadrupède digitigrade |
| Biome d'origine | Plaines d'Or |
| Rôle | chargeur (fonce au contact) ; 420 PV, 38 dégâts |
| Taille | 0,92 m |
| Poids estimé | 48 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Loup élancé de plaine, plus haut sur pattes que le modèle de base, poitrail étroit, oreilles très hautes. Silhouette de coureur.

**Ce qui le distingue de sa famille :**

- Selle noire très nette sur le dos, unique dans la famille
- Oreilles plus hautes et plus fines que les autres loups
- Bout de queue noir qui se voit de loin dans les herbes

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blé doré #C79A4E |
| Couleur secondaire | ocre fauve #9C6B32 |
| Zones ventrales | crème #EFE2C4 |
| Extrémités | fauve sombre #6B4A2A |
| Yeux | ambre #D49A2A |
| Griffes | corne brune #4A3A2C |
| Marques, cicatrices, motifs | selle noire sur le dos #2A231C, masque clair sur les joues #E6D6B0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | crâne en coin, stop marqué à 30° entre front et museau, crête sagittale sensible au toucher sous la fourrure |
| Yeux | en amande, implantés de face à 35°, arcades saillantes qui ombrent l'œil |
| Mâchoire et dentition | longue, 42 dents, carnassières visibles quand les babines se retroussent |
| Cou et colonne | collerette courte |
| Cage thoracique | cage profonde et étroite (en carène), plus haute que large |
| Abdomen | ventre levretté, remonte vers le bassin |
| Épaules | omoplates hautes, visibles au pas |
| Bras et avant-bras | avant-bras droits, carpe fin |
| Mains et doigts | 4 doigts porteurs + ergot |
| Bassin | incliné à 25° |
| Cuisses | musculeuses, angle du grasset marqué |
| Jambes | métacarpes et métatarses allongés de 8 % (coureur de plaine) |
| Pieds | digitigrades, coussinets noirs ovales |
| Griffes | non rétractiles, émoussées |
| Queue | mince, bout noir |

## 4. Matières

Fourrure courte et serrée sur les flancs (cartes de 3 cm), plus longue sur la nuque (6 cm). Poussière de blé accrochée aux pattes (masque bas du corps, roughness +0,1).

**Base de famille :** Fourrure : coque sculptée par mèches (Clay Strips + Crease) sur le haut-poly, puis cartes de poils (hair cards) en 3 couches sur le modèle de jeu : sous-poil court, garde longue, mèches de contour. Peau nue aux coussinets, truffe et babines (roughness 0,55, sub-surface léger).

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (FUR_mèche_A/B/C (mèches orientées), PEAU_coussinet, CICATRICE_griffure), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | oreilles droites, gueule entrouverte, langue visible |
| Agressif | babines retroussées sur les canines, oreilles couchées en arrière |
| Attaque | gueule grande ouverte, tête basse, yeux plissés |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 0,92 m |
| Longueur du corps | 1,74 m |
| Largeur épaules / torse | 0,43 m |
| Longueur de la queue | 0,51 m |
| Longueur des membres | 0,63 m |
| Taille de la tête | 0,31 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | squelette, tête, dentition |
| Proportions | pattes +8 %, poitrail −6 % |
| Géométrie | oreilles redessinées (plus hautes) |
| Accessoires | aucun |
| Motifs de texture | selle noire et masque clair |

## 8. Animations

**Partagées avec la famille :** idle, idle_alerte, marche, trot, course (galop rotatif), saut, morsure, morsure_saut, recul_coup, esquive_latérale, hurlement, mort (bascule sur le flanc).

**Propres à ce monstre :** Galop plus long (foulée allongée) ; hésitation et feinte avant la morsure (chasse en meute des plaines).

## Sources dans les textes du jeu

- `- q025 (8 brigands), a8_tournoi (3 manches), a8_bete (loup des plaines provisoire), q031 (route du sel), q032 (Collecteur : élite 6 200 PV, « marque de prélèvement ») : **niveau 38, disponible après arc08_termine** (tranche de l'arc 10, 38–41) ; elle est **retirée de l'arc 12** (46–48) [VALIDÉ 12/12`
- `**Bestiaire :** brigand 380, loup des plaines 420, harpie des cols 760, golem de fer 1 400 (élite), ogre des forges 1 100, géant des rocs 1 800, collecteur 6 200, boss Gorvak.`
- `**Bestiaire :** brigand 380, loup des plaines 420, collecteur 6 200 (élite), boss Bralok. Le terrain est ouvert : combats en groupe, chevaux, relais.`

## Références à étudier

Canis lupus (planches d'anatomie squelettique et musculaire), chacal doré, panthère (Panthera pardus) pour la variante féline, études de locomotion canine (cycle du galop rotatif).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
