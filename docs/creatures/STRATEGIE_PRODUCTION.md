# Stratégie de production des 125 monstres de Vélorne

Version du 15/12/2026. **Statut : proposé.** Aucun modèle n'est produit avec cette stratégie pour l'instant ; aucun pack n'est téléchargé (il faut le compte Epic du créateur).

## Principe

- **Qualité professionnelle d'abord.** On part de modèles gratuits faits par des professionnels quand leur anatomie convient, et on ne fabrique de zéro que ce que Claude sait faire à ce niveau.
- **Jamais un simple changement de texture.** Chaque monstre issu d'une base reçoit au minimum des proportions propres et une géométrie propre (pièces ajoutées, parties remodelées), en plus des matériaux. Les différences exigées sont dans la fiche de chaque monstre (section 7).
- **Un monstre à la fois**, contrôle visuel et technique complet avant validation (règles du 15/12).

## Ressources gratuites retenues (vérifiées le 15/12)

| Ressource | Contenu utile | Licence / limites |
|---|---|---|
| **Paragon** (Epic, gratuit) | 39 héros AAA dont Grux, Khaimera, Sevarog, Rampage, Narbash, Greystone, Morigesh, Gideon, Aurora, Serath, Wraith, The Fey ; animations et effets fournis | utilisable dans tout projet Unreal ; interdit d'utiliser la marque PARAGON pour nommer ou promouvoir le jeu. Squelettes propres à chaque héros (pas le mannequin Epic). Maillages lourds : prévoir des LOD pour l'Intel HD 520. |
| **Paragon : Minions** (gratuit) | sbires avec animations et effets | même licence |
| **Quadruped Fantasy Creatures** (Protofactor, gratuit) | Barghest (chien-démon, 19 k triangles, 19 animations), Centaure, Griffon, **Mountain Dragon** (20 k triangles, 103 os, 41 animations) | contenu gratuit permanent d'Unreal (collection de novembre 2018) |
| **Animal Variety Pack** (Protofactor, gratuit) | **Loup** (10 k triangles, 26 animations), renard, cerf et biche, cochon, corbeau | idem |
| **MetaHuman** (Epic) | humains de qualité cinéma, pour brigands, corsaires, cultistes, mages, sirènes (buste) | gratuit sous 1 M$ de revenus ; très lourd : n'utiliser que les LOD bas en jeu ; vêtements à modéliser |
| Infinity Blade : Adversaries | ennemis de qualité professionnelle | réservé à Unreal ; semble avoir disparu de la boutique au passage à Fab : seulement si le créateur l'a déjà dans sa bibliothèque |

Payants (pour mémoire, non retenus faute de budget) : Desert Dragon 34,99 $, Darkness Spider 15,55 $, Carcinoptera 24,99 $.

## Les quatre catégories

| Catégorie | Nombre | Méthode | Limite | Solution |
|---|---|---|---|---|
| A — base gratuite de même anatomie | 5 | Proportions, géométrie ajoutée, matériaux sur une base de même espèce | Le pack de loups est de bonne qualité réaliste, en dessous des références AAA (10 k triangles) | Ajouter des cartes de poils et une normal map plus fine ; garder le squelette et les 26 animations |
| B — base gratuite + modification anatomique importante | 71 | Export de la base depuis Unreal en FBX, modification dans Blender (pièces modélisées, parties remplacées, proportions), nouvelle cuisson et textures, retour dans Unreal | Les jonctions entre la base et les pièces neuves demandent de la sculpture ; les très grosses modifications (Néragor) frôlent la création de zéro | Placer les jonctions sous des armures, fourrures ou plaques ; garder intactes les zones sculptées par les pros (visage, mains) |
| C1 — de zéro, faisable par Claude au niveau professionnel | 33 | Fabrication par Claude : surfaces dures, roche, cristal, métal, chitine, gelées, effets (Niagara) | Les détails organiques fins restent faibles | Ces créatures n'en ont presque pas ; les effets portent la lecture |
| C2 — de zéro, organique : ne peut pas être fait au niveau professionnel sans sculpteur | 16 | Aucune base gratuite et anatomie organique : hors de portée de Claude au niveau demandé | Sculpture manuelle nécessaire | Au choix : générateur 3D par IA (essais gratuits) puis retouche et chaîne par Claude ; ou sculpture par le créateur sur un blockout préparé par Claude ; ou attendre un budget ; en attendant, garder ces monstres en apparence provisoire |

## Ordre de production proposé

1. **Familles couvertes par une base gratuite** : loups (Animal Variety), dragons (Mountain Dragon), brutes et orcs (Grux), ogres (Narbash), mages et sorcières (Morigesh, Gideon), spectres en armure (Greystone, Sevarog), volants humanoïdes (Serath), humains (MetaHuman).
2. **C1** : golems, élémentaires, insectes, scorpion, crabes, serpents, gelées, yeux.
3. **C2** : hommes-lézards et salamandres, chauves-souris, panthère, ours, gobelin. On ne commence que lorsqu'une méthode de sculpture est choisie.

## Liste complète

| Monstre | Famille | Cat. | Base gratuite | Travail principal pour garder l'identité |
|---|---|---|---|---|
| Loup des plaines | BETE_LOUP | A | Animal Variety Pack (loup) | proportions de coureur, selle noire, oreilles hautes (déformation des os et du maillage), textures refaites |
| Loup des neiges | BETE_LOUP | A | Animal Variety Pack (loup) | volume de fourrure +40 % (cartes de poils ajoutées), pattes élargies, oreilles réduites |
| Loup des hurlevents | BETE_LOUP | A | Animal Variety Pack (loup) | crinière dorsale en cartes de poils animées par le vent, corps amaigri |
| Ombre errante | SPECTRE | A | MetaHuman / mannequin | matériau d'ombre plat |
| Ombre du marais | SPECTRE | A | MetaHuman | matériau humide, algues |
| Hrafn, roi des pillards du fjord (boss) | BETE_GEANTE | B | MetaHuman + Paragon Grux (proportions) | géant humain, peau d'ours portée, hache : vêtements à modéliser |
| Kragh l'Alpha blanc (boss) | BETE_GEANTE | B | Animal Variety Pack (loup) + Barghest | cou allongé, épaules de bison, crinière de glace, médaille |
| Gardien de Glaçâme | BETE_GEANTE | B | Quadruped Fantasy Creatures (Barghest) ou Khaimera | crâne de cervidé, ramure de glace et cage ouverte modélisées |
| Chacal des dunes | BETE_LOUP | B | Animal Variety Pack (loup) (renard) | agrandi à 0,62 m, oreilles très grandes, museau affiné |
| Loup corrompu | BETE_LOUP | B | Quadruped Fantasy Creatures (Barghest) | épaule surélevée, excroissances d'obsidienne modélisées, plaques de peau nue |
| Loup-garou | BETE_LOUP | B | Paragon Khaimera | tête de loup à remodeler, lambeaux de chemise |
| Nyrathos, rejeton de Nyx (boss) | DEMON_BRUTE | B | Paragon Sevarog / Rampage | 4 formes de phase |
| Chevalier démon | DEMON_BRUTE | B | Paragon Grux + armure (Greystone) | armure de plaques, cornes qui percent le heaume |
| Démon des ronces | DEMON_BRUTE | B | Paragon Grux | ronces modélisées et instanciées, cornes en racines |
| Forgeron des sceaux | DEMON_BRUTE | B | Paragon Grux ou Rampage | bras-marteau, sceaux rivetés |
| Horreur corrompue | DEMON_BRUTE | B | Paragon Rampage ou Grux | 3ᵉ bras, gueule dans le torse |
| Azhar, djinn des mirages (boss) | DJINN | B | Paragon Gideon (buste) | 4 bras, queue d'eau, lampe |
| Djinn des sables | DJINN | B | Paragon Gideon ou Morigesh (buste) | bas du corps remplacé par un tourbillon de sable (Niagara) |
| Néragor, le Fléau des abysses (boss) | DRAGON | B | Quadruped Fantasy Creatures (Mountain Dragon) | ailes en nageoires, collerette, corps allongé : très grosse modification |
| Tharz'ul, le Briseur des cieux (boss) | DRAGON | B | Quadruped Fantasy Creatures (Mountain Dragon) | 2ᵉ paire d'ailes, cornes en fourche |
| Varkharys, le Dévoreur de soleils (boss) | DRAGON | B | Quadruped Fantasy Creatures (Mountain Dragon) | couronne de cornes, ailes élargies, palme de queue |
| Dragon du seuil | DRAGON | B | Quadruped Fantasy Creatures (Mountain Dragon) | plaques rocheuses, queue en massue |
| Brigand des routes | GOBELIN_BRIGAND | B | MetaHuman | vêtements (manteau, chapeau, foulard) à modéliser |
| Corsaire des sirènes | GOBELIN_BRIGAND | B | MetaHuman | redingote, tricorne à modéliser |
| Pillard du désert | GOBELIN_BRIGAND | B | MetaHuman | robe, turban, voile à modéliser |
| Pillard du fjord | GOBELIN_BRIGAND | B | MetaHuman | fourrures, casque, bouclier à modéliser |
| Mère Grisebrume, reine du marais (boss) | MAGE_ROBE | B | Paragon Morigesh | racines, chaudron, échelle ×2 |
| Cultiste de Malvorak | MAGE_ROBE | B | MetaHuman | robe, masque de fer |
| Cultiste de Nyx | MAGE_ROBE | B | MetaHuman | robe, voile |
| Nécromancien | MAGE_ROBE | B | Paragon Morigesh / Gideon ou MetaHuman | robe, capuche, bâton |
| Écho de la marée | MAGE_ROBE | B | MetaHuman | matériau d'eau |
| Gardien des Astres | MAGE_ROBE | B | Paragon Aurora ou Morigesh | robe étoilée, halo |
| Mage de cendre | MAGE_ROBE | B | MetaHuman | robe brûlée |
| Mage du givre | MAGE_ROBE | B | MetaHuman | manteau de fourrure |
| Prêtre enfoui | MAGE_ROBE | B | MetaHuman (corps maigre) | robe, masque d'or, bougies |
| Momie ancienne | MOMIE | B | idem | coiffe, sceptre |
| Momie archère | MOMIE | B | squelette anatomique libre ou MetaHuman maigre | bandelettes modélisées |
| Ogre des forges | OGRE | B | Paragon Narbash | tablier, marteau, peau |
| Ogre des glaces | OGRE | B | Paragon Narbash | fourrure, massue de glace |
| Skald, géant des vents (boss) | ORC | B | Paragon Narbash ou MetaHuman agrandi | silhouette très mince, cornes de bélier |
| Durgrim, roi des mines (boss) | ORC | B | Paragon Grux (réduit) | barbe de cristal |
| Grakhul, Chef de guerre orc (boss) | ORC | B | Paragon Grux | cape, bouclier gravé |
| Bralok, roi des brigands (boss) | ORC | B | Paragon Grux ou Narbash | couronne de paille, manteau de bannières |
| Le Collecteur | ORC | B | Paragon Grux | coffre, cape |
| Mineur maudit | ORC | B | Paragon Grux (réduit) | proportions naines, cristaux, lanterne |
| Orc de la forge | ORC | B | Paragon Grux | tablier, marteau |
| Guerrier orc | ORC | B | Paragon Grux | tête d'orc (défenses), équipement |
| Nérissa, reine des sirènes (boss) | SIRENE | B | MetaHuman ou Paragon Aurora | queue, couronne, trident |
| Sirène de l'archipel | SIRENE | B | MetaHuman (buste) | queue de poisson modélisée |
| Sirène des brumes | SIRENE | B | MetaHuman | idem |
| Séraphel, gardien des îles d'Aether (boss) | SPECTRE | B | Paragon Serath | 6 ailes de lumière, armure dorée |
| Malvorak, Seigneur démon (boss) | SPECTRE | B | Paragon Sevarog | cornes, sceaux, échelle ×2,6 |
| Vaelor le Déchu (boss) | SPECTRE | B | Paragon Greystone | armure fendue, nom gratté |
| L'Oracle enfoui (boss) | SPECTRE | B | Paragon Morigesh | 6 bras, voile |
| Écho de la Brume | SPECTRE | B | Paragon Greystone | brume |
| Écho du givre | SPECTRE | B | Paragon Greystone | glace |
| Écho de l'Éclipse | SPECTRE | B | Paragon Greystone | noir + anneau |
| Gardien des Âmes | SPECTRE | B | Paragon Sevarog | lanterne-cage |
| Gardien du Silence | SPECTRE | B | Paragon Sevarog ou MetaHuman | visage de marbre |
| Spectre du dernier roi | SPECTRE | B | Paragon Greystone (armure) | matériau spectral, heaume vide |
| Ombre du Sans-Nom | SPECTRE | B | Paragon Sevarog | tête creusée, couronne d'épines |
| L'homme sans visage | SPECTRE | B | MetaHuman | visage lissé (sculpture simple) |
| Capitaine Morne, le noyé (boss) | SQUELETTE | B | squelette anatomique libre | manteau, ancre |
| Chevalier déchu | SQUELETTE | B | squelette anatomique libre | armure |
| Garde d'ossements | SQUELETTE | B | idem | cotte, arbalète |
| Gardien d'Aether | SQUELETTE | B | idem | ailes d'os |
| Gardien du temple | SQUELETTE | B | idem | os dorés |
| Gardien du trône d'Aether | SQUELETTE | B | idem | armure dorée |
| Pirate noyé | SQUELETTE | B | idem | algues, bernacles |
| Revenant noyé | SQUELETTE | B | idem | chair gonflée (sculpture organique : limite) |
| Squelette archer | SQUELETTE | B | idem | arc, carquois |
| Archer gelé | SQUELETTE | B | idem | givre |
| Harpie des cols | VOLANT_HUMANOIDE | B | Paragon Serath | ailes de rapace, pattes d'oiseau à remodeler |
| Harpie des tempêtes | VOLANT_HUMANOIDE | B | Paragon Serath | idem |
| Sylphe céleste | VOLANT_HUMANOIDE | B | Paragon Serath | ailes de lumière |
| Sylphe de cristal | VOLANT_HUMANOIDE | B | Paragon Serath | ailes et corps de cristal |
| Braise vivante | CHAUVE_SOURIS | C1 | — | créature d'effets : charbon + flammes Niagara |
| Crabe des épaves | CRABE | C1 | — | chitine rigide, débris de navire |
| Crabe géant | CRABE | C1 | — | chitine rigide, corail |
| Lumenor, colosse de cristal (boss) | GOLEM | C1 | — | prismes |
| Pyrrhos, cœur de magma (boss) | GOLEM | C1 | — | basalte, cœur de magma |
| Gorvak, golem-roi des forges (boss) | GOLEM | C1 | — | machine de forge |
| Ignaroth, gardien de braise (boss) | GOLEM | C1 | — | fonte, enclume, forge |
| Écho de la fournaise | GOLEM | C1 | — | effets |
| Élémentaire de braise | GOLEM | C1 | — | charbon + flammes |
| Élémentaire de magma | GOLEM | C1 | — | croûte + lave |
| Gardien du Volcan | GOLEM | C1 | — | basalte + lave |
| Géant des rocs | GOLEM | C1 | — | roche |
| Golem céleste | GOLEM | C1 | — | marbre, blocs flottants |
| Golem de cristal | GOLEM | C1 | — | cristal |
| Golem de fer | GOLEM | C1 | — | plaques rivetées (surfaces dures) |
| Golem de mithral | GOLEM | C1 | — | surfaces dures |
| Frelon géant | INSECTE_VOLANT | C1 | — | exosquelette rigide |
| Frelon doré | INSECTE_VOLANT | C1 | — | idem |
| Moustique géant | INSECTE_VOLANT | C1 | — | idem |
| Mannequin d'entraînement | MANNEQUIN | C1 | — | objet simple |
| Œil errant | OEIL | C1 | — | globe + matériau |
| Feu follet de brume | OEIL | C1 | — | effets |
| Œil prismatique | OEIL | C1 | — | cristal |
| Œil du Vide | OEIL | C1 | — | ombre + tentacules simples |
| Scorpion des mirages | SCORPION | C1 | — | chitine rigide |
| Serpent de Sangvert | SERPENT | C1 | — | idem |
| Serpent des mers | SERPENT | C1 | — | idem |
| Serpent des sables | SERPENT | C1 | — | idem |
| Serpent du temple | SERPENT | C1 | — | idem |
| Vipère | SERPENT | C1 | — | tube écailleux (alphas) |
| Gelée corrompue | SLIME | C1 | — | idem |
| Gelée toxique | SLIME | C1 | — | idem |
| Gelée verte | SLIME | C1 | — | volume translucide |
| Ours des glaces | BETE_GEANTE | C2 | — | aucun ours gratuit de qualité trouvé |
| Panthère d'ombre | BETE_LOUP | C2 | — | aucun félin quadrupède gratuit de qualité trouvé |
| Chauve-souris | CHAUVE_SOURIS | C2 | — | chiroptère organique, aucune base gratuite |
| Chauve-souris ardente | CHAUVE_SOURIS | C2 | — | idem chauve-souris |
| Chauve-souris de lave | CHAUVE_SOURIS | C2 | — | idem |
| Chauve-souris de mithral | CHAUVE_SOURIS | C2 | — | idem |
| Gobelin | GOBELIN_BRIGAND | C2 | — | pas de gobelin gratuit de qualité vérifié |
| Ssyrath, reine-serpent (boss) | HOMME_LEZARD | C2 | — | buste reptilien + corps de serpent |
| Sultan Zahrak, roi des sables (boss) | HOMME_LEZARD | C2 | — | reptilien |
| Gardien du Sable Rouge | HOMME_LEZARD | C2 | — | idem + carapace de grès |
| Guerrier des sables | HOMME_LEZARD | C2 | — | idem |
| Chasseur des marais | HOMME_LEZARD | C2 | — | idem |
| Chasseur lézard sauvage | HOMME_LEZARD | C2 | — | idem |
| Homme-lézard | HOMME_LEZARD | C2 | — | reptilien bipède organique |
| Salamandre | HOMME_LEZARD | C2 | — | reptile quadrupède |
| Salamandre géante | HOMME_LEZARD | C2 | — | idem |

## Ce que le créateur doit faire

- Ajouter à sa bibliothèque Epic (gratuit) : les packs Paragon cités, Paragon Minions, Quadruped Fantasy Creatures, Animal Variety Pack, et vérifier s'il possède déjà Infinity Blade.
- Les ajouter au projet depuis le lanceur Epic (versions proposées pour 5.0 à vérifier pack par pack), puis dire « vérifie ».
- Claude ne peut ni télécharger ni ouvrir l'éditeur. Pour modifier une base, il faut l'exporter en FBX depuis l'éditeur ; Claude fournira un script d'export.
