# Sylphe céleste

`sylphe_celeste` · famille **VOLANT_HUMANOIDE** (Humanoïdes ailés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Sylphe céleste |
| Famille | VOLANT_HUMANOIDE — Humanoïdes ailés |
| Morphologie | volant (humanoïde ailé) |
| Biome d'origine | Îles flottantes d'Aether |
| Rôle | volant harceleur ; 2000 PV, 112 dégâts |
| Taille | 1,7 m |
| Poids estimé | — |
| Danger visuel | moyen |

**Silhouette et posture.** Sylphe céleste d'Aether : humanoïde androgyne lumineux, ailes de lumière en forme de voiles, pieds qui ne touchent jamais le sol.

**Ce qui le distingue de sa famille :**

- Ailes de lumière en voiles
- Ne touche jamais le sol
- Visage androgyne

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | blanc #F8F8FF |
| Couleur secondaire | or #FFE8A0 |
| Yeux | or #FFF0C0 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | visage humain aux traits durs (harpies) ou lisse et androgyne (sylphes) |
| Yeux | d'oiseau, iris jaune (harpies) / lumineux (sylphes) |
| Mâchoire et dentition | fine |
| Cou et colonne | long |
| Cage thoracique | sternum en carène |
| Épaules | muscles du vol très développés |
| Bras et avant-bras | fins |
| Mains et doigts | harpie : doigts terminés par des griffes ; sylphe : longs doigts fins |
| Cuisses | emplumées (harpie) |
| Jambes | pattes d'oiseau écailleuses (harpie) |
| Pieds | serres à 4 doigts (harpie) |
| Ailes | envergure 3,6 m |

## 4. Matières

Peau lisse lumineuse (émission faible), ailes en cartes émissives translucides.

**Base de famille :** Plumes en cartes alpha (3 rangs + duvet), peau tannée ; sylphes : peau lisse lumineuse et ailes translucides.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PLUME_primaire, PLUME_duvet, ÉCAILLE_patte_oiseau, CRISTAL_facette), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | flotte, sourire calme |
| Agressif | lumière plus vive |
| Attaque | éclair de lumière |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 1,7 m |
| Longueur du corps | 0,4 m |
| Largeur épaules / torse | 0,5 m |
| Envergure | 3,6 m |
| Longueur des membres | 0,75 m |
| Taille de la tête | 0,22 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | tout |
| Proportions | — |
| Géométrie | — |
| Accessoires | — |
| Motifs de texture | — |

## 8. Animations

**Partagées avec la famille :** vol stationnaire, vol battu, piqué, serres (saisie), cri, plané, recul, chute-mort.

**Propres à ce monstre :** Partagées.

## Sources dans les textes du jeu

- `**Bestiaire :** œil prismatique 520, golem de cristal 820, sylphe de cristal 460, sylphe céleste 2 000, boss Lumenor.`

## Références à étudier

Aigle royal, gypaète barbu, grand duc (ailes et serres) ; danseurs pour le haut du corps.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
