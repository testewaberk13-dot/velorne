# Séraphel, gardien des îles d'Aether

`boss_aether` · famille **SPECTRE** (Spectres et ombres) · **BOSS**

> **Statut.** Nom, élément, IA, échelle et statistiques : **source** (fiche de jeu `ennemis.json`). Tout le contenu visuel ci-dessous est une **proposition artistique**, validée d'avance par le créateur le 15/12 (« tout ce que tu vas faire sera validé »), à corriger s'il le souhaite. Les éléments marqués *(source)* viennent des textes du jeu.

## 1. Identité

| | |
|---|---|
| Nom exact | Séraphel, gardien des îles d'Aether |
| Famille | SPECTRE — Spectres et ombres |
| Morphologie | humanoïde éthéré |
| Biome d'origine | Îles flottantes d'Aether |
| Rôle | boss ; 41400 PV, 146 dégâts, élément lumiere |
| Taille | 4 m |
| Poids estimé | — |
| Danger visuel | maximal (boss) |

**Silhouette et posture.** Séraphel, gardien des îles d'Aether : chevalier spectral de 4 m, armure dorée sans corps, six ailes de lumière (deux grandes, quatre petites). Il plane au-dessus du sol et sa silhouette rappelle une icône sacrée.

**Ce qui le distingue de sa famille :**

- Six ailes de cristal lumineux
- Heaume au visage serein aux yeux fermés
- Noyau de lumière au sternum

## 2. Palette

| Zone | Couleur |
|---|---|
| Couleur principale | or pâle #E8C860 |
| Couleur secondaire | blanc lumineux #FFFFFF |
| Zones ventrales | ivoire #F4ECD8 |
| Extrémités | or sombre #A8823A |
| Yeux | blanc doré #FFE8A0 |
| Parties lumineuses | ailes et noyau #FFF4D0 |
| Marques, cicatrices, motifs | inscriptions d'Aether #C8A050 |

Les codes HEX sont indicatifs (sRGB). Variations : dégradé de la couleur principale vers la ventrale sur les flancs ; extrémités plus sombres de 15 à 25 % ; usure plus claire sur les arêtes (masque de courbure).

## 3. Morphologie et anatomie

| Partie | Description |
|---|---|
| Crâne et visage | heaume en forme de visage serein en or, yeux fermés gravés ; la lumière sort par la fente des lèvres |
| Yeux | deux lueurs sans globe |
| Mâchoire et dentition | absente ou spectrale |
| Cage thoracique | cuirasse dorée ouverte au sternum sur un noyau de lumière |
| Jambes | jambières vides qui se terminent en traînée de lumière |
| Ailes | six ailes de lumière : 2 de 5 m, 4 de 2 m, faites de plumes rigides en cristal lumineux |

## 4. Matières

Or poli (metallic 1, roughness 0,2) avec usure fine, plumes de cristal émissives (transmission 0,5), noyau de lumière en émissif fort (intensité 20) avec bloom.

**Base de famille :** Matériau fantôme : Fresnel émissif, opacité 0,35–0,7, bruit défilant ; métal d'armure terni (metallic 1, roughness 0,6) à 60 % d'opacité.

**Dans Blender :** sculpter les volumes sur le haut-poly (multirésolution), poser les reliefs avec les alphas de la bibliothèque Vélorne (ARMURE_gravée, TISSU_lambeau, FUMÉE_volute), cuire normal + AO + courbure sur le modèle de jeu, puis peindre Base Color / Roughness / Metallic en se servant des masques cuits (courbure pour l'usure, AO pour la saleté dans les creux).

## 5. Visage et expressions

| État | Expression |
|---|---|
| Repos | yeux gravés fermés, plane immobile |
| Agressif | les ailes s'ouvrent, la lumière jaillit des lèvres |
| Attaque | les yeux du heaume s'ouvrent : lumière aveuglante |

## 6. Dimensions pour Blender

| Mesure | Valeur |
|---|---|
| Hauteur (garrot pour les quadrupèdes) | 4 m |
| Longueur du corps | 0,92 m |
| Largeur épaules / torse | 1,44 m |
| Envergure | 10 m |
| Longueur des membres | 1,74 m |
| Taille de la tête | 0,53 m |

Échelle : 1 unité Blender = 1 m ; export FBX avec « Apply Scalings : FBX All » → 1 m = 100 unités Unreal. Héros de référence : 1,80 m.

## 7. À partir du modèle de base

| | |
|---|---|
| Conservé | gabarit chevalier spectral |
| Proportions | ×2,05 |
| Géométrie | ailes, heaume-visage et cuirasse ouverte entièrement nouveaux |
| Accessoires | — |
| Motifs de texture | inscriptions d'Aether |

## 8. Animations

**Partagées avec la famille :** flottement, déplacement glissé, frappe d'épée lente, incantation, disparition/réapparition, recul (vacillement), mort (dissipation).

**Propres à ce monstre :** Signature : jugement (les six ailes se replient puis s'ouvrent en onde de lumière). Partagé : rig de chevalier.

## 9. Boss : présence et signature

| | |
|---|---|
| Entrée en scène | Descend lentement du ciel au centre de l'arène, ailes repliées comme une statue |
| Effets visuels | Plumes de lumière qui tombent, rayons verticaux, golems célestes qui s'éveillent |
| Moment signature | Ouverture des six ailes et regard qui s'ouvre sur le heaume |

Un boss n'est jamais un monstre ordinaire agrandi : silhouette, accessoires et animation signature lui sont propres (voir section 7). Budget : LOD0 jusqu'à 1,5 × celui de la famille.

## Sources dans les textes du jeu

- *(source)* Une note de route mentionne Séraphel et une île noire au sud-est (arc 6). Il garde les îles ; les dragons ne le remplacent pas.
- `**Existant [ÉTABLI] :** Nyméa (capitaine du port), Corven, Sira (vigie/charpentière), Néria voyageuse (soupçonnée d'avoir vendu une route : elle a caché un passage pour protéger un témoin, « J'ai caché une route, pas vendu des vies »), manifestes falsifiés, navire aux voiles grises, capitaine captur`
- ` 6  Les épaves n'ont pas oublié  Côte des Épaves  Nyméa, Corven, Sira vigie, Néria voyageuse soupçonnée, manifestes falsifiés, capitaine capturé, « Croc-de-marée », note mentionnant Séraphel et l'île noire au sud-est. A6-01 à A6-06.  PROPOSITION `
- `6.41 — Le message de Séraphel. Une note de route mentionne Séraphel et une île noire au sud-est, conformément à l’indice déjà présent dans le catalogue. Le message n’explique pas ce qui se trouve sur l’île.`
- `- Séraphel (41 400 PV) peut être **rencontré** (île noire, arc 6) ; à relier. **Vérification :** nature d'Aether/Nyx laissée à arbitrer ✔ ; pas de morale ✔ ; combats rares mais lourds ✔.`

## Références à étudier

Armures gothiques (XVᵉ), gisants médiévaux, photographies à longue exposition (traînées).

Consigne : comprendre l'anatomie et les matières, ne jamais copier une créature existante.
