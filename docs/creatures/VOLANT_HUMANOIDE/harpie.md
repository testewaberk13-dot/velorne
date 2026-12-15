# Harpie des cols

`harpie` · famille **VOLANT_HUMANOIDE** (Humanoïdes ailés) · monstre ordinaire

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Harpie des cols |
| Famille | VOLANT_HUMANOIDE — Humanoïdes ailés |
| Morphologie | volant (humanoïde ailé) |
| Biome d'origine | Monts de Fer (cols) |
| Rôle | volant en piqué ; 760 PV, 66 dégâts, élément poison |
| Taille | 1,7 m |
| Poids estimé | 40 kg |
| Danger visuel | moyen |

**Silhouette et posture.** Harpie des cols des Monts de Fer : femme-oiseau maigre, ailes brunes de rapace de 3,6 m, pattes d'oiseau à serres jaunes, visage dur.

**Ce qui le distingue de sa famille :**

- Ailes de rapace brunes
- Serres jaunes
- Visage dur, regard d'aigle

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | plumes brunes #6A4A2A |
| Couleur secondaire | beige #C8A878 |
| Extrémités | serres jaunes #D8B040 |
| Yeux | jaune #E8C030 |
| Griffes | noir #141010 |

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

Plumes en cartes (3 rangs + duvet), peau tannée, serres en kératine jaune.

**Base de famille :** Plumes en cartes alpha (3 rangs + duvet), peau tannée ; sylphes : peau lisse lumineuse et ailes translucides.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (PLUME_primaire, PLUME_duvet, ÉCAILLE_patte_oiseau, CRISTAL_facette), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | perchée, ailes repliées |
| Agressif | cri, ailes ouvertes |
| Attaque | piqué serres en avant |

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

- `**Bestiaire :** brigand 380, loup des plaines 420, harpie des cols 760, golem de fer 1 400 (élite), ogre des forges 1 100, géant des rocs 1 800, collecteur 6 200, boss Gorvak.`

## Références à étudier

Aigle royal, gypaète barbu, grand duc (ailes et serres) ; danseurs pour le haut du corps.

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
