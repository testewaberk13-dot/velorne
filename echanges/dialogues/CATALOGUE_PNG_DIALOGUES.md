# Vélorne — Catalogue des PNG, lore, emplacements et utilité

> **DOCUMENT DE TRAVAIL — POUR CONSTRUIRE LES DIALOGUES.** Ce fichier réunit chaque PNG du jeu (personnages, PNJ, monstres, animaux, équipements, décors, effets, interface) avec son lore, son emplacement dans le monde et son utilité. Il sert de base pour écrire les dialogues : chaque fiche PNJ indique ce qui existe déjà et ce qui reste **à écrire**.

- Généré le 02/12/2026 par `tools/doc/generer_catalogue_png_dialogues.py` à partir des données du dépôt (jeu3d.html reste en lecture seule).
- **Source de vérité du lore** : `godot/data/brut/*.json` (copie des données de jeu3d). Tout ce qui est marqué **PROPOSITION** vient de moi, pas du jeu : à valider par le créateur avant usage (règle : lore non validé = PROPOSITION).
- Coordonnées : **tuiles** du monde (1 tuile = 1 m). Carte 288 × 504, 21 régions de 96 × 72. Brumeval : centre ≈ (48, 58).
- Les noms de chefs de primes (Garrik Bras-d'Enclume, Aldous le Sergent Déchu…) et Ulrik Braisefer suivent les décisions déjà prises.

## 0. Vue d'ensemble

Le dépôt contient **727 PNG** : **446 sont des fichiers du jeu** (catalogués ci-dessous un par un, annexe A) et **281 sont des captures de preuve** de rapports (`echanges/rapports/**`), qui ne sont pas des assets de jeu : elles sont comptées par dossier en annexe B.

| Catégorie | PNG | Rôle pour les dialogues |
|---|---:|---|
| Équipements & apparence (assets/items) | 147 | Décrire la tenue, les armes et l'allure d'un PNJ ; noms d'objets citables. |
| Textures cuites des modèles 3D (godot/data) | 130 | Aucun dialogue direct : textures de bâtiments, sols et décors 3D (lieux citables). |
| Décors & terrains (assets/env) | 44 | Lieux et accessoires que les PNJ peuvent mentionner (forge, fontaine, puits, tente…). |
| Feuilles de personnages animées (assets/demo) | 29 | Sprites des PNJ, ennemis et héros : identité visuelle de chaque personnage parlant. |
| Looks de personnages composés (assets/looks) | 26 | Fiche d'apparence de chaque archétype de PNJ/monstre : base de la voix et du ton. |
| Effets de sorts (assets/fx) | 17 | Vocabulaire de magie : les maîtres et mages décrivent ces sorts. |
| Feuilles de PNJ du village (godot/data/brumeval_v4/vie) | 14 | Les PNJ de Brumeval tels qu'ils apparaissent dans Godot (14 feuilles). |
| Petits monstres animés (assets/mon) | 10 | Créatures de la forêt : cris, plaintes de villageois, quêtes de chasse. |
| Animaux du village (godot/data/brumeval_v4/vie) | 8 | Ambiance du village : remarques des PNJ sur les bêtes. |
| Icônes d'application et vignette web | 8 | Aucun dialogue. |
| Interface (assets/ui) | 7 | Icônes de sorts et d'objets : textes d'aide, noms de sorts. |
| Outil de test GUT (hors jeu) | 6 | Aucun dialogue. |
| **Total fichiers de jeu** | **446** | |
| Captures de rapports (hors jeu) | 281 | Preuves de tests ; aucun usage de dialogue. |

**À savoir avant d'écrire** :

1. Les PNG de `assets/` appartiennent à **jeu3d.html (gelé)**. C'est la **source de vérité du lore** (noms, rôles, lieux, quêtes) ; Godot reprend ces données. Les 14 feuilles de PNJ de `godot/data/brumeval_v4/vie/` sont celles que le village de Brumeval utilise déjà dans Godot.
2. La direction artistique officielle est « stylisé 3D HD » : les sprites 2D servent surtout de **référence d'identité** (qui est qui, quelle tenue) tant que les modèles 3D définitifs ne sont pas faits.
3. `jeu3d` référence aussi des PNG « gen/ » (cactus, palmier, pilier, ossements, portail sombre…) **générés à l'exécution et absents du dépôt** : ils ne sont pas comptés ici ; leurs noms apparaissent dans les fiches de décors.

## 1. Mode d'emploi des fiches PNJ

Chaque fiche donne : le sprite (PNG), le rôle, le lieu exact, **ce qui existe déjà** dans le jeu (biographie, répliques de repos, quêtes données, lignes contextuelles) et **ce qui reste à écrire**.

Statuts utilisés :

- ✅ **existant** : texte déjà dans le jeu (copié tel quel).
- ✍️ **à écrire** : rien n'existe encore, à construire avec le créateur.
- 🟡 **PROPOSITION** : suggestion de ma part, non validée.

**Grille d'une fiche dialogue complète** (à remplir pour chaque PNJ) :

1. Première rencontre (accueil).  2. Rencontres suivantes (3 répliques de repos minimum).  3. Service (boutique, forge, leçon…) : ouverture, succès, refus, adieux.  4. Quêtes : proposition, rappel, réussite, échec.  5. Réaction à la réputation (7 rangs) et à la relation (6 niveaux).  6. Réactions au monde : jour/nuit, météo, après la mort du boss de la région, après un évènement.  7. Réplique de voyageur qui renvoie vers un autre PNJ.

**Réputation (7 rangs, seuils 0/100/300/700/1500/3000/6000)** : Inconnu, Connu, Reconnu, Apprécié, Respecté, Éminent, Légendaire.

Phrases d'accueil existantes selon le rang de réputation (déjà dans le jeu) :

- ✅ Rang 0 — Inconnu : *(rien)*
- ✅ Rang 1 — Connu : « On m'a parlé de toi. »
- ✅ Rang 2 — Reconnu : « Ton nom revient souvent chez nous. »
- ✅ Rang 3 — Apprécié : « Toujours un plaisir de te voir. »
- ✅ Rang 4 — Respecté : « Tu as notre respect. »
- ✅ Rang 5 — Éminent : « Nos portes te sont grandes ouvertes, ami. »
- ✅ Rang 6 — Légendaire : « Une légende parmi nous ! »

**Relation avec un PNJ (6 niveaux)** : Méfiance, Indifférence, Connaissance, Confiance, Amitié, Lien profond.

**Factions (9)** :

- `garde` — **Garde des Routes** : Protège les routes et les voyageurs. Réputation : chasser les monstres, aider les villages.
- `artisans` — **Cercle des Artisans** : Forgerons, alchimistes et fabricants. Réputation : fabriquer et améliorer. Effet : réduction chez les marchands.
- `cartographes` — **Cartographes de l'Aube** : Explorateurs qui dressent la carte de Vélorne. Réputation : explorer. Effet : voyage rapide moins cher.
- `vivant` — **Gardiens du Vivant** : Veillent sur les marais et les créatures. Réputation : libérer les marais.
- `navigateurs` — **Ligue des Navigateurs** : Maîtres des mers et des côtes (régions maritimes à venir).
- `archives` — **Veilleurs des Archives** : Gardiens du savoir ancien. Réputation : remplir le codex.
- `cendre` — **Ordre de la Cendre** : Ordre forgé au cœur du volcan. Réputation : briser le sceau du cratère.
- `pacte` — **Pacte des Peuples Libres** : Alliance des peuples du désert et des cimes. Réputation : briser les sceaux du désert et des Pics.
- `voile` — **Veilleurs du Voile** : Surveillent la frontière entre le monde et Nyx. Réputation : affronter Malvorak.

## 2. Les PNG de personnages (looks) : qui les utilise

Chaque « look » est un archétype visuel. Voici pour chacun : ses fichiers PNG, ce qu'il représente, et les personnages qui le portent.

### `dark_mage`

- **Fichiers PNG** : `assets/looks/dark_mage.png` (1024×199)
- **Représente** : Mage noir (ennemi, lanceurs de sorts, sirènes, cultistes).
- **Utilisé par 18 types d'ennemis** (voir section 5).

### `demon_brute`

- **Fichiers PNG** : `assets/looks/demon_brute.png` (1024×198)
- **Représente** : Brute démoniaque (ennemi, démons, magma).
- **Utilisé par 16 types d'ennemis** (voir section 5).

### `goblin_rogue`

- **Fichiers PNG** : `assets/looks/goblin_rogue.png` (1024×185), `assets/demo/goblin_rogue_walk.png` (576×256), `assets/demo/goblin_rogue_slash.png` (384×256)
- **Représente** : Gobelin voleur (ennemi).
- **Utilisé par 5 types d'ennemis** (voir section 5).

### `king_specter`

- **Fichiers PNG** : `assets/looks/king_specter.png` (1024×194)
- **Représente** : Spectre royal (ennemi, esprits et gardiens).
- **Utilisé par 10 types d'ennemis** (voir section 5).

### `lizard_spearman`

- **Fichiers PNG** : `assets/looks/lizard_spearman.png` (1024×198)
- **Représente** : Homme-lézard lancier (ennemi, tribus des sables et marais).
- **Utilisé par 9 types d'ennemis** (voir section 5).

### `npc_alchemist`

- **Fichiers PNG** : `assets/looks/npc_alchemist.png` (1024×50), `assets/demo/npc_alchemist_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_alchemist_walk.png` (576×512)
- **Représente** : Alchimiste/herboriste. Potions, plantes.
- **Porté par 6 PNJ** : Eldrin l'alchimiste (Forêt de Sylvemousse / Brumeval) ; Brin l'alchimiste (Marais de Grisebrume) ; Rhogar l'herboriste (Jungle Sangvert) ; Nyra la purificatrice (Terres Corrompues) ; Liora, herboriste (Forêt de Sylvemousse / Brumeval) ; Miri, jeune cueilleuse (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 curieux, précis sur les ingrédients, humour sec (proposition)

### `npc_archmage`

- **Fichiers PNG** : `assets/looks/npc_archmage.png` (1024×172), `assets/demo/npc_archmage_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_archmage_walk.png` (576×512)
- **Représente** : Maître Mage (robe longue, autorité).
- **Porté par 2 PNJ** : Orvael, Maître Mage (Forêt de Sylvemousse / Brumeval) ; Maître Odran (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 autorité calme, pédagogue (proposition)

### `npc_artisan`

- **Fichiers PNG** : `assets/looks/npc_artisan.png` (1024×50), `assets/demo/npc_artisan_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_artisan_walk.png` (576×512)
- **Représente** : Artisan. Fabrication, troc.
- **Porté par 2 PNJ** : Maëlys l'artisane (Forêt de Sylvemousse / Brumeval) ; Griv, gobelin repenti (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 pragmatique, fier de son travail (proposition)

### `npc_elder`

- **Fichiers PNG** : `assets/looks/npc_elder.png` (1024×49), `assets/demo/npc_elder_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_elder_walk.png` (576×512)
- **Représente** : Vieillard/ancien (robe sobre, barbe). Donneurs de quêtes et mémoire du lieu.
- **Porté par 3 PNJ** : Ancien Théobald (Forêt de Sylvemousse / Brumeval) ; Esprit d'Aldaran (Citadelle de Malvorak) ; Eryndor, elfe des premiers âges (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 voix âgée, posée, mémoire longue (proposition)

### `npc_guard`

- **Fichiers PNG** : `assets/looks/npc_guard.png` (1024×220), `assets/demo/npc_guard_walk.png` (576×256), `assets/demo/npc_guard_slash.png` (512×256), `godot/data/brumeval_v4/vie/npc_guard_walk.png` (576×512), `godot/data/brumeval_v4/vie/npc_guard_slash.png` (512×512)
- **Représente** : Garde en armure légère. Chefs de refuge, gardes, saga.
- **Porté par 21 PNJ** : Garde Aldric (Forêt de Sylvemousse / Brumeval) ; Rowan, chasseur de primes (Forêt de Sylvemousse / Brumeval) ; Nadir, chef caravanier (Désert d'Arkhan) ; Orélia, veilleuse des cimes (Pics de Givrenuit) ; Mère Odile, guérisseuse (Marais de Grisebrume) ; Kaïra, gardienne de la forge (Cratère de Cendrefeu) ; Nyméa, capitaine du port (Côte des Épaves) ; Samir, intendant des Blés (Plaines d'Or) ; Vaëlys, éclaireuse de Sangvert (Jungle Sangvert) ; Ilyane, gardienne de l'oasis (Oasis des Mirages) ; Haldor, seigneur de la forteresse (Monts de Fer) ; Ysold, gardienne du refuge (Hurlevents) ; Maelor, maître du port (Fjord des Baleines) ; Vess, cheffe de l'archipel (Archipel des Sirènes) ; Luthen, dresseur de griffons (Îles flottantes d'Aether) ; Drazek, chef du dernier bastion (Terres Corrompues) ; Iska, gardienne des cavernes (Cavernes de Lave) ; Odo, éleveur des Plaines (Plaines d'Or) ; Oraz, dresseur de bêtes (Désert d'Arkhan) ; Tarek, garde caravanier (Désert d'Arkhan) ; Kaelor, chevalier repenti (Citadelle de Malvorak)
- **Ton de voix** : 🟡 direct, vigilant, phrases courtes (proposition)

### `npc_m_arc`

- **Fichiers PNG** : `assets/looks/npc_m_arc.png` (1024×227), `assets/demo/npc_m_arc_walk.png` (1152×512), `godot/data/brumeval_v4/vie/npc_m_arc_walk.png` (1152×512)
- **Représente** : Maître d'armes — style arc (aussi éclaireurs et chasseurs).
- **Porté par 3 PNJ** : Sylwen la chasseuse (Forêt de Sylvemousse / Brumeval) ; Orlan, cartographe (Forêt de Sylvemousse / Brumeval) ; Kaël, chasseur (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 calme, concentré, nature (proposition)

### `npc_m_bouclier`

- **Fichiers PNG** : `assets/looks/npc_m_bouclier.png` (1024×155), `assets/demo/npc_m_bouclier_walk.png` (576×256), `assets/demo/npc_m_bouclier_slash.png` (384×256)
- **Représente** : Maître d'armes — style bouclier.
- **Porté par 1 PNJ** : Gardien Bram (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 stoïque, protecteur (proposition)

### `npc_m_dagues`

- **Fichiers PNG** : `assets/looks/npc_m_dagues.png` (1024×99)
- **Représente** : Maître d'armes — style dagues.
- **Porté par 2 PNJ** : Vesh l'Ombre (Forêt de Sylvemousse / Brumeval) ; Veyra, chasseuse de démons (Vallée des Ombres)
- **Ton de voix** : 🟡 ironique, chuchoté, ombre (proposition)

### `npc_m_epee`

- **Fichiers PNG** : `assets/looks/npc_m_epee.png` (1024×156), `assets/demo/npc_m_epee_walk.png` (576×256), `assets/demo/npc_m_epee_slash.png` (768×512), `godot/data/brumeval_v4/vie/npc_m_epee_walk.png` (576×512), `godot/data/brumeval_v4/vie/npc_m_epee_slash.png` (768×512)
- **Représente** : Maître d'armes — style épée.
- **Porté par 2 PNJ** : Kaelen, maîtresse d'armes (Forêt de Sylvemousse / Brumeval) ; Theryn, maître de l'Arène (Plaines d'Or)
- **Ton de voix** : 🟡 discipline, exigeante (proposition)

### `npc_m_faux`

- **Fichiers PNG** : `assets/looks/npc_m_faux.png` (1024×158)
- **Représente** : Maître d'armes — style faux.
- **Porté par 1 PNJ** : Morvane le faucheur (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 sombre, philosophe de la mort (proposition)

### `npc_m_katana`

- **Fichiers PNG** : `assets/looks/npc_m_katana.png` (1024×178)
- **Représente** : Maître d'armes — style katana.
- **Porté par 1 PNJ** : Maître Ren (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 économe de mots, exigeant (proposition)

### `npc_m_lance`

- **Fichiers PNG** : `assets/looks/npc_m_lance.png` (1024×372), `assets/demo/npc_m_lance_walk.png` (1152×512), `assets/demo/npc_m_lance_slash.png` (1536×768)
- **Représente** : Maître d'armes — style lance.
- **Porté par 1 PNJ** : Tarik des marais (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 patient, rusé (proposition)

### `npc_mage`

- **Fichiers PNG** : `assets/looks/npc_mage.png` (1024×115), `assets/demo/npc_mage_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_mage_walk.png` (576×512)
- **Représente** : Mage/érudit. Magie, savoirs.
- **Porté par 9 PNJ** : Isolde la mage (Forêt de Sylvemousse / Brumeval) ; Sœur Brume (Pics de Givrenuit) ; Aelion, archéologue (Forêt de Cristal) ; Morwen, veilleuse du Voile (Vallée des Ombres) ; Eshara, archéologue d'Aether (Îles flottantes d'Aether) ; Orvann, archéologue du temple (Temple Enfoui) ; Selyne, la vieille voyante (Forêt de Sylvemousse / Brumeval) ; Iséria, oracle des défis (Plaines d'Or) ; Elyndra, gardienne des maîtrises (Forêt de Cristal)
- **Ton de voix** : 🟡 mesurée, savante, un peu mystérieuse (proposition)

### `npc_merchant`

- **Fichiers PNG** : `assets/looks/npc_merchant.png` (1024×50), `assets/demo/npc_merchant_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_merchant_walk.png` (576×512)
- **Représente** : Marchand/colporteur. Boutiques et voyageurs.
- **Porté par 21 PNJ** : Maëlle la marchande (Forêt de Sylvemousse / Brumeval) ; Zaïra la marchande (Désert d'Arkhan) ; Tavik le colporteur (Pics de Givrenuit) ; Gobo le passeur (Marais de Grisebrume) ; Pyra la marchande (Cratère de Cendrefeu) ; Corven le marin (Côte des Épaves) ; Nahlia la marchande (Plaines d'Or) ; Miriel, gardienne des éclats (Forêt de Cristal) ; Kharim le caravanier (Oasis des Mirages) ; Freya la marchande (Monts de Fer) ; Eirik le colporteur (Hurlevents) ; Selka la receleuse (Vallée des Ombres) ; Olyss la baleinière (Fjord des Baleines) ; Neroth le pêcheur de perles (Archipel des Sirènes) ; Caldris le marchand d'éclats (Îles flottantes d'Aether) ; Varn le marchand de minerai (Mines de Mithral) ; Nymor le copiste (Temple Enfoui) ; Bérick, marchand ambulant (Forêt de Sylvemousse / Brumeval) ; Bérick, marchand ambulant (Désert d'Arkhan) ; Eolan, barde itinérant (Forêt de Sylvemousse / Brumeval) ; Rhovan, marchand des routes (Plaines d'Or)
- **Ton de voix** : 🟡 bavard, chaleureux, parle de prix et de routes (proposition)

### `npc_relic`

- **Fichiers PNG** : `assets/looks/npc_relic.png` (1024×49), `assets/demo/npc_relic_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_relic_walk.png` (576×512)
- **Représente** : Spécialiste des reliques / archéologue. Histoires d'objets.
- **Porté par 6 PNJ** : Séraphine, spécialiste des reliques (Forêt de Sylvemousse / Brumeval) ; Néria, fille du fossoyeur (Forêt de Sylvemousse / Brumeval) ; Néria, voyageuse (Côte des Épaves) ; Yrsa, dresseuse de lynx (Pics de Givrenuit) ; Sareth, archéologue d'Aether (Îles flottantes d'Aether) ; Althéa, collectionneuse (Forêt de Sylvemousse / Brumeval)
- **Ton de voix** : 🟡 passionné, parle d'histoires d'objets (proposition)

### `npc_runemaster`

- **Fichiers PNG** : `assets/looks/npc_runemaster.png` (1024×115), `assets/demo/npc_runemaster_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_runemaster_walk.png` (576×512)
- **Représente** : Maître runique / archiviste / prêtre. Runes, archives, rites.
- **Porté par 5 PNJ** : Thalor, maître runique (Forêt de Sylvemousse / Brumeval) ; Ember, maître runique (Cratère de Cendrefeu) ; Édran, archiviste (Forêt de Sylvemousse / Brumeval) ; Thalwen, druide de la canopée (Jungle Sangvert) ; Amon, prêtre déchu (Terres Corrompues)
- **Ton de voix** : 🟡 solennel, parle en formules et en symboles (proposition)

### `npc_smith`

- **Fichiers PNG** : `assets/looks/npc_smith.png` (1024×49), `assets/demo/npc_smith_walk.png` (576×256), `godot/data/brumeval_v4/vie/npc_smith_walk.png` (576×512)
- **Représente** : Forgeron (tablier). Forge, bûcherons.
- **Porté par 10 PNJ** : Borin le forgeron (Forêt de Sylvemousse / Brumeval) ; Hakim le forgeron (Désert d'Arkhan) ; Dorn, maître de forge (Cratère de Cendrefeu) ; Sira la charpentière (Côte des Épaves) ; Dorgan le forgeron (Monts de Fer) ; Délian le charpentier (Fjord des Baleines) ; Brann, contremaître des mines (Mines de Mithral) ; Ulrik Braisefer, forgeron du magma (Cavernes de Lave) ; Torven, bûcheron (Forêt de Sylvemousse / Brumeval) ; Varkos, forge des légendes (Cavernes de Lave)
- **Ton de voix** : 🟡 voix rude, concrète, vocabulaire d'atelier (proposition)

### `orc_chief`

- **Fichiers PNG** : `assets/looks/orc_chief.png` (1024×391)
- **Représente** : Chef orc (boss de la forêt : Grakhul).
- **Utilisé par 1 types d'ennemis** (voir section 5).

### `orc_warrior`

- **Fichiers PNG** : `assets/looks/orc_warrior.png` (1024×198), `assets/demo/orc_warrior_walk.png` (576×256), `assets/demo/orc_warrior_slash.png` (1152×768)
- **Représente** : Guerrier orc (ennemi, aussi géants et seigneurs de guerre).
- **Utilisé par 12 types d'ennemis** (voir section 5).

### `skeleton_archer`

- **Fichiers PNG** : `assets/looks/skeleton_archer.png` (1024×221), `assets/demo/skeleton_archer_walk.png` (1152×512)
- **Représente** : Squelette archer (ennemi, morts-vivants).
- **Utilisé par 12 types d'ennemis** (voir section 5).

### `wolf_brute`

- **Fichiers PNG** : `assets/looks/wolf_brute.png` (1024×144), `assets/demo/wolf_brute_walk.png` (576×256), `assets/demo/wolf_brute_slash.png` (1152×768)
- **Représente** : Loup brute (ennemi, aussi compagnon Panthère d'ombre).
- **Utilisé par 11 types d'ennemis** (voir section 5).

## 3. Les PNJ (96) : fiches par région

Avant chaque série de fiches, le **dossier de région** rassemble le lore existant qu'un PNJ de cette région peut évoquer : boss, lieux de lore, monstres, paroles de refuge.

### Région : Forêt de Sylvemousse / Brumeval

**Dossier de région (lore existant à évoquer)**

- Zones : Camp gobelin ; Cimetière oublié ; Clairière du Chef Orc ; Forêt de Sylvemousse ; Village de Brumeval
- Boss : **Grakhul, Chef de guerre orc** (`boss_orc_chief`) en (48, 7)
  - ✅ Indice de lore sur sa dépouille : Sur le bouclier de Grakhul, un cercle brisé gravé, et une fiole vide : quelqu'un lui avait donné du courage en bouteille.
- Monstres rencontrés : Gelée verte ×7, Frelon géant ×4, Gobelin ×4, Chauve-souris ×3, Squelette archer ×3, Guerrier orc ×3, Homme-lézard ×3, Vipère ×2, Loup-garou ×2, Œil errant ×2, Nécromancien ×1, Démon des ronces ×1, Grakhul, Chef de guerre orc ×1
- Lieux de lore (15) :
  - **L'étang de Sylwen** (26, 37) — Une pierre plate au bord de l'eau. On y a gravé des encoches : une par saison de pêche. Les dernières sont récentes, puis plus rien depuis l'automne.
  - **Le Chêne des serments** (42, 30) — Au pied d'un chêne immense, des dizaines de rubans délavés sont noués aux racines. Les gens de Brumeval venaient s'y promettre des choses. Plus personne ne vient.
  - **La borne de la route de l'est** (60, 35) — Une borne de pierre, couverte de mousse : « BRUMEVAL — 2 lieues · ARKHAN — 9 lieues ». Quelqu'un a gratté le mot « Arkhan » avec un couteau.
  - **La souche noire** (22, 29) — Un arbre mort, noirci comme par un feu qui n'aurait pas brûlé. Sur l'écorce, un symbole tracé à la cendre : un cercle brisé en son milieu.
  - **La source de la forêt** (23, 44) — L'eau sort d'entre deux pierres. Elle a un reflet gris, et les herbes autour sont jaunies sur un pas de large.
  - **La tombe sans nom** (12, 9) — Une tombe plus ancienne que les autres. Aucun nom : seulement une couronne gravée, fendue en deux, et une date effacée par le temps.
  - **La stèle de l'Éclipse** (21, 15) — « Ici reposent ceux qui ont tenu pendant les Cent Nuits. Le soleil n'est pas revenu pour eux ; il est revenu grâce à eux. »
  - **L'ossuaire** (9, 19) — Des ossements rangés avec soin, comme si quelqu'un continuait de les entretenir. Sur le mur, une phrase : « Le roi est tombé ici. Le souffle est resté. »
  - **Le cercle de la brume** (17, 12) — Des pierres disposées en cercle, à l'endroit où la brume est la plus épaisse. L'air y est froid, même en plein jour.
  - **Le butin du camp gobelin** (80, 33) — Près du feu des gobelins, un coffre de marchand frappé des initiales « B. » : le coffre de Bérick, encore fermé.
  - **La lanterne de la porte nord** (49, 48) — La lanterne est éteinte. Au fond du verre, une fine poussière grise, froide au toucher, qui ne ressemble à aucune cendre.
  - **La lanterne de la porte ouest** (28, 59) — Éteinte, elle aussi. La même poussière grise. Quelqu'un — ou quelque chose — a soufflé dessus.
  - **La lanterne du chemin de l'est** (70, 57) — Éteinte. La poussière forme une traînée qui mène hors du village, vers le nord-ouest.
  - **Le Puits d'Aube** (86, 9) — Un puits de pierre blanche, intact au milieu des ronces. Sur la margelle, le soleil levant des Cartographes de l'Aube, et ces mots : « Ce que l'on cherche vraiment se trouve toujours un peu plus loin. »
  - **Les restes du camp de Grakhul** (49, 9) — Les tentes de Grakhul ont brûlé. Parmi les cendres, un morceau de cire noire fondue, frappée d'un cercle brisé.

#### Ancien Théobald

- **PNG** : `npc_elder` — `assets/looks/npc_elder.png`, `assets/demo/npc_elder_walk.png`, `godot/data/brumeval_v4/vie/npc_elder_walk.png`
- **Rôle** : `quest` — Donneur de quêtes principal du village.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (46.0, 60.2)
- ✅ **Ligne contextuelle** (condition `() => narrDone('q008')`) : « Selyne m'a tout raconté. Un souffle de Nyx, ici, sous nos pieds, depuis la mort d'Aldaran… Et nous appelions ça « le temps ». Brumeval te doit plus qu'il ne saura jamais. »
- ✅ **Ligne contextuelle** (condition `() => typeof sagaDone === 'function' && sagaDone()`) : « Les enfants jouent aux héros dans la rue. Devine qui ils imitent. »
- ✅ **Ligne contextuelle** (condition `() => typeof sagaDone === 'function' && sagaDone() && !narrDone('q067')`) : « Un vieil homme est arrivé au village et dit t'attendre. Maître Odran, qu'il s'appelle. Personne ne l'a vu entrer. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix âgée, posée, mémoire longue (proposition)

#### Borin le forgeron

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `smith` — Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (59.5, 54.6)
- ✅ **Ligne contextuelle** (condition `() => typeof sagaDone === 'function' && sagaDone()`) : « Malvorak, vaincu ! Je vais forger une statue. Bon, une petite statue. Une figurine, disons. »
- ✅ **Habitant du village (routine)** : « Borin le forgeron » — domicile `auberge` — feuille `npc_smith_walk` — emploi du temps : 0 h aub_lit (sleep) ; 6.5 h forge_enclume (work) ; 12 h aub_t3 (sit) ; 13 h forge_enclume (work) ; 18 h aub_t3 (sit) ; 22 h aub_lit (sleep)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`, reprises de jeu3d ; elles changent selon l'heure et les secrets trouvés ; chaque réplique est précédée d'un « Bonjour ! », « Bonsoir. » ou « Bonne journée. » selon l'heure) :
  - « *CLANG* — Hm ? Ah, un visiteur. »
  - « Je forge des fers pour l'écurie et des clous pour Torven. Les épées, c'est pour les gens pressés. »
  - « Laisse-moi manger en paix, j'ai tapé le fer toute la journée. »
- ✍️ **À écrire** : textes de service (ouverture, succès, refus, adieux) ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Maëlle la marchande

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (55.1, 61.6)
- ✅ **Ligne contextuelle** (condition `() => narrWs('lanternes')`) : « Les lanternes ont tenu toute la nuit ! Les clients reviennent après le coucher du soleil. Maëlys ne parle que de toi. »
- ✅ **Habitant du village (routine)** : « Maëlys la marchande » — domicile `echoppe` — feuille `npc_merchant_walk` — emploi du temps : 0 h echoppe_lit (sleep) ; 7 h etal_maelle (work) ; 12 h aub_t2 (sit) ; 13.5 h etal_maelle (work) ; 17.5 h echoppe_comptoir (work) ; 19 h fontaine_1 (chat) ; 21 h echoppe_lit (sleep)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`, reprises de jeu3d ; elles changent selon l'heure et les secrets trouvés ; chaque réplique est précédée d'un « Bonjour ! », « Bonsoir. » ou « Bonne journée. » selon l'heure) :
  - « La fête ! Tout le monde est sur la place. Prends une pomme, c'est offert. »
  - «  Pommes, épices, fil de laine — tout ce qu'il faut à Brumeval. »
  - « Si tu passes par la ferme, dis à Gaspard que j'attends ses œufs. »
  - «  Je ferme bientôt. Reviens demain matin. »
- ✍️ **À écrire** : textes de service (ouverture, succès, refus, adieux) ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Isolde la mage

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `mage` — Mage/érudit : lore magique et conseils de sorts.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (51.2, 45.5)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Garde Aldric

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `guard` — Garde : sécurité du village, informations de ronde.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (48.0, 33.0)
- ✅ **Ligne contextuelle** (condition `() => G.flags.bossDead && !narrDone('q008')`) : « Depuis que Grakhul est tombé, je dors mieux. Mais regarde vers le nord-ouest, la nuit : la brume du cimetière, elle, ne dort pas. »
- ✅ **Ligne contextuelle** (condition `() => narrDone('q008')`) : « Pour la première fois depuis mon enfance, je vois le cimetière depuis la porte. Plus de brume. C'est toi qu'on doit remercier, paraît-il. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('seuil_ouvert')`) : « On dit que tu as ouvert la porte du Monde des Dragons. Moi, je garde toujours la porte de Brumeval. Chacun sa porte. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Maëlys l'artisane

- **PNG** : `npc_artisan` — `assets/looks/npc_artisan.png`, `assets/demo/npc_artisan_walk.png`, `godot/data/brumeval_v4/vie/npc_artisan_walk.png`
- **Rôle** : `artisan` — Artisane : fabrication d'objets.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (62.2, 60.4)
- ✅ **Ligne contextuelle** (condition `() => narrWs('lanternes')`) : « Les runes tiennent. Aucune lanterne ne s'est éteinte depuis. Thalor dit que c'est du beau travail. Je dis que c'est grâce à toi. »
- ✅ **Mission donnée Q002** — Les lanternes éteintes (arc a1, niveau 3) : Chaque nuit, les lanternes des portes de Brumeval s'éteignent toutes seules. Maëlys, qui les fabrique, est persuadée qu'il ne s'agit pas du vent.
  - Déclencheur : Édran t'a conseillé d'aller voir Maëlys.
  - Proposition (déjà écrite) : « Mes lanternes sont les meilleures de la région, et pourtant elles s'éteignent. Toutes. Chaque nuit. Va regarder celles des **portes du village** — nord, ouest et le chemin de l'est. Dis-moi ce que tu vois. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : pragmatique, fier de son travail (proposition)

#### Eldrin l'alchimiste

- **PNG** : `npc_alchemist` — `assets/looks/npc_alchemist.png`, `assets/demo/npc_alchemist_walk.png`, `godot/data/brumeval_v4/vie/npc_alchemist_walk.png`
- **Rôle** : `alchimie` — Alchimiste : potions et transmutations. Dialogue : recettes, mise en garde sur les ingrédients.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (32.5, 59.5)
- ✅ **Ligne contextuelle** (condition `() => narrWs('source')`) : « L'eau de la source est redevenue pure. Liora et moi n'étions pas d'accord sur grand-chose, mais là-dessus, si. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : curieux, précis sur les ingrédients, humour sec (proposition)

#### Thalor, maître runique

- **PNG** : `npc_runemaster` — `assets/looks/npc_runemaster.png`, `assets/demo/npc_runemaster_walk.png`, `godot/data/brumeval_v4/vie/npc_runemaster_walk.png`
- **Rôle** : `runique` — Maître runique : runes et enchâssements. Dialogue : explication des runes, coût, avertissements.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (43.0, 62.8)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : solennel, parle en formules et en symboles (proposition)

#### Séraphine, spécialiste des reliques

- **PNG** : `npc_relic` — `assets/looks/npc_relic.png`, `assets/demo/npc_relic_walk.png`, `godot/data/brumeval_v4/vie/npc_relic_walk.png`
- **Rôle** : `reliques` — Spécialiste des reliques : identification, échange, effets des reliques.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (41.5, 65.6)
- ✅ **Ligne contextuelle** (condition `() => narrDone('q006') && G.quests.roi >= 5`) : « « Le souffle est resté »… J'ai apaisé le corps du roi avec toi, sans comprendre que son dernier souffle hantait encore le cimetière. Les reliques ne disent pas tout. »
- ✅ **Ligne contextuelle** (condition `() => NS().ws.choix_medaillon === 'relique'`) : « Ce médaillon n'est pas un bijou : c'est une clé d'Aether. Je n'ai pas encore trouvé la serrure. Mais je la trouverai. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : passionné, parle d'histoires d'objets (proposition)

#### Orvael, Maître Mage

- **PNG** : `npc_archmage` — `assets/looks/npc_archmage.png`, `assets/demo/npc_archmage_walk.png`, `godot/data/brumeval_v4/vie/npc_archmage_walk.png`
- **Rôle** : `archmage` — Maître Mage : magie, affinités, rituel d'éveil. Dialogue : éveil de la magie, familles, conseils de progression.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (66.5, 58.5)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : autorité calme, pédagogue (proposition)

#### Kaelen, maîtresse d'armes

- **PNG** : `npc_m_epee` — `assets/looks/npc_m_epee.png`, `assets/demo/npc_m_epee_walk.png`, `assets/demo/npc_m_epee_slash.png`, `godot/data/brumeval_v4/vie/npc_m_epee_walk.png`, `godot/data/brumeval_v4/vie/npc_m_epee_slash.png`
- **Rôle** : `master` (style `epee`) — Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (33.5, 54.5)
- ✅ **Enseigne** : style `epee` — niveau requis 1 — lieu : au terrain d'entraînement, à l'ouest du village
- ✅ **Salutation** : « L'épée est le premier langage du combattant : garde, frappe, déplacement. Tout le reste en découle. »
- ✍️ **À écrire** : texte de leçon, fin d'apprentissage ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : discipline, exigeante (proposition)

#### Maître Ren

- **PNG** : `npc_m_katana` — `assets/looks/npc_m_katana.png`
- **Rôle** : `master` (style `katana`) — Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (63.7, 40.0)
- ✅ **Enseigne** : style `katana` — niveau requis 3 — lieu : à l'orée du camp gobelin, à l'est de la forêt
- ✅ **Salutation** : « Le sabre ne pardonne aucune hésitation. Un seul geste, parfait, vaut mieux que dix coups maladroits. »
- ✍️ **À écrire** : texte de leçon, fin d'apprentissage ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : économe de mots, exigeant (proposition)

#### Sylwen la chasseuse

- **PNG** : `npc_m_arc` — `assets/looks/npc_m_arc.png`, `assets/demo/npc_m_arc_walk.png`, `godot/data/brumeval_v4/vie/npc_m_arc_walk.png`
- **Rôle** : `master` (style `arc`) — Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (30.0, 40.5)
- ✅ **Enseigne** : style `arc` — niveau requis 2 — lieu : près de l'étang, à l'ouest de la forêt
- ✅ **Salutation** : « Respire, vise, relâche. La flèche part avant que l'ennemi ne sache qu'il est vu. »
- ✍️ **À écrire** : texte de leçon, fin d'apprentissage ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : calme, concentré, nature (proposition)

#### Morvane le faucheur

- **PNG** : `npc_m_faux` — `assets/looks/npc_m_faux.png`
- **Rôle** : `master` (style `faux`) — Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Forêt de Sylvemousse » — tuile (29.5, 24.5)
- ✅ **Enseigne** : style `faux` — niveau requis 4 — lieu : à l'entrée du cimetière oublié, au nord-ouest
- ✅ **Salutation** : « La faux moissonne large. Celui qui la maîtrise ne se bat jamais contre un seul ennemi. »
- ✍️ **À écrire** : texte de leçon, fin d'apprentissage ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : sombre, philosophe de la mort (proposition)

#### Gardien Bram

- **PNG** : `npc_m_bouclier` — `assets/looks/npc_m_bouclier.png`, `assets/demo/npc_m_bouclier_walk.png`, `assets/demo/npc_m_bouclier_slash.png`
- **Rôle** : `master` (style `bouclier`) — Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (51.1, 47.1)
- ✅ **Enseigne** : style `bouclier` — niveau requis 2 — lieu : à la porte nord du village
- ✅ **Salutation** : « Un bouclier n'est pas une protection : c'est une arme qui refuse de céder. »
- ✍️ **À écrire** : texte de leçon, fin d'apprentissage ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : stoïque, protecteur (proposition)

#### Vesh l'Ombre

- **PNG** : `npc_m_dagues` — `assets/looks/npc_m_dagues.png`
- **Rôle** : `master` (style `dagues`) — Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (68.5, 53.5)
- ✅ **Enseigne** : style `dagues` — niveau requis 3 — lieu : dans les ruelles à l'est du village
- ✅ **Salutation** : « Vite, bas, invisible. Les dagues frappent là où l'ennemi ne regarde pas. »
- ✍️ **À écrire** : texte de leçon, fin d'apprentissage ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : ironique, chuchoté, ombre (proposition)

#### Tarik des marais

- **PNG** : `npc_m_lance` — `assets/looks/npc_m_lance.png`, `assets/demo/npc_m_lance_walk.png`, `assets/demo/npc_m_lance_slash.png`
- **Rôle** : `master` (style `lance`) — Maître d'armes : enseigne un style de combat (niveau requis). Dialogue : salutation, conditions, leçon, fin d'apprentissage.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (57.5, 69.5)
- ✅ **Enseigne** : style `lance` — niveau requis 3 — lieu : au sud-est du village
- ✅ **Salutation** : « La lance garde la distance. Celui qui l'approche s'empale sur sa propre impatience. »
- ✍️ **À écrire** : texte de leçon, fin d'apprentissage ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : patient, rusé (proposition)

#### Rowan, chasseur de primes

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `saga` — Chef de saga régionale : introduit le boss de la région, récompense à la victoire.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (44.0, 52.0)
- ✅ **Quête secondaire** — Nuisibles de la forêt : Les gelées, abeilles et serpents saccagent nos récoltes. Élimines-en **8**. (récompense 90 or, 60 XP)
- ✅ **Quête secondaire** — Archers du cimetière : Des archers squelettes tirent sur les voyageurs, à l'ouest. Détruis-en **6**. (récompense 160 or, 100 XP)
- ✅ **Quête secondaire** — Crocs de bêtes : Rapporte-moi **4 crocs de bête** (loups, chacals, serpents) : un artisan en a besoin. (récompense 140 or, 80 XP)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Édran, archiviste

- **PNG** : `npc_runemaster` — `assets/looks/npc_runemaster.png`, `assets/demo/npc_runemaster_walk.png`, `godot/data/brumeval_v4/vie/npc_runemaster_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (38.5, 58.5)
- ✅ **Biographie** : Archiviste de Brumeval. Il tient le registre du village depuis quarante ans et se souvient de tout ce que les autres préfèrent oublier.
- ✅ **Répliques de repos (2)** :
  - « Un village sans mémoire répète ses erreurs. C'est pour ça que j'écris. »
  - « Le registre a deux cents ans. Chaque page a coûté une vie, ou une naissance. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('mariage')`) : « J'ai relu la page du mariage dix fois. C'est la plus belle que j'aie écrite. »
- ✅ **Mission donnée Q001** — Le registre d'Édran (arc a1, niveau 2) : Les gobelins du camp de l'est ont pillé la maison d'Édran, l'archiviste. Les pages du registre de Brumeval ont été dispersées dans la forêt.
  - Déclencheur : Édran t'interpelle à ton retour au village, une page déchirée à la main.
  - Proposition (déjà écrite) : « Voyageur ! Pardonne-moi. Les gobelins ont saccagé ma maison. Le **registre de Brumeval** — deux siècles d'histoire — a été arraché page par page. J'en ai retrouvé une près de la porte. Les autres doivent être dans la forêt : près de l'**étang**, peut-être au **Chêne des serments**, ou le long de la **route de l'est**. »
- ✅ **Mission donnée Q060** — Les voix de Vélorne (arc a8, niveau 22) : Édran veut écrire la chronique de la chute des quatre gardiens, avec les mots de ceux qui les ont vus tomber.
  - Déclencheur : Édran a rempli son encrier.
  - Proposition (déjà écrite) : « Une chronique n'a de valeur que si les témoins parlent. Va recueillir les paroles de **Nadir** (désert), **Mère Odile** (marais), **Orélia** (cimes) et **Kaïra** (cratère). Je mettrai tout dans le registre. »
- ✅ **Habitant du village (routine)** : « Édran l'archiviste » — domicile `edran` — feuille `npc_elder_walk` — emploi du temps : 0 h edran_lit (sleep) ; 7 h edran_bureau (work) ; 11 h banc_chene (sit) ; 13 h aub_t1 (sit) ; 14.5 h edran_bureau (work) ; 17 h fontaine_0 (chat) ; 19 h aub_t1 (sit) ; 21.5 h edran_lit (sleep)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`, reprises de jeu3d ; elles changent selon l'heure et les secrets trouvés ; chaque réplique est précédée d'un « Bonjour ! », « Bonsoir. » ou « Bonne journée. » selon l'heure) :
  - « Tu as trouvé le registre… Alors tu sais. »
  - « Aldwin m'avait confié la maison. J'ai laissé la brume et le temps la ronger. J'avais honte d'y retourner. »
  - « Si quelqu'un doit la relever, c'est Torven. Parle-lui. »
  - «  Je classe les archives. Chaque famille de Brumeval a sa page, ici. »
  - « Ce vieux chêne en a vu, des amoureux. Regarde bien son écorce, un jour. »
  - «  Les jours se ressemblent à Brumeval, et c'est très bien ainsi. »
  - « Mes livres ? Je les range selon le soleil. Une vieille manie. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : solennel, parle en formules et en symboles (proposition)

#### Torven, bûcheron

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (31.5, 64.5)
- ✅ **Biographie** : Bûcheron. Il coupait le bois du nord-ouest jusqu'au jour où il a vu quelque chose près de la souche noire. Depuis, il ne quitte plus le village.
- ✅ **Répliques de repos (2)** :
  - « Je ne retournerai pas là-bas. Pas tant que la brume monte. »
  - « Le bois du nord-ouest était le meilleur de la forêt… »
- ✅ **Ligne contextuelle** (condition `() => narrWs('mariage')`) : « Marié ! À mon âge ! Liora dit que j'ai pleuré pendant la cérémonie. C'est faux. C'était la sève du chêne. »
- ✅ **Mission donnée Q003** — Ce que Torven a vu (arc a1, niveau 4) : Torven, le bûcheron, a cessé de travailler du jour au lendemain. Il refuse d'expliquer pourquoi.
  - Déclencheur : Son nom figure sur une page du registre. Il accepte de parler à quelqu'un qui n'est pas du village.
  - Proposition (déjà écrite) : « Tu veux savoir ? Bien. Il y a un mois, je coupais près de la **souche noire**, entre l'étang et le vieux cimetière. Un homme est sorti de la brume. Il n'avait pas de visage. Il a tracé quelque chose sur l'arbre, puis il m'a regardé — sans yeux, tu comprends ? Je ne retournerai pas là-bas. Toi, peut-être. »
- ✅ **Habitant du village (routine)** : « Torven le bûcheron » — domicile `auberge` — feuille `npc_artisan_walk` — emploi du temps : 0 h aub_lit (sleep) ; 7 h torven_etabli (work) ; 12 h aub_feu (sit) ; 13 h torven_etabli (work) ; 17 h place_e (chat) ; 18 h aub_feu (sit) ; 21.5 h aub_lit (sleep)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`, reprises de jeu3d ; elles changent selon l'heure et les secrets trouvés ; chaque réplique est précédée d'un « Bonjour ! », « Bonsoir. » ou « Bonne journée. » selon l'heure) :
  - « … C'est l'écriture d'Aldwin. »
  - « « Si nous ne revenons pas, répare la maison pour Ilya. » Il m'a demandé ça, et moi je lui en voulais d'être parti… »
  - « Demain, je commence. Cette maison aura un toit avant l'hiver. Merci. »
  - « Je refais la charpente de la maison d'Aldwin. Encore un peu de patience. »
  - « La maison des Vey est debout. Peut-être qu'un jour, quelqu'un y vivra de nouveau. »
  - «  Une charrette pour Gaspard. Le chêne, c'est dur, mais ça dure. »
  - « La maison abandonnée ? … Je n'aime pas en parler. »
  - «  Une chope au coin du feu, voilà ce qu'il me faut. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Liora, herboriste

- **PNG** : `npc_alchemist` — `assets/looks/npc_alchemist.png`, `assets/demo/npc_alchemist_walk.png`, `godot/data/brumeval_v4/vie/npc_alchemist_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (62.5, 67.5)
- ✅ **Biographie** : Herboriste. Elle soigne le village avec ce que la forêt veut bien lui donner, et sent la forêt changer avant tout le monde.
- ✅ **Répliques de repos (2)** :
  - « La forêt parle par ses plantes. En ce moment, elle tousse. »
  - « Les herbes de l'étang ont un goût de cendre. Ce n'est pas normal. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('mariage')`) : « Merci d'avoir été notre témoin. Ton nom est dans le registre, à côté des nôtres. Pour toujours. »
- ✅ **Mission donnée Q004** — La source amère (arc a1, niveau 4) : Les remèdes de Liora perdent leur effet : l'eau de la source de la forêt a pris un goût de cendre.
  - Déclencheur : Liora te reconnaît : « C'est toi qui as retrouvé les pages d'Édran ? »
  - Proposition (déjà écrite) : « L'eau de la **source de la forêt**, près de l'étang, s'est gâtée. Mes remèdes ne valent plus rien. Va voir ce qui se passe là-bas, et rapporte-moi **3 herbes médicinales** saines : j'en ferai un remède pour l'eau. »
- ✅ **Mission donnée Q057** — Les rubans du chêne (arc a8, niveau 8) : Le registre de Brumeval le disait : en l'an 201, le mariage de Torven et Liora a été reporté à cause de la brume. La brume n'est plus.
  - Déclencheur : Liora te parle avec un sourire inhabituel.
  - Proposition (déjà écrite) : « Tu te souviens de la page du registre ? « Mariage reporté : la brume. » Eh bien… la brume est partie. Torven n'ose pas le dire, alors je le dis : nous voulons nous marier au **Chêne des serments**. Va lui parler, puis demande à **Édran** d'apporter le registre. »
- ✅ **Habitant du village (routine)** : « Liora l'herboriste » — domicile `liora` — feuille `npc_alchemist_walk` — emploi du temps : 0 h liora_lit (sleep) ; 6 h lisiere (gather) ; 9 h potager (gather) ; 11 h liora_table (work) ; 13.5 h aub_t2 (sit) ; 14.5 h cascade (gather) ; 16.5 h liora_table (work) ; 18.5 h chap_banc (sit) ; 19.5 h fontaine_3 (chat) ; 21 h liora_lit (sleep)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`, reprises de jeu3d ; elles changent selon l'heure et les secrets trouvés ; chaque réplique est précédée d'un « Bonjour ! », « Bonsoir. » ou « Bonne journée. » selon l'heure) :
  - « Chut, ne marche pas sur la sauge ! »
  - « Tu es passé derrière la cascade ? Alors tu as vu les signes des Veilleurs… »
  - « Derrière la cascade, l'eau chante différemment. Mon père disait qu'on pouvait y passer à pied sec, de pierre en pierre. »
  - «  Infusion de menthe des brumes : contre la toux et les mauvais rêves. »
  - « Torven passe ses journées à l'établi devant chez moi. Il dit que c'est pour la lumière…  »
  - «  Belle journée pour cueillir. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : curieux, précis sur les ingrédients, humour sec (proposition)

#### Bérick, marchand ambulant

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (50.5, 69.5)
- **Présence conditionnelle** : `() => !narrDone('q005')`
- ✅ **Biographie** : Marchand ambulant ruiné par les gobelins du camp de l'est. Il n'a plus que sa langue et ses dettes.
- ✅ **Répliques de repos (2)** :
  - « Tout ce que je possédais est dans ce camp maudit. »
  - « Un marchand sans marchandise, c'est un conteur qui a faim. »
- ✅ **Mission donnée Q005** — Le coffre de Bérick (arc a1, niveau 5) : Bérick, un marchand ambulant, a été dépouillé par les gobelins du camp de l'est. Il a tout perdu, sauf un secret : son coffre contient plus que des marchandises.
  - Déclencheur : Bérick fait les cent pas à la sortie sud du village.
  - Proposition (déjà écrite) : « Les gobelins du **camp de l'est** ont pris mon coffre. Tout ce que j'ai. Rapporte-le-moi et je te donnerai une part. Il est frappé d'un « B. », tu ne peux pas le manquer. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Néria, fille du fossoyeur

- **PNG** : `npc_relic` — `assets/looks/npc_relic.png`, `assets/demo/npc_relic_walk.png`, `godot/data/brumeval_v4/vie/npc_relic_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (37.5, 67.5)
- **Présence conditionnelle** : `() => !narrWs('neria_voyage')`
- ✅ **Biographie** : Son père entretenait le cimetière oublié avant l'arrivée des squelettes. Elle connaît chaque tombe par son nom.
- ✅ **Répliques de repos (2)** :
  - « Mon père disait que les morts du cimetière ne dorment pas : ils attendent. »
  - « Il y a une tombe sans nom au fond du cimetière. Mon père n'a jamais voulu dire à qui elle était. »
- ✅ **Mission donnée Q006** — Les noms du cimetière (arc a1, niveau 6) : Néria est la fille du fossoyeur qui entretenait le cimetière oublié. Depuis que les squelettes l'occupent, elle ne peut plus y aller.
  - Déclencheur : Néria a entendu parler du cercle brisé. Elle pense savoir où chercher.
  - Proposition (déjà écrite) : « Le cercle brisé… mon père en parlait, à la fin. Il disait que le cimetière **garde la mémoire** de ce qui s'est passé. Va lire la **tombe sans nom**, la **stèle de l'Éclipse** et l'**ossuaire**. Puis reviens me dire ce qu'ils racontent. »
- ✅ **Mission donnée Q061** — La dernière garde du fossoyeur (arc a8, niveau 10) : Le père de Néria est mort en gardant le cimetière. Depuis que la brume est partie, Néria rêve de lui chaque nuit, debout près du cercle de pierres.
  - Déclencheur : Néria a les yeux cernés.
  - Proposition (déjà écrite) : « Chaque nuit, je le vois près du **cercle de la brume**. Il me fait signe. Je n'ose pas y aller seule. Viens avec moi… enfin, vas-y d'abord. Lis la **stèle de l'Éclipse** en passant : c'est là qu'il priait. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : passionné, parle d'histoires d'objets (proposition)

#### Orlan, cartographe

- **PNG** : `npc_m_arc` — `assets/looks/npc_m_arc.png`, `assets/demo/npc_m_arc_walk.png`, `godot/data/brumeval_v4/vie/npc_m_arc_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (59.5, 51.5)
- ✅ **Biographie** : Ancien membre des Cartographes de l'Aube. Il a dressé la carte de la forêt avant que ses yeux ne faiblissent. Une page manque à sa carte.
- ✅ **Répliques de repos (2)** :
  - « Une carte n'est jamais finie. Il reste toujours un endroit que personne n'a osé noter. »
  - « Les Cartographes de l'Aube notaient ce qu'ils voyaient, pas ce qu'on leur racontait. »
- ✅ **Mission donnée Q007** — La page manquante d'Orlan (arc a1, niveau 5) : Orlan, ancien cartographe, n'a jamais terminé sa carte de la forêt : un lieu dont il a entendu parler n'y figure pas.
  - Déclencheur : Orlan remarque que tu explores beaucoup.
  - Proposition (déjà écrite) : « Les Cartographes de l'Aube notaient tout. Sauf un endroit : le **Puits d'Aube**. Je n'ai jamais su où il était. Je sais seulement ce que disait mon maître : « Au bout du monde connu de la forêt, là où le soleil se lève le premier. » Trouve-le. Je ne peux pas te dire mieux. »
- ✅ **Mission donnée Q059** — La carte d'Orlan (arc a8, niveau 12) : Orlan a fini la carte de la forêt. Il rêve maintenant d'une carte de tout Vélorne, mais ses yeux ne le portent plus.
  - Déclencheur : Orlan déroule un parchemin presque vide.
  - Proposition (déjà écrite) : « Une carte de tout Vélorne. Le rêve de tous les Cartographes de l'Aube. Moi, je ne peux plus voyager. Toi, si. Découvre **30 lieux** à travers le monde et reviens me les raconter. Je les dessinerai. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : calme, concentré, nature (proposition)

#### Selyne, la vieille voyante

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (64.5, 63.5)
- ✅ **Biographie** : Voyante, plus âgée que le village lui-même selon les enfants. Elle parle peu, et toujours trop tard.
- ✅ **Répliques de repos (2)** :
  - « Je vois des choses, petit. Je ne choisis pas lesquelles. »
  - « La brume n'est pas un temps. C'est un souffle. »
- ✅ **Mission donnée Q008** — Le souffle du roi (arc a1, niveau 7) : La brume est un souffle de Nyx resté là où Aldaran est tombé. Les sceaux noirs l'ont réveillé.
  - Déclencheur : Néria t'envoie voir Selyne, la vieille voyante.
  - Proposition (déjà écrite) : « Je t'attendais. Ne fais pas cette tête : je vois des choses. Le souffle qui monte du cimetière s'est réveillé le jour où le premier sceau noir a traversé la forêt. Va au **cercle de la brume**, au cœur du cimetière. Ce qui s'y cache prendra forme. Bats-le, et le souffle s'apaisera — pour un temps. »
- ✅ **Mission donnée Q062** — Les trois lumières de Selyne (arc a8, niveau 30) : Selyne a eu une vision : trois lumières, dans trois lieux lointains, qu'il faut aller voir avant qu'elles ne s'éteignent.
  - Déclencheur : Selyne te retient par la manche.
  - Proposition (déjà écrite) : « J'ai vu trois lumières. Une sous la glace, à **Glaçâme**. Une dans le sang du sable, au **Sable Rouge**. Une parmi des étoiles qui ne sont pas les nôtres, dans la **Forêt Astrale**. Va les voir. Ne me demande pas pourquoi : je ne sais pas encore. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Kaël, chasseur

- **PNG** : `npc_m_arc` — `assets/looks/npc_m_arc.png`, `assets/demo/npc_m_arc_walk.png`, `godot/data/brumeval_v4/vie/npc_m_arc_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (57.5, 65.5)
- **Présence conditionnelle** : `() => narrDone('q008')`
- ✅ **Biographie** : Chasseur de la forêt de Sylvemousse. Il a perdu son compagnon de route dans la brume et chasse seul depuis.
- ✅ **Répliques de repos (2)** :
  - « Une flèche, une proie. Jamais deux. »
  - « Les loups-garous de l'ouest deviennent plus malins chaque saison. »
- ✅ **Mission donnée Q064** — Kaël le chasseur (arc a8, niveau 9) : Kaël, un chasseur de la forêt, cherche quelqu'un avec qui chasser depuis que la brume a emporté son compagnon de route.
  - Déclencheur : Kaël est arrivé à Brumeval après la fin de la brume.
  - Proposition (déjà écrite) : « On raconte que c'est toi qui as chassé la brume. Moi, je chasse les loups-garous qui rôdent encore à l'ouest de la forêt. Abats-en **trois** avec moi, et on verra si on chasse bien ensemble. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : calme, concentré, nature (proposition)

#### Maître Odran

- **PNG** : `npc_archmage` — `assets/looks/npc_archmage.png`, `assets/demo/npc_archmage_walk.png`, `godot/data/brumeval_v4/vie/npc_archmage_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (44.5, 61.5)
- **Présence conditionnelle** : `() => typeof sagaDone === 'function' && sagaDone()`
- ✅ **Biographie** : Un vieux maître itinérant que personne n'a vu arriver. Il garde les cinq épreuves du seuil du Monde des Dragons.
- ✅ **Répliques de repos (2)** :
  - « Patience. Les dragons ne sont pas pressés : ils ont des millénaires. »
  - « Selyne voit l'avenir. Moi, je le prépare. »
- ✅ **Mission donnée Q067** — L'épreuve du givre (arc a9, niveau 80) : Maître Odran garde les cinq épreuves qui ouvrent le seuil du Monde des Dragons.
  - Déclencheur : Maître Odran est arrivé à Brumeval.
  - Proposition (déjà écrite) : « Selyne t'a parlé de moi. Bien. Cinq épreuves, cinq gardiens légendaires. Le premier dort sous la glace de **Glaçâme**. Réveille-le, et survis. »
- ✅ **Mission donnée Q068** — L'épreuve des sables (arc a9, niveau 82) : La deuxième épreuve se trouve au Sable Rouge.
  - Déclencheur : Odran désigne le sud du désert.
  - Proposition (déjà écrite) : « Le sable rouge a bu une armée. Son gardien en est fait. Va au **Sable Rouge**. »
- ✅ **Mission donnée Q069** — L'épreuve des âmes (arc a9, niveau 84) : La troisième épreuve se trouve au Marais des Âmes.
  - Déclencheur : Odran baisse la voix.
  - Proposition (déjà écrite) : « Les âmes du marais ont un gardien. Il les retient. Libère-les : va au **Marais des Âmes**. »
- ✅ **Mission donnée Q070** — L'épreuve du volcan (arc a9, niveau 86) : La quatrième épreuve se trouve au Volcan Endormi.
  - Déclencheur : Odran regarde vers les Monts de Fer.
  - Proposition (déjà écrite) : « Le volcan dort parce que son gardien le retient. Réveille le gardien sans réveiller le volcan. Va au **Volcan Endormi**. »
- ✅ **Mission donnée Q071** — L'épreuve des astres (arc a9, niveau 88) : La cinquième épreuve se trouve dans la Forêt Astrale.
  - Déclencheur : Odran lève les yeux vers le ciel.
  - Proposition (déjà écrite) : « Le dernier gardien vient d'un autre ciel. Il ne connaît pas nos règles. Va dans la **Forêt Astrale**. »
- ✅ **Mission donnée Q072** — Le seuil des dragons (arc a9, niveau 90) : Les cinq épreuves sont surmontées. Le seuil du Monde des Dragons attend son gardien ultime.
  - Déclencheur : Odran t'accompagne jusqu'au pied des Hurlevents.
  - Proposition (déjà écrite) : « Monte au **seuil du Monde des Dragons**. Ce qui garde l'arche est plus vieux que l'Éclipse, plus vieux que la Couronne. Si tu gagnes, le monde des dragons s'ouvrira à toi. Si tu perds… eh bien, tu ne perdras pas. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : autorité calme, pédagogue (proposition)

#### Miri, jeune cueilleuse

- **PNG** : `npc_alchemist` — `assets/looks/npc_alchemist.png`, `assets/demo/npc_alchemist_walk.png`, `godot/data/brumeval_v4/vie/npc_alchemist_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (30.5, 36.5)
- ✅ **Action du cahier** : type `deliver` — « Herbes du jour » — récompense {"gold": 60, "items": [["potion", 2]], "rel": 6, "rep": ["vivant", 6]} ; livraison [["herbe", 5]]
- ✅ **Biographie** : Petite-fille de Liora, vive et bavarde. Elle connaît chaque talus de Sylvemousse et rêve de devenir herboriste.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : curieux, précis sur les ingrédients, humour sec (proposition)

#### Griv, gobelin repenti

- **PNG** : `npc_artisan` — `assets/looks/npc_artisan.png`, `assets/demo/npc_artisan_walk.png`, `godot/data/brumeval_v4/vie/npc_artisan_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Forêt de Sylvemousse » — tuile (62.5, 30.5)
- ✅ **Action du cahier** : type `trade` — « Troc » — récompense {} ; échanges [[["croc", 3], ["cuir", 1]], [["essence_spectrale", 2], ["cristal_magique", 1]], [["fer", 4], ["acier", 1]], [["gelee", 3], ["herbe", 2]]]
- ✅ **Biographie** : Ancien pillard du camp gobelin. Il a déserté après la chute de Grakhul et vit de troc à la lisière.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : pragmatique, fier de son travail (proposition)

#### Eryndor, elfe des premiers âges

- **PNG** : `npc_elder` — `assets/looks/npc_elder.png`, `assets/demo/npc_elder_walk.png`, `godot/data/brumeval_v4/vie/npc_elder_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Forêt de Sylvemousse » — tuile (24.5, 28.5)
- ✅ **Action du cahier** : type `collect` — « Mémoire du monde » — récompense {"__fn__": "k => ({ gold: 150 * k, items: [['chronique', 1]], rep: ['archives', 30] })"}
- ✅ **Biographie** : Il a vu la Couronne d'Aube briller. Il récompense ceux qui apprennent le monde, région après région.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix âgée, posée, mémoire longue (proposition)

#### Eolan, barde itinérant

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (49.5, 60.5)
- ✅ **Action du cahier** : type `rumor` — « Rumeurs » — récompense {}
- ✅ **Biographie** : Il chante ce qu'il a vu et vend ses rumeurs. Il change de village chaque jour.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Althéa, collectionneuse

- **PNG** : `npc_relic` — `assets/looks/npc_relic.png`, `assets/demo/npc_relic_walk.png`, `godot/data/brumeval_v4/vie/npc_relic_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Forêt de Sylvemousse / Brumeval — zone « Village de Brumeval » — tuile (49.5, 60.5)
- ✅ **Action du cahier** : type `collect` — « Cabinet de curiosités » — récompense {"__fn__": "k => ({ gold: 300 * k, items: [['cristal_magique', 2 * k]], rep: ['artisans', 30] })"}
- ✅ **Biographie** : Elle tient un cabinet de curiosités et récompense les collections complètes.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : passionné, parle d'histoires d'objets (proposition)

### Région : Désert d'Arkhan

**Dossier de région (lore existant à évoquer)**

- Zones : Désert d'Arkhan
- Boss : **Sultan Zahrak, roi des sables** (`boss_sultan`) en (150, 30)
  - ✅ Indice de lore sur sa dépouille : Dans le turban de Zahrak, un sceau noir fendu. Une phrase brodée à l'intérieur : « Contre la peur. »
- Monstres rencontrés : Chacal des dunes ×9, Pillard du désert ×6, Guerrier des sables ×6, Serpent des sables ×5, Momie archère ×5, Sultan Zahrak, roi des sables ×1
- Lieux de lore (3) :
  - **La caravane ensablée** (132, 30) — Des jarres brisées, des ossements de chameaux, un drapeau aux couleurs d'Arkhan à moitié enterré. Les pillards ne laissent jamais rien de valeur.
  - **La stèle du mirage** (165, 18) — Une stèle qui semble reculer quand on avance. Gravé dessus : « Zahrak n'a pas pris le sceau. On le lui a offert. »
  - **Sable Rouge** (150, 62) — Des dunes couleur de rouille. Les caravaniers disent que le sable a bu le sang d'une armée entière, pendant l'Éclipse, et qu'il ne l'a jamais rendu.

#### Nadir, chef caravanier

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `saga` — Chef de saga régionale : introduit le boss de la région, récompense à la victoire.
- **Emplacement** : Désert d'Arkhan — zone « Désert d'Arkhan » — tuile (113.0, 33.0)
- ✅ **Introduction de la saga (Désert d'Arkhan)** : Le **Sultan Zahrak** règne sur les dunes depuis qu'un étranger lui a offert un sceau noir. Il pille chaque caravane. Son palais est au cœur du désert, à l'est de l'oasis.
- ✅ **Fin de saga** : Zahrak est tombé ! Les caravanes pourront enfin passer. Voici ta part du butin.
  - Boss `boss_sultan` — niveau 6 — lieu : à l'est de la forêt, au palais en ruines — butin 400 or
- ✅ **Ligne contextuelle** (condition `() => G.flags.dead_boss_sultan`) : « Les caravanes repartent. La première a ramené des dattes, des épices… et des nouvelles : on chante déjà ton nom à l'oasis. »
- ✅ **Ligne contextuelle** (condition `() => narrDone('q005')`) : « Un marchand nommé Bérick est arrivé de Brumeval. Il raconte à qui veut l'entendre que tu lui as sauvé la vie. Il exagère, j'espère ? »
- ✅ **Quête secondaire** — Pillards des dunes : Les pillards attaquent nos caravanes. Élimines-en **6**. (récompense 280 or, 180 XP)
- ✅ **Quête secondaire** — Écailles de drake : Les guerriers des sables portent des écailles précieuses. Rapporte-m'en **3**. (récompense 340 or, 200 XP)
- ✍️ **À écrire** : réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Zaïra la marchande

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Désert d'Arkhan — zone « Désert d'Arkhan » — tuile (110.0, 36.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Hakim le forgeron

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `smith` — Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.
- **Emplacement** : Désert d'Arkhan — zone « Désert d'Arkhan » — tuile (116.0, 35.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Bérick, marchand ambulant

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Désert d'Arkhan — zone « Désert d'Arkhan » — tuile (115.5, 37.5)
- **Présence conditionnelle** : `() => narrDone('q005')`
- ✅ **Biographie** : Bérick a repris la route après que tu lui as rendu son coffre. On le retrouve désormais au camp d'Arkhan.
- ✅ **Répliques de repos (2)** :
  - « Les caravanes d'Arkhan paient bien, quand elles arrivent. »
  - « Je raconte ton histoire à chaque client. Je l'embellis un peu. »
- ✅ **Ligne contextuelle** (condition `() => narrDone('q005')`) : « Te revoilà ! Le désert me réussit. Les caravaniers paient en sel, en épices et en histoires. Je leur raconte la tienne. »
- ✅ **Mission donnée Q058** — Le médaillon de Bérick (arc a8, niveau 10) : Le médaillon de Bérick porte la couronne fendue de la tombe sans nom. Sa famille gardait une tombe à Brumeval.
  - Déclencheur : Bérick a appris ce que tu as découvert au cimetière.
  - Proposition (déjà écrite) : « On m'a raconté, pour la tombe sans nom. Ma mère gardait quelque chose, et je n'ai jamais su quoi. Je n'ose pas y retourner. Emporte le médaillon à **Néria**, à Brumeval : elle connaît chaque tombe. Décidez ensemble de ce qu'il faut en faire. »
- ✅ **Mission donnée Q063** — Les dettes de Bérick (arc a8, niveau 12) : Bérick doit de l'argent à une bande de pillards du désert depuis sa faillite. Ils sont venus le menacer au camp d'Arkhan.
  - Déclencheur : Bérick a un œil au beurre noir.
  - Proposition (déjà écrite) : « Les pillards de la dune sont revenus. Je leur dois 500 pièces depuis que les gobelins m'ont ruiné. Ils attendent leur argent à l'**ouest du camp**. Je ne te demande pas de payer… je te demande juste de venir avec moi. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Oraz, dresseur de bêtes

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Désert d'Arkhan — zone « Désert d'Arkhan » — tuile (144.5, 36.5)
- ✅ **Action du cahier** : type `collect` — « Bestiaire des caravanes » — récompense {"__fn__": "k => ({ gold: 200 * k, items: [['ecaille_drake', 2 * k]], rep: ['garde', 25] })"}
- ✅ **Biographie** : Il tient la ménagerie des caravanes. Il note chaque espèce affrontée et paie bien les chasseurs qui nourrissent son bestiaire.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Tarek, garde caravanier

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Désert d'Arkhan — zone « Désert d'Arkhan » — tuile (144.5, 36.5)
- ✅ **Action du cahier** : type `hunt` — « Route sûre » — récompense {"gold": 300, "rel": 8, "rep": ["garde", 25]} ; chasse 12 cibles
- ✅ **Biographie** : Il escorte les caravanes d'Arkhan. Taciturne, il ne fait confiance qu'à ceux qui ont tenu une route avec lui.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

### Région : Pics de Givrenuit

**Dossier de région (lore existant à évoquer)**

- Zones : Pics de Givrenuit
- Boss : **Kragh l'Alpha blanc** (`boss_neige`) en (262, 26)
  - ✅ Indice de lore sur sa dépouille : Au cou de Kragh, un collier de cuir portant un sceau noir, comme une médaille offerte.
- Monstres rencontrés : Loup des neiges ×9, Archer gelé ×6, Ogre des glaces ×6, Mage du givre ×4, Kragh l'Alpha blanc ×1
- Lieux de lore (4) :
  - **Le cairn des éclaireurs** (228, 30) — Un tas de pierres coiffé d'un casque gelé. Chaque éclaireur d'Orélia y ajoute une pierre avant de monter. Beaucoup ne sont pas redescendus.
  - **La sentinelle prise dans la glace** (258, 12) — Un soldat figé dans un bloc de glace bleue, la main tendue vers le sud. Son armure porte un soleil levant : l'emblème de la Couronne d'Aube.
  - **Le belvédère des cimes** (246, 10) — Un promontoire balayé par le vent. La neige y forme un cercle parfait, comme si quelque chose y tournait sans cesse.
  - **Glaçâme** (212, 50) — Un lac gelé si clair qu'on voit le fond. Sous la glace, des silhouettes immobiles : des cerfs, des loups, un traîneau. Tout ce qui est tombé dans Glaçâme y est resté, intact, comme une mémoire.

#### Orélia, veilleuse des cimes

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `saga` — Chef de saga régionale : introduit le boss de la région, récompense à la victoire.
- **Emplacement** : Pics de Givrenuit — zone « Pics de Givrenuit » — tuile (210.0, 35.0)
- ✅ **Introduction de la saga (Pics de Givrenuit)** : **Kragh**, l'Alpha blanc, mène les loups des neiges depuis qu'il porte le sceau. Il se tient au nord-est des cimes. Couvre-toi : le froid ralentit.
- ✅ **Fin de saga** : Le blizzard se calme déjà. Tu as brisé le sceau des cimes. Prends cette récompense.
  - Boss `boss_neige` — niveau 14 — lieu : à l'extrémité est du désert, dans les cimes — butin 1000 or
- ✅ **Ligne contextuelle** (condition `() => G.flags.dead_boss_neige`) : « Les loups ne descendent plus jusqu'au village. Nos éclaireurs peuvent enfin redescendre du cairn. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('veilleurs')`) : « Les quatre souffles se taisent. Ysold m'a écrit. Elle n'écrit jamais. »
- ✅ **Mission donnée Q012** — L'écho des cimes (arc a2, niveau 16) : Un souffle de Nyx dort au belvédère des cimes, au-dessus du village d'Orélia.
  - Déclencheur : Orélia a compris ce que montrait la sentinelle.
  - Proposition (déjà écrite) : « Le **belvédère** est au nord des cimes, sur le promontoire le plus haut. Quand tu y seras, l'écho prendra forme — comme à Brumeval. Couvre-toi. Le froid de là-haut n'est pas seulement le froid. »
- ✅ **Quête secondaire** — La meute blanche : Les loups des neiges attaquent le village. Abats-en **6**. (récompense 560 or, 340 XP)
- ✅ **Quête secondaire** — Archers gelés : Des squelettes gelés tirent depuis le brouillard. Détruis-en **5**. (récompense 600 or, 360 XP)
- ✍️ **À écrire** : réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Tavik le colporteur

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Pics de Givrenuit — zone « Pics de Givrenuit » — tuile (207.0, 38.2)
- ✅ **Ligne contextuelle** (condition `() => narrWs('cimes_apaisees')`) : « Le vent du sommet s'est calmé d'un coup. Les éclaireurs disent qu'on voit maintenant jusqu'à la mer. Toi, tu sais pourquoi, hein ? »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Sœur Brume

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `mage` — Mage/érudit : lore magique et conseils de sorts.
- **Emplacement** : Pics de Givrenuit — zone « Pics de Givrenuit » — tuile (214.0, 37.0)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Yrsa, dresseuse de lynx

- **PNG** : `npc_relic` — `assets/looks/npc_relic.png`, `assets/demo/npc_relic_walk.png`, `godot/data/brumeval_v4/vie/npc_relic_walk.png`
- **Rôle** : `stable2` — Écurie : monture régionale.
- **Emplacement** : Pics de Givrenuit — zone « Pics de Givrenuit » — tuile (206.5, 60.5)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : passionné, parle d'histoires d'objets (proposition)

### Région : Marais de Grisebrume

**Dossier de région (lore existant à évoquer)**

- Zones : Marais de Grisebrume
- Boss : **Mère Grisebrume, reine du marais** (`boss_marais`) en (44, 127)
  - ✅ Indice de lore sur sa dépouille : Grisebrume serrait dans sa main un sceau noir et un remède inachevé.
- Monstres rencontrés : Gelée toxique ×6, Moustique géant ×6, Revenant noyé ×5, Ombre du marais ×4, Chasseur des marais ×4, Mère Grisebrume, reine du marais ×1
- Lieux de lore (3) :
  - **La cabane de la guérisseuse** (30, 110) — Une cabane sur pilotis, abandonnée. Des pots de remèdes alignés, tous étiquetés de la même écriture soignée. Le dernier pot est vide, son étiquette griffonnée : « pour moi ».
  - **Le bosquet des noyés** (70, 128) — Des arbres aux racines plongées dans une eau noire. Accrochés aux branches, des dizaines de petits sacs de toile : des offrandes à Mère Grisebrume, du temps où elle soignait encore.
  - **Le Marais des Âmes** (12, 134) — Des feux pâles dansent au-dessus de l'eau noire. Mère Odile dit que ce sont les âmes de ceux que Grisebrume n'a pas pu sauver.

#### Mère Odile, guérisseuse

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `saga` — Chef de saga régionale : introduit le boss de la région, récompense à la victoire.
- **Emplacement** : Marais de Grisebrume — zone « Marais de Grisebrume » — tuile (48.0, 85.0)
- ✅ **Introduction de la saga (Marais de Grisebrume)** : **Mère Grisebrume** était guérisseuse avant que le sceau noir ne la ronge. Son marais empoisonne tout. Va au bout du chemin de pilotis, vers le sud : emporte des antidotes.
- ✅ **Fin de saga** : Elle repose enfin… Merci, voyageur. Le marais pourra guérir. Prends ceci.
  - Boss `boss_marais` — niveau 10 — lieu : au sud de la forêt, au fond du marais — butin 700 or
- ✅ **Ligne contextuelle** (condition `() => G.flags.dead_boss_marais`) : « Grisebrume était mon amie, autrefois. Merci de l'avoir libérée. Le marais respire déjà mieux : les grenouilles chantent de nouveau. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('ames_liberees')`) : « Les feux du marais sont partis. J'en ai reconnu un, le dernier soir : il m'a saluée. Merci. »
- ✅ **Quête secondaire** — Gelées toxiques : Les gelées empoisonnent l'eau du village. Détruis-en **6**. (récompense 380 or, 240 XP)
- ✅ **Quête secondaire** — Cristaux magiques : Je prépare un remède : il me faut **3 cristaux magiques** (ombres du marais). (récompense 440 or, 260 XP)
- ✍️ **À écrire** : réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Brin l'alchimiste

- **PNG** : `npc_alchemist` — `assets/looks/npc_alchemist.png`, `assets/demo/npc_alchemist_walk.png`, `godot/data/brumeval_v4/vie/npc_alchemist_walk.png`
- **Rôle** : `alchimie` — Alchimiste : potions et transmutations. Dialogue : recettes, mise en garde sur les ingrédients.
- **Emplacement** : Marais de Grisebrume — zone « Marais de Grisebrume » — tuile (45.0, 88.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : curieux, précis sur les ingrédients, humour sec (proposition)

#### Gobo le passeur

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Marais de Grisebrume — zone « Marais de Grisebrume » — tuile (52.0, 88.0)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

### Région : Cratère de Cendrefeu

**Dossier de région (lore existant à évoquer)**

- Zones : Cratère de Cendrefeu
- Boss : **Ignaroth, gardien de braise** (`boss_volcan`) en (150, 126)
  - ✅ Indice de lore sur sa dépouille : Le cœur d'Ignaroth s'éteint autour d'un sceau noir fondu dans la lave.
- Monstres rencontrés : Chauve-souris ardente ×6, Salamandre ×6, Orc de la forge ×4, Élémentaire de braise ×4, Mage de cendre ×4, Ignaroth, gardien de braise ×1
- Lieux de lore (3) :
  - **L'enclume brisée** (150, 95) — Une enclume gigantesque, fendue en deux. Les forgerons de Cendrefeu disent qu'Ignaroth l'a brisée le jour où il a accepté le sceau.
  - **La coulée pétrifiée** (176, 130) — Une vague de lave figée en plein élan. Dans l'obsidienne, on distingue des silhouettes de soldats qui fuyaient.
  - **Terres Brûlées** (112, 134) — Un plateau de cendre où rien ne repousse. Des souches noires, des armures fondues. C'est ici qu'Ignaroth a appris à aimer le feu.

#### Kaïra, gardienne de la forge

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `saga` — Chef de saga régionale : introduit le boss de la région, récompense à la victoire.
- **Emplacement** : Cratère de Cendrefeu — zone « Cratère de Cendrefeu » — tuile (112.0, 105.0)
- ✅ **Introduction de la saga (Cratère de Cendrefeu)** : **Ignaroth**, gardien de braise, forge les armes de l'armée démoniaque. Il se tient au fond du cratère, au sud-est. Sa lave ne pardonne pas : reste sur les chemins !
- ✅ **Fin de saga** : La forge s'éteint… Les armées de Malvorak n'auront plus d'acier. Tiens, tu l'as mérité.
  - Boss `boss_volcan` — niveau 18 — lieu : au sud du désert ou à l'est du marais, au cœur du cratère — butin 1400 or
- ✅ **Ligne contextuelle** (condition `() => G.flags.dead_boss_volcan`) : « La grande forge s'est rallumée — pour nous, cette fois. Dorn a juré de te forger quelque chose de digne. »
- ✅ **Quête secondaire** — Salamandres : Les salamandres rongent nos conduites de lave. Élimines-en **5**. (récompense 760 or, 450 XP)
- ✅ **Quête secondaire** — Cendres pures : La forge manque de cendres. Rapporte-moi **5 cendres**. (récompense 820 or, 480 XP)
- ✍️ **À écrire** : réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Dorn, maître de forge

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `smith` — Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.
- **Emplacement** : Cratère de Cendrefeu — zone « Cratère de Cendrefeu » — tuile (115.0, 108.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Pyra la marchande

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Cratère de Cendrefeu — zone « Cratère de Cendrefeu » — tuile (109.0, 108.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Ember, maître runique

- **PNG** : `npc_runemaster` — `assets/looks/npc_runemaster.png`, `assets/demo/npc_runemaster_walk.png`, `godot/data/brumeval_v4/vie/npc_runemaster_walk.png`
- **Rôle** : `runique` — Maître runique : runes et enchâssements. Dialogue : explication des runes, coût, avertissements.
- **Emplacement** : Cratère de Cendrefeu — zone « Cratère de Cendrefeu » — tuile (118.0, 105.0)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : solennel, parle en formules et en symboles (proposition)

### Région : Citadelle de Malvorak

**Dossier de région (lore existant à évoquer)**

- Zones : Citadelle de Malvorak
- Boss : **Malvorak, Seigneur démon** (`boss_malvorak`) en (246, 108)
  - ✅ Indice de lore sur sa dépouille : Malvorak, en tombant, murmure : « Je n'étais… que le premier… à dire oui… »
- Monstres rencontrés : Cultiste de Malvorak ×9, Chevalier démon ×6, Garde d'ossements ×6, Malvorak, Seigneur démon ×1
- Lieux de lore (1) :
  - **La bannière déchirée** (215, 100) — Une bannière en lambeaux, aux couleurs effacées. On devine encore un soleil levant : la Citadelle fut une forteresse de la Couronne d'Aube avant d'être celle de Malvorak.

#### Esprit d'Aldaran

- **PNG** : `npc_elder` — `assets/looks/npc_elder.png`, `assets/demo/npc_elder_walk.png`, `godot/data/brumeval_v4/vie/npc_elder_walk.png`
- **Rôle** : `saga` — Chef de saga régionale : introduit le boss de la région, récompense à la victoire.
- **Emplacement** : Citadelle de Malvorak — zone « Citadelle de Malvorak » — tuile (206.0, 106.0)
  - Boss `boss_malvorak` — niveau 22 — lieu : au fond de la citadelle — butin 0 or
- ✅ **Quête secondaire** — Chevaliers déchus : Les chevaliers démons étaient mes soldats. Libère-les : détruis-en **4**. (récompense 1300 or, 800 XP)
- ✍️ **À écrire** : réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix âgée, posée, mémoire longue (proposition)

#### Kaelor, chevalier repenti

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Citadelle de Malvorak — zone « Citadelle de Malvorak » — tuile (240.5, 108.5)
- ✅ **Action du cahier** : type `arena` — « Échos du Sceau Noir » — récompense {"gold": 2500, "items": [["mithril", 4], ["cendres", 4]], "rep": ["voile", 60]}
- ✅ **Biographie** : Ancien chevalier de Malvorak, libéré à sa chute. Il veut affronter les échos de ses anciens maîtres pour se racheter.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

### Région : Côte des Épaves

**Dossier de région (lore existant à évoquer)**

- Zones : Côte des Épaves
- Boss : **Capitaine Morne, le noyé** (`boss_cote`) en (74, 184) — sbires : pirate_noye, crabe_epave
  - ✅ Indice de lore sur sa dépouille : Dans la cabine de Morne, une caisse vide marquée d'un cercle brisé.
- Monstres rencontrés : Crabe des épaves ×8, Pirate noyé ×7, Sirène des brumes ×2, Capitaine Morne, le noyé ×1
- Lieux de lore (3) :
  - **Le phare éteint** (22, 158) — Un phare sans feu. À l'intérieur, un registre de veille : « Troisième nuit sans lumière. Les noyés montent quand le phare dort. »
  - **L'épave de la Fortune grise** (70, 200) — Une coque retournée, à moitié enfouie dans le sable. Sur la proue, un nom : « La Fortune grise ». C'était le navire du Capitaine Morne, avant qu'il ne refuse de mourir.
  - **La Fosse Abyssale** (6, 208) — Au bord de la falaise, la mer plonge d'un coup dans un bleu presque noir. Les marins disent que la Fosse n'a pas de fond, et qu'au fond, quelque chose écoute.

#### Nyméa, capitaine du port

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Côte des Épaves — zone « Côte des Épaves » — tuile (40.0, 169.0)
- ✅ **Ligne contextuelle** (condition `() => sideDoneId('q018')`) : « Le phare brûle de nouveau. Les noyés ne remontent plus. Les marins t'ont surnommé « celui qui a coulé la Fortune grise ». »
- ✅ **Ligne contextuelle** (condition `() => narrDone('q023')`) : « Morne a ouvert une caisse qui ne lui appartenait pas. Ça ne l'excuse pas. Mais je dormirai mieux en sachant pourquoi. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('neria_voyage')`) : « Une jeune femme de Brumeval est arrivée au port. Elle regarde la mer depuis trois jours sans bouger. Elle dit que c'est toi qui l'as envoyée. »
- ✅ **Mission donnée Q023** — Le journal de la Fortune grise (arc a3, niveau 20) : Le Capitaine Morne est tombé, mais personne ne sait pourquoi il refusait de mourir. Son navire, la Fortune grise, gît quelque part sur la côte.
  - Déclencheur : Nyméa veut comprendre ce qui a maudit son ancien rival.
  - Proposition (déjà écrite) : « Morne et moi, on a commencé sur le même pont. Il n'était pas mauvais homme. Quelque chose l'a changé. Retrouve l'**épave de la Fortune grise**, au sud-est de la côte, et lis le registre du **phare éteint**. Puis va voir **Maelor**, au Fjord des Baleines : il achetait la cargaison de Morne. »
- ✅ **Quête secondaire** — Q017 — Les noyés de la baie : Les pirates noyés remontent des épaves la nuit. Renvoie-en **6** au fond. (récompense 600 or, 900 XP)
- ✅ **Quête secondaire** — Q018 — Le capitaine qui ne meurt pas : Le **Capitaine Morne** commande les noyés depuis l'épave à l'est du port. Libère la baie. (récompense 1500 or, 2500 XP)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Corven le marin

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Côte des Épaves — zone « Côte des Épaves » — tuile (37.0, 172.2)
- ✅ **Ligne contextuelle** (condition `() => narrWs('mer_silencieuse')`) : « On dit que la mer ne chante plus du côté des Sirènes. Les vieux marins pleurent de soulagement. Les jeunes s'ennuient déjà. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Sira la charpentière

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `smith` — Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.
- **Emplacement** : Côte des Épaves — zone « Côte des Épaves » — tuile (44.0, 172.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Néria, voyageuse

- **PNG** : `npc_relic` — `assets/looks/npc_relic.png`, `assets/demo/npc_relic_walk.png`, `godot/data/brumeval_v4/vie/npc_relic_walk.png`
- **Rôle** : `narr` — PNJ narratif : porte un arc d'histoire (missions, indices, indices de lore).
- **Emplacement** : Côte des Épaves — zone « Côte des Épaves » — tuile (40.5, 175.5)
- **Présence conditionnelle** : `() => narrWs('neria_voyage')`
- ✅ **Biographie** : Néria a quitté le cimetière de Brumeval pour voir la mer, comme son père l'aurait voulu.
- ✅ **Répliques de repos (2)** :
  - « La mer ! Elle est encore plus grande que dans les livres d'Édran. »
  - « J'ai écrit à Édran. Il m'a répondu par trois pages de corrections. »
- ✍️ **À écrire** : réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : passionné, parle d'histoires d'objets (proposition)

### Région : Plaines d'Or

**Dossier de région (lore existant à évoquer)**

- Zones : Plaines d'Or
- Boss : **Bralok, roi des brigands** (`boss_plaines`) en (176, 200) — sbires : brigand, loup_dore
  - ✅ Indice de lore sur sa dépouille : La couronne de paille de Bralok cache une couronne de métal fendue, minuscule.
- Monstres rencontrés : Brigand des routes ×8, Loup des plaines ×6, Frelon doré ×5, Bralok, roi des brigands ×1
- Lieux de lore (2) :
  - **Le moulin brûlé** (120, 160) — Il ne reste du moulin que sa meule et des poutres noircies. Sur la meule, quelqu'un a peint une couronne de paille : le signe de Bralok.
  - **Le menhir des moissons** (172, 205) — Un menhir au milieu des blés, entouré de gerbes séchées. Le Hameau des Blés y dépose la première gerbe de chaque été, « pour qu'Aether se souvienne de nous ».

#### Samir, intendant des Blés

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Plaines d'Or — zone « Plaines d'Or » — tuile (140.0, 165.0)
- ✅ **Ligne contextuelle** (condition `() => sideDoneId('q026')`) : « Les convois passent sans escorte depuis la chute de Bralok. On reconstruira le moulin avant l'été. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('choix_peage') && NS().ws.choix_peage === 'peage'`) : « Le péage de Haldor est léger et les gardes sont honnêtes. Je n'aurais jamais cru dire ça d'un péage. »
- ✅ **Quête secondaire** — Q025 — Routes sûres : Les brigands rançonnent nos convois. Élimines-en **8**. (récompense 800 or, 1200 XP)
- ✅ **Quête secondaire** — Q026 — La couronne de paille : **Bralok**, qui se dit roi des brigands, campe au sud-est des plaines. Mets fin à son règne. (récompense 1900 or, 3100 XP)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Nahlia la marchande

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Plaines d'Or — zone « Plaines d'Or » — tuile (137.0, 168.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Odo, éleveur des Plaines

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `stable2` — Écurie : monture régionale.
- **Emplacement** : Plaines d'Or — zone « Plaines d'Or » — tuile (144.5, 154.5)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Rhovan, marchand des routes

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Plaines d'Or — zone « Plaines d'Or » — tuile (144.5, 180.5)
- ✅ **Action du cahier** : type `rotshop` — « Étal du jour » — récompense {}
- ✅ **Biographie** : Il apporte des marchandises qu'on ne trouve nulle part ailleurs. Son étal change chaque jour, comme son village.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Iséria, oracle des défis

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Plaines d'Or — zone « Plaines d'Or » — tuile (144.5, 180.5)
- ✅ **Action du cahier** : type `challenges` — « Défis du jour » — récompense {}
- ✅ **Biographie** : Elle lit dans les étoiles trois épreuves par jour pour qui veut se dépasser.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Theryn, maître de l'Arène

- **PNG** : `npc_m_epee` — `assets/looks/npc_m_epee.png`, `assets/demo/npc_m_epee_walk.png`, `assets/demo/npc_m_epee_slash.png`, `godot/data/brumeval_v4/vie/npc_m_epee_walk.png`, `godot/data/brumeval_v4/vie/npc_m_epee_slash.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Plaines d'Or — zone « Plaines d'Or » — tuile (144.5, 180.5)
- ✅ **Action du cahier** : type `arena` — « Arène des Échos » — récompense {"gold": 4000, "items": [["mithril", 6]], "rep": ["garde", 60]}
- ✅ **Biographie** : Il a bâti l'Arène des Échos après la chute de Malvorak : on y affronte le souvenir des grands boss.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : discipline, exigeante (proposition)

### Région : Forêt de Cristal

**Dossier de région (lore existant à évoquer)**

- Zones : Forêt de Cristal
- Boss : **Lumenor, colosse de cristal** (`boss_cristal`) en (270, 190) — sbires : golem_cristal, oeil_prisme
  - ✅ Indice de lore sur sa dépouille : Lumenor gardait un éclat de cristal en forme de couronne fendue.
- Monstres rencontrés : Sylphe de cristal ×6, Golem de cristal ×5, Œil prismatique ×5, Lumenor, colosse de cristal ×1
- Lieux de lore (3) :
  - **L'éclat de la Couronne** (240, 165) — Un cristal plus grand que les autres, en forme de pointe brisée. Aelion pense que c'est ici que l'onde de la Couronne d'Aube a frappé, la nuit où la forêt s'est cristallisée.
  - **Le cercle des sylphes** (270, 205) — Des cristaux disposés en spirale. Quand le vent passe, ils jouent une mélodie de quatre notes, toujours la même.
  - **La Forêt Astrale** (278, 152) — Ici, les cristaux reflètent un ciel qui n'est pas celui de Vélorne : des étoiles inconnues, des constellations qui bougent.

#### Aelion, archéologue

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Forêt de Cristal — zone « Forêt de Cristal » — tuile (214.0, 177.0)
- ✅ **Ligne contextuelle** (condition `() => sideDoneId('q042')`) : « Lumenor protégeait un éclat de la Couronne d'Aube. Je l'étudie jour et nuit. Il chante, parfois. »
- ✅ **Quête secondaire** — Q041 — Éclats chantants : Les golems de cristal portent des éclats anciens. Brise **5** golems pour mes recherches. (récompense 1000 or, 1500 XP)
- ✅ **Quête secondaire** — Q042 — Le cœur de la forêt : **Lumenor**, colosse né de la Couronne brisée, garde l'est de la forêt. Je dois savoir ce qu'il protège. (récompense 2300 or, 3800 XP)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Miriel, gardienne des éclats

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Forêt de Cristal — zone « Forêt de Cristal » — tuile (211.0, 181.0)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Elyndra, gardienne des maîtrises

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Forêt de Cristal — zone « Forêt de Cristal » — tuile (240.5, 180.5)
- ✅ **Action du cahier** : type `collect` — « Consécrations » — récompense {"__fn__": "k => ({ gold: 600 * k, items: [['fragment_runique', 3 * k]], rep: ['archives', 40] })"}
- ✅ **Biographie** : Elle consacre ceux qui ont poussé une magie ou une arme jusqu'au bout.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

### Région : Jungle Sangvert

**Dossier de région (lore existant à évoquer)**

- Zones : Jungle Sangvert
- Boss : **Ssyrath, reine-serpent** (`boss_jungle`) en (24, 268) — sbires : serpent_jungle, lezard_sauvage
  - ✅ Indice de lore sur sa dépouille : Ssyrath portait une clochette bouchée à la cire noire, comme celle de l'idole.
- Monstres rencontrés : Serpent de Sangvert ×6, Chasseur lézard sauvage ×5, Panthère d'ombre ×4, Ssyrath, reine-serpent ×1
- Lieux de lore (2) :
  - **L'idole aux yeux de jade** (22, 232) — Une idole envahie par les lianes. Ses yeux de jade ont été arrachés ; à leur place, quelqu'un a glissé deux écailles de serpent.
  - **Le nid des panthères** (76, 272) — Un nid abandonné, entouré d'os rongés. Au centre, un collier de cuir avec une clochette : les panthères d'ombre ont été apprivoisées, un jour.

#### Vaëlys, éclaireuse de Sangvert

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Jungle Sangvert — zone « Jungle Sangvert » — tuile (40.0, 241.0)
- ✅ **Mission donnée Q036** — Celle qui attend (arc a5, niveau 32) : Une clochette nettoyée et des herbes apaisantes pourraient rendre aux panthères leur calme, sans combat.
  - Déclencheur : Vaëlys a nettoyé la clochette de Sylva.
  - Proposition (déjà écrite) : « J'ai gratté la cire : la clochette tinte de nouveau. Apporte-moi **3 herbes médicinales** pour l'encens, puis va au **nid** et fais-la tinter. Si j'ai raison, elles viendront à toi — sans griffes. »
- ✅ **Mission donnée Q040** — Le lien (arc a5, niveau 58) : Panthères, baleines, loups, griffon : partout, le héros a choisi de comprendre les bêtes plutôt que de les combattre.
  - Déclencheur : Vaëlys a entendu parler de tes voyages.
  - Proposition (déjà écrite) : « Les Gardiens du Vivant ont un rite, très ancien. On le propose à ceux que les bêtes ont choisis. Va au **nid des panthères**. Si l'une d'elles te suit quand tu repars, alors le lien est fait. »
- ✅ **Quête secondaire** — Q033 — Le chant des panthères : Les panthères d'ombre ont perdu la raison. Apaise-en **5** (de force). (récompense 1200 or, 1800 XP)
- ✅ **Quête secondaire** — Q034 — La reine-serpent : **Ssyrath** règne sur le sud-ouest de la jungle. Les Gardiens du Vivant veulent qu'on l'arrête. (récompense 2600 or, 4300 XP)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Rhogar l'herboriste

- **PNG** : `npc_alchemist` — `assets/looks/npc_alchemist.png`, `assets/demo/npc_alchemist_walk.png`, `godot/data/brumeval_v4/vie/npc_alchemist_walk.png`
- **Rôle** : `alchimie` — Alchimiste : potions et transmutations. Dialogue : recettes, mise en garde sur les ingrédients.
- **Emplacement** : Jungle Sangvert — zone « Jungle Sangvert » — tuile (37.0, 245.0)
- ✅ **Ligne contextuelle** (condition `() => narrWs('pantheres_apaisees')`) : « La panthère que je soignais est repartie vers le nid. Elle s'est retournée deux fois. Je crois qu'elle me disait merci. »
- ✅ **Mission donnée Q035** — La clochette du nid (arc a5, niveau 30) : Les panthères d'ombre de Sangvert attaquent sans raison. Rhogar pense qu'elles n'ont pas toujours été sauvages.
  - Déclencheur : Rhogar soigne une panthère blessée attachée à sa cabane.
  - Proposition (déjà écrite) : « Regarde cette bête : une marque de collier sur le cou. Quelqu'un les a apprivoisées, puis abandonnées. Cherche le **nid des panthères**, au sud-est de la jungle, et l'**idole aux yeux de jade**. Puis parle à **Vaëlys**. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : curieux, précis sur les ingrédients, humour sec (proposition)

#### Thalwen, druide de la canopée

- **PNG** : `npc_runemaster` — `assets/looks/npc_runemaster.png`, `assets/demo/npc_runemaster_walk.png`, `godot/data/brumeval_v4/vie/npc_runemaster_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Jungle Sangvert — zone « Jungle Sangvert » — tuile (47.5, 251.5)
- ✅ **Action du cahier** : type `hunt` — « Esprits de la canopée » — récompense {"gold": 240, "items": [["bois_ancien", 4]], "rel": 8, "rep": ["vivant", 20]} ; chasse 10 cibles
- ✅ **Biographie** : Vieux druide qui parle aux arbres de la jungle. Il ne quitte jamais la canopée, dont il surveille les esprits troublés.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : solennel, parle en formules et en symboles (proposition)

### Région : Oasis des Mirages

**Dossier de région (lore existant à évoquer)**

- Zones : Oasis des Mirages
- Boss : **Azhar, djinn des mirages** (`boss_oasis`) en (176, 276) — sbires : djinn, scorpion_mirage
  - ✅ Indice de lore sur sa dépouille : La lampe d'Azhar était scellée de cire noire, frappée d'un cercle brisé.
- Monstres rencontrés : Scorpion des mirages ×6, Momie ancienne ×5, Djinn des sables ×4, Azhar, djinn des mirages ×1
- Lieux de lore (2) :
  - **Le puits de sel** (120, 232) — Un ancien puits comblé de sel. Les caravaniers y versent une poignée en passant, « pour que le djinn ait de quoi boire autre chose que nos rêves ».
  - **La lampe oubliée** (176, 275) — Une lampe de cuivre à demi enterrée. Elle est vide. Sur son flanc : « Azhar — prisonnier d'Aether, libéré par Nyx ».

#### Ilyane, gardienne de l'oasis

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Oasis des Mirages — zone « Oasis des Mirages » — tuile (140.0, 243.0)
- ✅ **Quête secondaire** — Q027 — Le sel et le sable : Les scorpions des mirages attaquent la route du sel. Élimines-en **8**. (récompense 1300 or, 2000 XP)
- ✅ **Quête secondaire** — Q028 — Le djinn qui ment : **Azhar** fait boire aux voyageurs l'eau de ses mirages. Il se cache au sud-est de l'oasis. (récompense 2800 or, 4700 XP)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Kharim le caravanier

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Oasis des Mirages — zone « Oasis des Mirages » — tuile (136.0, 246.0)
- ✅ **Ligne contextuelle** (condition `() => narrDone('q032')`) : « {'__fn__': "() => 'Les convois arrivent complets. Cinq sacs sur cinq ! Je n\\'avais pas compté jusqu\\'à cinq depuis des mois.'"} »
- ✅ **Mission donnée Q031** — La route du sel (arc a4, niveau 34) : Le sel de l'oasis, le blé des plaines et le fer des monts voyagent sur la même route. Depuis peu, les convois arrivent incomplets.
  - Déclencheur : Kharim compte ses sacs de sel pour la troisième fois.
  - Proposition (déjà écrite) : « Il manque un sac sur cinq à chaque convoi. Pas de pillards, pas de traces. Va au **puits de sel**, puis au **moulin brûlé** des Plaines d'Or, et demande à **Samir** ce qui arrive à ses convois. Moi, je ne quitte pas mes chameaux. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

### Région : Monts de Fer

**Dossier de région (lore existant à évoquer)**

- Zones : Monts de Fer
- Boss : **Gorvak, golem-roi des forges** (`boss_monts`) en (272, 272) — sbires : golem_fer, ogre_fer
  - ✅ Indice de lore sur sa dépouille : Dans le cœur de fer de Gorvak, un sceau noir sert de rivet.
- Monstres rencontrés : Harpie des cols ×6, Ogre des forges ×4, Golem de fer ×2, Gorvak, golem-roi des forges ×1
- Lieux de lore (4) :
  - **La forge des anciens** (255, 232) — Une forge creusée dans la montagne, froide depuis des siècles. Des moules en forme de cœur sont alignés sur l'établi : des cœurs pour des golems.
  - **Le tombeau du premier forgeron** (210, 278) — Une tombe taillée dans le fer. L'épitaphe : « Il a donné un cœur au métal. Le métal ne le lui a jamais pardonné. »
  - **Le col du péage** (236, 262) — Une barrière de rondins barre le col. Une pancarte clouée : « Péage — par ordre du Collecteur ». Aucun sceau de Haldor dessus.
  - **Le Volcan Endormi** (274, 222) — Un cratère éteint, tapissé de mousse rouge. La terre est tiède sous les pieds. Les forgerons de Haldor viennent y chercher un fer qui ne rouille jamais.

#### Haldor, seigneur de la forteresse

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Monts de Fer — zone « Monts de Fer » — tuile (236.0, 243.0)
- ✅ **Mission donnée Q032** — Le péage de fer (arc a4, niveau 38) : Un « Collecteur » rançonne les convois au col des Monts de Fer en se réclamant de Haldor.
  - Déclencheur : Haldor apprend qu'on usurpe son nom.
  - Proposition (déjà écrite) : « Un péage à mon nom ? Je n'ai jamais rien réclamé à ceux qui nourrissent ma forteresse. Va au **col du péage** et ramène-moi ce « Collecteur » — ou ce qu'il en restera. »
- ✅ **Quête secondaire** — Q029 — Les cols gardés : Les harpies empêchent les mineurs de passer. Abats-en **8**. (récompense 1500 or, 2300 XP)
- ✅ **Quête secondaire** — Q030 — Le roi de fer : **Gorvak**, golem-roi, s'est réveillé au fond des forges du sud-est. Arrête-le avant qu'il ne forge une armée. (récompense 3200 or, 5300 XP)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Dorgan le forgeron

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `smith` — Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.
- **Emplacement** : Monts de Fer — zone « Monts de Fer » — tuile (239.0, 246.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Freya la marchande

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Monts de Fer — zone « Monts de Fer » — tuile (233.0, 246.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

### Région : Hurlevents

**Dossier de région (lore existant à évoquer)**

- Zones : Hurlevents
- Boss : **Skald, géant des vents** (`boss_hurlevents`) en (24, 340) — sbires : loup_vent, geant_roc
  - ✅ Indice de lore sur sa dépouille : Le géant des vents portait un sceau noir cousu dans sa ceinture.
- ✅ Parole du refuge : « Ici, le vent ne s'arrête jamais. Les anciens disent qu'il porte encore le dernier souffle d'Aether. Tiens bon sur tes jambes, voyageur. »
- Monstres rencontrés : Loup des hurlevents ×6, Harpie des tempêtes ×5, Géant des rocs ×3, Skald, géant des vents ×1
- Lieux de lore (3) :
  - **La harpe du vent** (20, 300) — Deux piliers reliés par des cordes tendues. Le vent y joue sans cesse. Ysold dit que c'est la voix du premier des Quatre Veilleurs.
  - **Le refuge abandonné** (80, 345) — Un abri de pierre, porte arrachée par le vent. Sur la table, quatre bols, trois retournés. Le quatrième est encore plein de neige.
  - **Le seuil du Monde des Dragons** (12, 294) — Une arche de pierre ouverte sur le vide, au sommet des Hurlevents. Le vent qui en sort est chaud et sent le soufre. Une inscription : « Seuls ceux qui ont surmonté les cinq épreuves peuvent passer. »

#### Ysold, gardienne du refuge

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Hurlevents — zone « Hurlevents » — tuile (40.0, 313.0)
- ✅ **Parole de refuge** : « Ici, le vent ne s'arrête jamais. Les anciens disent qu'il porte encore le dernier souffle d'Aether. Tiens bon sur tes jambes, voyageur. »
- ✅ **Ligne contextuelle** (condition `() => narrDone('q008')`) : « Selyne t'envoie ? Alors la brume de Brumeval s'est réveillée, et tu l'as apaisée. Les souffles de Nyx s'éveillent partout. Les Quatre Veilleurs ne sont plus que trois… mais c'est une autre histoire, pour quand tu seras prêt. »
- ✅ **Ligne contextuelle** (condition `() => narrWs('sans_nom')`) : « Drazek m'a écrit. Le Sans-Nom te connaît, maintenant. Ne voyage plus jamais en pensant que personne ne te regarde. »
- ✅ **Mission donnée Q011** — Le message de Selyne (arc a2, niveau 14) : Selyne a envoyé le héros aux Hurlevents. Ysold y garde le premier des quatre lieux où un souffle de Nyx s'est accroché au monde.
  - Déclencheur : Ysold reconnaît le nom de Selyne.
  - Proposition (déjà écrite) : « Les Quatre Veilleurs. C'est ainsi que les anciens nous appelaient : quatre gardiennes, quatre lieux où Nyx a laissé un souffle. Moi, le vent. **Orélia**, les cimes. **Morwen**, le Voile. **Iska**, le cœur de la montagne. Si l'écho de Brumeval s'est réveillé, les autres aussi. Commence par Orélia, aux Pics de Givrenuit : elle te parlera de la sentinelle prise dans la glace. »
- ✅ **Quête secondaire** — Q009 — Les cols hurlants : Les loups des hurlevents rôdent autour du refuge. Chasse-en **8**. (récompense 1700 or, 2600 XP)
- ✅ **Quête secondaire** — Q010 — Le géant qui commande au vent : **Skald**, géant des vents, attise les tempêtes depuis le sud-ouest. Fais-le taire. (récompense 3600 or, 6000 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Eirik le colporteur

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Hurlevents — zone « Hurlevents » — tuile (37.0, 317.0)
- ✅ **Mission donnée Q038** — Le col des loups (arc a5, niveau 44) : Une meute de loups des Hurlevents s'est installée dans le refuge abandonné. Eirik ne peut plus passer avec ses marchandises.
  - Déclencheur : Eirik a dû rebrousser chemin trois fois.
  - Proposition (déjà écrite) : « Les loups ont pris le **refuge abandonné**. Je ne leur veux pas de mal, mais je dois passer. Va voir, écoute la **harpe du vent** en chemin — Ysold dit qu'elle parle aux bêtes — et décide. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

### Région : Vallée des Ombres

**Dossier de région (lore existant à évoquer)**

- Zones : Vallée des Ombres
- Boss : **Vaelor le Déchu** (`boss_ombres`) en (176, 344) — sbires : ombre_errante, chevalier_dechu
  - ✅ Indice de lore sur sa dépouille : Vaelor le Déchu, en mourant : « Il m'a promis de me rendre mon nom… »
- ✅ Parole du refuge : « La Vallée des Ombres est la cicatrice laissée par Nyx. Les Veilleurs du Voile y montent la garde depuis mille ans. Si l'Aube faiblit ici, elle faiblira partout. »
- Monstres rencontrés : Ombre errante ×5, Chevalier déchu ×5, Œil du Vide ×5, Vaelor le Déchu ×1
- Lieux de lore (2) :
  - **La borne du Voile** (120, 300) — Une borne noire marque la limite que les Veilleurs du Voile ne franchissent jamais seuls. Des noms y sont gravés : ceux qui l'ont franchie quand même.
  - **L'autel renversé** (175, 348) — Un autel couché sur le flanc. Son socle porte un cercle brisé, le même symbole que sur la souche noire de Sylvemousse.

#### Morwen, veilleuse du Voile

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Vallée des Ombres — zone « Vallée des Ombres » — tuile (140.0, 313.0)
- ✅ **Parole de refuge** : « La Vallée des Ombres est la cicatrice laissée par Nyx. Les Veilleurs du Voile y montent la garde depuis mille ans. Si l'Aube faiblit ici, elle faiblira partout. »
- ✅ **Ligne contextuelle** (condition `() => narrClue('cercle')`) : « Ce cercle brisé, je le connais. C'est la marque de ceux qui servent Nyx sans le savoir. Si tu l'as vu dans ta forêt, alors la Vallée des Ombres n'est pas la seule à saigner. »
- ✅ **Mission donnée Q013** — Les noms sur la borne (arc a2, niveau 46) : Morwen garde la Vallée des Ombres, la cicatrice laissée par Nyx. Sur la borne du Voile sont gravés les noms de ceux qui l'ont franchie.
  - Déclencheur : Orélia t'a envoyé vers Morwen.
  - Proposition (déjà écrite) : « Une couronne fendue ? Je connais ce signe. Va lire les noms sur la **borne du Voile**, puis cherche l'**autel renversé**, au fond de la vallée, vers le sud-est. Ensuite, reviens. »
- ✅ **Mission donnée Q014** — Ce qui reste de l'Éclipse (arc a2, niveau 48) : L'autel renversé est le lieu où l'Éclipse des Cent Nuits a commencé. Un écho y attend.
  - Déclencheur : Morwen te charge de faire taire l'écho de l'autel.
  - Proposition (déjà écrite) : « Retourne à l'**autel renversé**. L'écho de l'Éclipse s'y lèvera. Il est plus fort que ceux que tu as vus : c'est ici que tout a commencé. »
- ✅ **Mission donnée Q055** — Les noms grattés (arc a7, niveau 62) : Partout où le Sans-Nom passe, un nom est gratté au couteau. Morwen pense que c'est toujours le même.
  - Déclencheur : Morwen a appris ce qui s'est passé dans la crypte.
  - Proposition (déjà écrite) : « Le Sans-Nom efface un nom. Toujours le même, j'en suis sûre. Compare les traces : la **borne de la route de l'est**, près de Brumeval, la **borne du Voile**, la **crypte du bastion**. Puis va voir l'archiviste de Brumeval, **Édran**. »
- ✅ **Quête secondaire** — Q049 — Ce qui marche dans l'ombre : Les ombres errantes gagnent du terrain. Dissipe-en **8**. (récompense 1900 or, 2900 XP)
- ✅ **Quête secondaire** — Q050 — Le chevalier qui a trahi l'Aube : **Vaelor le Déchu** sert désormais Nyx, au sud-est de la vallée. Les Veilleurs du Voile demandent sa fin. (récompense 4000 or, 6700 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Selka la receleuse

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Vallée des Ombres — zone « Vallée des Ombres » — tuile (136.0, 317.0)
- ✅ **Ligne contextuelle** (condition `() => narrWs('voile_apaise')`) : « Les Veilleurs du Voile sourient. C'est mauvais pour mes affaires : les gens heureux achètent moins de talismans. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Veyra, chasseuse de démons

- **PNG** : `npc_m_dagues` — `assets/looks/npc_m_dagues.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Vallée des Ombres — zone « Vallée des Ombres » — tuile (144.5, 324.5)
- ✅ **Action du cahier** : type `elite` — « Élites corrompues » — récompense {"gold": 900, "items": [["mithril", 2]], "rep": ["voile", 40]}
- ✅ **Biographie** : Elle traque les créatures nées de la corruption. Ses contrats font surgir les élites tapies dans l'ombre.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : ironique, chuchoté, ombre (proposition)

### Région : Fjord des Baleines

**Dossier de région (lore existant à évoquer)**

- Zones : Fjord des Baleines
- Boss : **Hrafn, roi des pillards du fjord** (`boss_fjord`) en (272, 340) — sbires : pillard_fjord, ours_glace
  - ✅ Indice de lore sur sa dépouille : Le roi des pillards gardait un coffret vide frappé d'un cercle brisé.
- ✅ Parole du refuge : « Les baleines du fjord chantent quand la mer est en paix. Elles se taisent depuis l'arrivée de Hrafn. La Ligue des Navigateurs paiera qui leur rendra leur chant. »
- Monstres rencontrés : Pillard du fjord ×5, Serpent des mers ×5, Ours des glaces ×4, Hrafn, roi des pillards du fjord ×1
- Lieux de lore (2) :
  - **Le squelette de baleine** (260, 300) — Les côtes d'une baleine géante forment une arche sur la grève. Les enfants de Maelor y gravent leur nom le jour de leur premier voyage en mer.
  - **La Mer Intérieure** (230, 330) — Au bout du fjord, l'eau s'élargit en une mer calme, entourée de falaises. Les baleines viennent y mettre bas, loin des tempêtes.

#### Maelor, maître du port

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Fjord des Baleines — zone « Fjord des Baleines » — tuile (236.0, 315.0)
- ✅ **Parole de refuge** : « Les baleines du fjord chantent quand la mer est en paix. Elles se taisent depuis l'arrivée de Hrafn. La Ligue des Navigateurs paiera qui leur rendra leur chant. »
- ✅ **Quête secondaire** — Q019 — Le chant des baleines : Les serpents des mers effraient les baleines. Chasse-en **6**. (récompense 2100 or, 3200 XP)
- ✅ **Quête secondaire** — Q020 — Le roi des pillards : **Hrafn** rançonne les baleiniers depuis le sud-est du fjord. Rends le port à Maelor. (récompense 4500 or, 7500 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Olyss la baleinière

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Fjord des Baleines — zone « Fjord des Baleines » — tuile (233.0, 319.0)
- ✅ **Ligne contextuelle** (condition `() => narrDone('q037') && narrDone('q024')`) : « Elles sont revenues. Toutes. La Mer Intérieure chante de nouveau. Je n'ai jamais été aussi heureuse de ne rien chasser. »
- ✅ **Mission donnée Q037** — Les baleines égarées (arc a5, niveau 50) : Des baleines s'échouent sur la grève du fjord. Olyss, qui les chasse depuis l'enfance, refuse de croire au hasard.
  - Déclencheur : Olyss contemple une baleine échouée, sans son harpon.
  - Proposition (déjà écrite) : « Je chasse les baleines, oui. Mais je ne les laisse pas mourir sur le sable. Elles fuient quelque chose. Va voir le **squelette de baleine** sur la grève, puis la **Mer Intérieure**, au bout du fjord : c'est là qu'elles devraient être. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Délian le charpentier

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `smith` — Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.
- **Emplacement** : Fjord des Baleines — zone « Fjord des Baleines » — tuile (240.0, 319.0)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

### Région : Archipel des Sirènes

**Dossier de région (lore existant à évoquer)**

- Zones : Archipel des Sirènes
- Boss : **Nérissa, reine des sirènes** (`boss_archipel`) en (70, 412) — sbires : sirene, corsaire
  - ✅ Indice de lore sur sa dépouille : Nérissa chantait dans une conque scellée de cire noire.
- ✅ Parole du refuge : « Les sirènes chantaient pour guider les marins. Depuis que Nérissa règne, elles les noient. Pour aller d'île en île, il te faudra une monture qui nage. »
- Monstres rencontrés : Corsaire des sirènes ×3, Crabe géant ×3, Sirène de l'archipel ×2, Nérissa, reine des sirènes ×1
- Lieux de lore (2) :
  - **La conque de Nérissa** (50, 400) — Une conque énorme posée sur un rocher. En y collant l'oreille, on entend un chant lointain, triste, qui ne finit jamais.
  - **Les récifs Corailnoir** (30, 424) — Des coraux noirs aux reflets violets, coupants comme du verre. Les sirènes y cachaient leurs trésors ; les pêcheurs de perles y laissent leurs mains.

#### Vess, cheffe de l'archipel

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Archipel des Sirènes — zone « Archipel des Sirènes » — tuile (40.0, 385.0)
- ✅ **Parole de refuge** : « Les sirènes chantaient pour guider les marins. Depuis que Nérissa règne, elles les noient. Pour aller d'île en île, il te faudra une monture qui nage. »
- ✅ **Mission donnée Q024** — Le chant de la conque (arc a3, niveau 56) : Nérissa chantait pour attirer les marins. Depuis sa chute, la grande conque continue de chanter seule.
  - Déclencheur : Maelor t'a envoyé vers Vess.
  - Proposition (déjà écrite) : « « Quelque chose qui chante »… La **conque de Nérissa**. Elle chante encore, alors que sa reine est morte. Ce n'était pas Nérissa qui chantait : c'était ce qu'on avait caché dedans. Va l'écouter. Et sois prêt. »
- ✅ **Quête secondaire** — Q021 — Les corsaires des sirènes : Des corsaires pillent les îles. Élimines-en **3** (prends la Raie pour rejoindre leurs îles). (récompense 2400 or, 3600 XP)
- ✅ **Quête secondaire** — Q022 — Le chant de Nérissa : **Nérissa**, reine des sirènes, attire les marins sur l'île du sud-est. Brise son chant. (récompense 5000 or, 8200 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Neroth le pêcheur de perles

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Archipel des Sirènes — zone « Archipel des Sirènes » — tuile (37.0, 389.0)
- ✅ **Ligne contextuelle** (condition `() => narrWs('mer_silencieuse')`) : « Je plonge de nouveau sans boucher mes oreilles. Les perles sont plus belles quand on entend son propre cœur. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

### Région : Îles flottantes d'Aether

**Dossier de région (lore existant à évoquer)**

- Zones : Îles flottantes d'Aether
- Boss : **Séraphel, gardien des îles d'Aether** (`boss_aether`) en (172, 414) — sbires : gardien_aether, golem_celeste
  - ✅ Indice de lore sur sa dépouille : Le dernier gardien d'Aether désigne, avant de s'éteindre, l'île noire au sud-est.
- ✅ Parole du refuge : « Ces îles flottaient au-dessus de la Mer Intérieure bien avant la Couronne d'Aube. Leurs ruines parlent d'Aether lui-même. Sans griffon, tu ne verras que cette île. »
- Monstres rencontrés : Sylphe céleste ×4, Gardien d'Aether ×3, Golem céleste ×2, Séraphel, gardien des îles d'Aether ×1
- Lieux de lore (7) :
  - **Le cadran d'Aether** (148, 396) — Un cadran de pierre blanche dont l'aiguille tourne à l'envers. Eshara pense qu'il mesure le temps qui reste avant que les îles ne retombent.
  - **Les Ruines d'Aether** (118, 372) — Des colonnes blanches qui flottent à quelques pouces du sol. Une cité d'Aether, figée au moment de sa chute, et qui n'a jamais fini de tomber.
  - **L'Île du Néant** (182, 424) — Un îlot noir qui ne reflète aucune lumière. Le son s'y éteint. Seul un griffon ose s'y poser.
  - **Ruines — le parvis suspendu** (124, 378) — Un parvis de marbre qui tangue doucement. Des statues brisées montrent toutes la même direction : le cœur des ruines.
  - **Ruines — la bibliothèque renversée** (130, 384) — Des étagères au plafond, des livres qui flottent. Un seul est ouvert : « La Couronne d'Aube ne fut pas brisée. Elle fut partagée. »
  - **Ruines — l'horloge d'Aether** (136, 390) — Une horloge à quatre aiguilles, arrêtée. Sous le cadran : « Remets le temps dans l'ordre de la Création. »
  - **Ruines — la salle du trône vide** (142, 396) — Un trône de lumière, vide. Une couronne fendue est posée dessus, translucide. Un gardien d'Aether s'éveille à ton approche.

#### Eshara, archéologue d'Aether

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Îles flottantes d'Aether — zone « Îles flottantes d'Aether » — tuile (140.0, 385.0)
- ✅ **Parole de refuge** : « Ces îles flottaient au-dessus de la Mer Intérieure bien avant la Couronne d'Aube. Leurs ruines parlent d'Aether lui-même. Sans griffon, tu ne verras que cette île. »
- ✅ **Ligne contextuelle** (condition `() => narrDone('d02')`) : « La part de couronne pulse quand on l'approche du nord. Il y en a d'autres, j'en suis sûre. »
- ✅ **Mission donnée D02** — Les Ruines d'Aether (arc a6, niveau 60) : Au cœur des îles flottantes, une cité d'Aether n'a jamais fini de tomber. Eshara veut atteindre sa salle du trône.
  - Déclencheur : Le dernier gardien des îles est tombé : le chemin des ruines est libre.
  - Proposition (déjà écrite) : « Les **Ruines d'Aether** ! Parvis, bibliothèque, horloge, salle du trône. Les textes parlent d'une énigme du temps à l'horloge. Ne te trompe pas : l'horloge a des gardiens. »
- ✅ **Quête secondaire** — Q043 — Les gardiens endormis : Les gardiens d'Aether se sont réveillés hostiles. Apaises-en **3**. (récompense 2600 or, 3900 XP)
- ✅ **Quête secondaire** — Q044 — Le dernier gardien : **Séraphel** garde l'île la plus haute, au sud-est. Il faudra un griffon pour l'atteindre. (récompense 5500 or, 9000 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Luthen, dresseur de griffons

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `stable` — Écurie : monture volante (Griffon d'Aether).
- **Emplacement** : Îles flottantes d'Aether — zone « Îles flottantes d'Aether » — tuile (144.0, 389.0)
- ✅ **Ligne contextuelle** (condition `() => narrDone('q039')`) : « Mon griffon refuse de voler sans toi en vue. Je crois qu'il t'a adopté. »
- ✅ **Mission donnée Q039** — Le griffon blessé (arc a5, niveau 58) : Un jeune griffon est rentré blessé de l'Île du Néant. Luthen veut savoir ce qui l'a frappé, et le soigner.
  - Déclencheur : Luthen veille un griffon couché dans la paille.
  - Proposition (déjà écrite) : « Regarde ses ailes : elles sont grises, comme vidées. Il revient de l'**Île du Néant**. Rapporte-moi **5 herbes médicinales** pour l'onguent, puis va voir ce qu'il y a là-bas — mais seulement à dos de griffon. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Caldris le marchand d'éclats

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Îles flottantes d'Aether — zone « Îles flottantes d'Aether » — tuile (136.0, 389.0)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

#### Sareth, archéologue d'Aether

- **PNG** : `npc_relic` — `assets/looks/npc_relic.png`, `assets/demo/npc_relic_walk.png`, `godot/data/brumeval_v4/vie/npc_relic_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Îles flottantes d'Aether — zone « Îles flottantes d'Aether » — tuile (142.5, 394.5)
- ✅ **Action du cahier** : type `deliver` — « Fragments d'Aether » — récompense {"gold": 500, "items": [["chronique", 1]], "rel": 8, "rep": ["archives", 30]} ; livraison [["fragment_runique", 3]]
- ✅ **Biographie** : Elle dresse l'inventaire des ruines flottantes et achète les fragments runiques qu'elle relie en chroniques.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : passionné, parle d'histoires d'objets (proposition)

### Région : Terres Corrompues

**Dossier de région (lore existant à évoquer)**

- Zones : Terres Corrompues
- Boss : **Nyrathos, rejeton de Nyx** (`boss_corrompues`) en (272, 412) — sbires : horreur, cultiste_nyx
  - ✅ Indice de lore sur sa dépouille : Le rejeton de Nyx naît d'un sceau noir planté dans la terre comme une graine.
- ✅ Parole du refuge : « Ici, Nyx a laissé plus qu'une cicatrice : la terre vit et elle a faim. Nous tenons ce bastion pour que la corruption ne descende pas vers les villages. »
- Monstres rencontrés : Cultiste de Nyx ×5, Loup corrompu ×5, Horreur corrompue ×4, Nyrathos, rejeton de Nyx ×1
- Lieux de lore (2) :
  - **L'arbre qui saigne** (246, 400) — Un arbre dont l'écorce suinte une sève noire. Rien ne pousse à trois pas de lui. Nyra vient chaque semaine mesurer le cercle : il s'agrandit.
  - **La crypte du dernier bastion** (268, 418) — Une crypte creusée sous le bastion. Sur chaque tombe, le même nom a été gratté au couteau. Au fond, une odeur de cire chaude.

#### Drazek, chef du dernier bastion

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Terres Corrompues — zone « Terres Corrompues » — tuile (236.0, 387.0)
- ✅ **Parole de refuge** : « Ici, Nyx a laissé plus qu'une cicatrice : la terre vit et elle a faim. Nous tenons ce bastion pour que la corruption ne descende pas vers les villages. »
- ✅ **Mission donnée Q054** — Le Sans-Nom (arc a7, niveau 62) : Le Sans-Nom passe par la crypte du dernier bastion. Les Veilleuses ont vu ses échos ; personne ne l'a jamais vu, lui.
  - Déclencheur : Drazek te confie la clé de la crypte.
  - Proposition (déjà écrite) : « Descends dans la **crypte du bastion**. S'il y est, tu le sauras. S'il n'y est pas… il y aura laissé quelque chose. Il laisse toujours quelque chose. »
- ✅ **Mission donnée Q056** — Le dernier sceau (arc a7, niveau 66) : Les sceaux noirs sont forgés sur l'Île du Néant. Le forgeron y travaille encore.
  - Déclencheur : Drazek a recoupé tes indices.
  - Proposition (déjà écrite) : « Une forge à sceaux sur l'**Île du Néant**… Si tu détruis la forge, le Sans-Nom ne pourra plus réveiller d'échos. Va. Et méfie-toi de ce qui la garde. »
- ✅ **Quête secondaire** — Q051 — Purifier le sol : Les cultistes de Nyx entretiennent la corruption. Élimines-en **8**. (récompense 2800 or, 4200 XP)
- ✅ **Quête secondaire** — Q052 — Le rejeton de Nyx : **Nyrathos**, né de la corruption, grandit au sud-est des Terres. Tue-le avant qu'il ne devienne un second Malvorak. (récompense 6000 or, 10000 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Nyra la purificatrice

- **PNG** : `npc_alchemist` — `assets/looks/npc_alchemist.png`, `assets/demo/npc_alchemist_walk.png`, `godot/data/brumeval_v4/vie/npc_alchemist_walk.png`
- **Rôle** : `alchimie` — Alchimiste : potions et transmutations. Dialogue : recettes, mise en garde sur les ingrédients.
- **Emplacement** : Terres Corrompues — zone « Terres Corrompues » — tuile (233.0, 391.0)
- ✅ **Ligne contextuelle** (condition `() => narrWs('sans_nom')`) : « Le cercle de l'arbre ne grandit plus. Pour la première fois, ma mesure est la même que la semaine dernière. »
- ✅ **Mission donnée Q053** — La sève noire (arc a7, niveau 58) : L'arbre qui saigne s'étend chaque semaine. Des cultistes de Nyx viennent y recueillir la sève.
  - Déclencheur : Nyra revient de sa mesure hebdomadaire, le visage fermé.
  - Proposition (déjà écrite) : « Le cercle de l'**arbre qui saigne** a encore grandi. Les cultistes y récoltent la sève. Va voir, chasse-les, et rapporte à **Drazek** ce qu'ils disent. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : curieux, précis sur les ingrédients, humour sec (proposition)

#### Amon, prêtre déchu

- **PNG** : `npc_runemaster` — `assets/looks/npc_runemaster.png`, `assets/demo/npc_runemaster_walk.png`, `godot/data/brumeval_v4/vie/npc_runemaster_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Terres Corrompues — zone « Terres Corrompues » — tuile (240.5, 396.5)
- ✅ **Action du cahier** : type `deliver` — « Purification » — récompense {"gold": 350, "buff": true, "rel": 8, "rep": ["voile", 25]} ; livraison [["essence_spectrale", 4]]
- ✅ **Biographie** : Ancien prêtre du Voile, rongé par une marque de Nyx. Il purifie ce qu'il peut pour racheter ce qu'il a laissé faire.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : solennel, parle en formules et en symboles (proposition)

### Région : Mines de Mithral

**Dossier de région (lore existant à évoquer)**

- Zones : Mines de Mithral
- Boss : **Durgrim, roi des mines** (`boss_mines`) en (24, 484) — sbires : mineur_maudit, golem_mithral
  - ✅ Indice de lore sur sa dépouille : Le roi sous la montagne tenait un sceau noir dans son poing de pierre.
- ✅ Parole du refuge : « Le mithral de ces galeries a servi à forger la Couronne d'Aube. Depuis que Durgrim s'est réveillé, les galeries profondes sont maudites. Le Cercle des Artisans paie le moindre éclat. »
- Monstres rencontrés : Mineur maudit ×6, Chauve-souris de mithral ×5, Golem de mithral ×3, Durgrim, roi des mines ×1
- Lieux de lore (1) :
  - **Le dernier wagonnet** (50, 470) — Un wagonnet renversé, rempli de mithral brut. Les mineurs l'ont abandonné en fuyant. Personne n'est revenu le chercher.

#### Brann, contremaître des mines

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Mines de Mithral — zone « Mines de Mithral » — tuile (40.0, 457.0)
- ✅ **Parole de refuge** : « Le mithral de ces galeries a servi à forger la Couronne d'Aube. Depuis que Durgrim s'est réveillé, les galeries profondes sont maudites. Le Cercle des Artisans paie le moindre éclat. »
- ✅ **Quête secondaire** — Q045 — Les mineurs maudits : Une malédiction a frappé les mineurs disparus. Libère **8** mineurs maudits. (récompense 3000 or, 4500 XP)
- ✅ **Quête secondaire** — Q046 — Le roi sous la montagne : **Durgrim**, roi des mines, garde le filon le plus pur au sud-ouest. Il ne laissera passer personne. (récompense 6500 or, 10800 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Varn le marchand de minerai

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Mines de Mithral — zone « Mines de Mithral » — tuile (37.0, 461.2)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

### Région : Cavernes de Lave

**Dossier de région (lore existant à évoquer)**

- Zones : Cavernes de Lave
- Boss : **Pyrrhos, cœur de magma** (`boss_lave`) en (176, 488) — sbires : elementaire_magma, salamandre_geante
  - ✅ Indice de lore sur sa dépouille : Pyrrhos portait un sceau noir incrusté dans son cœur de magma.
- ✅ Parole du refuge : « Sous les îles d'Aether coule un fleuve de feu. Les anciens forgeaient ici les armes de rang S. Pyrrhos, le cœur de magma, s'agite : la montagne pourrait céder. »
- Monstres rencontrés : Chauve-souris de lave ×6, Salamandre géante ×5, Élémentaire de magma ×4, Pyrrhos, cœur de magma ×1
- Lieux de lore (2) :
  - **Le cœur battant** (150, 470) — Une roche rouge qui pulse lentement, comme un cœur. Iska dit que la montagne est vivante, et que ceci est la preuve.
  - **La fournaise endormie** (122, 490) — Une cheminée de lave refroidie. Dans l'obsidienne, la même couronne fendue que sur la tombe sans nom de Brumeval.

#### Iska, gardienne des cavernes

- **PNG** : `npc_guard` — `assets/looks/npc_guard.png`, `assets/demo/npc_guard_walk.png`, `assets/demo/npc_guard_slash.png`, `godot/data/brumeval_v4/vie/npc_guard_walk.png`, `godot/data/brumeval_v4/vie/npc_guard_slash.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Cavernes de Lave — zone « Cavernes de Lave » — tuile (140.0, 457.0)
- ✅ **Parole de refuge** : « Sous les îles d'Aether coule un fleuve de feu. Les anciens forgeaient ici les armes de rang S. Pyrrhos, le cœur de magma, s'agite : la montagne pourrait céder. »
- ✅ **Mission donnée Q015** — Le cœur qui bat trop vite (arc a2, niveau 70) : Iska garde le cœur battant de la montagne. Depuis peu, il bat trop vite, et des braises vivantes en sortent.
  - Déclencheur : Morwen t'a envoyé vers Iska.
  - Proposition (déjà écrite) : « Tu sens la chaleur ? Le **cœur battant** s'emballe. Des braises vivantes en sortent et brûlent mes galeries. Calme-les, et regarde le cœur de près : quelque chose le pousse. »
- ✅ **Mission donnée Q016** — Le dernier Veilleur (arc a2, niveau 74) : Le dernier souffle de Nyx dort à la fournaise endormie, sous les îles d'Aether.
  - Déclencheur : Iska sait où se trouve le dernier écho.
  - Proposition (déjà écrite) : « Va à la **fournaise endormie**. L'écho qui s'y lèvera porte la couronne fendue, comme les autres. Quand il sera tombé, retourne voir Ysold : c'est elle qui a commencé, c'est à elle de finir. »
- ✅ **Quête secondaire** — Q065 — Épreuve du magma : Première épreuve légendaire : abats **6** élémentaires de magma. (récompense 3200 or, 4800 XP)
- ✅ **Quête secondaire** — Q066 — Le cœur de la montagne : **Pyrrhos**, cœur de magma, bat au sud-est des cavernes. Éteins-le. (récompense 7000 or, 11500 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : direct, vigilant, phrases courtes (proposition)

#### Ulrik Braisefer, forgeron du magma

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `smith` — Forgeron : forge, amélioration d'armes et d'armures. Dialogue : accueil atelier, explication des améliorations, échec/réussite.
- **Emplacement** : Cavernes de Lave — zone « Cavernes de Lave » — tuile (143.0, 461.2)
- ✅ **Ligne contextuelle** (condition `() => narrDone('q015')`) : « Le cœur bat de nouveau au bon rythme. Ma forge aussi. Le métal coule comme il faut. »
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

#### Varkos, forge des légendes

- **PNG** : `npc_smith` — `assets/looks/npc_smith.png`, `assets/demo/npc_smith_walk.png`, `godot/data/brumeval_v4/vie/npc_smith_walk.png`
- **Rôle** : `cahier` — PNJ du cahier des charges : action dédiée (livraison, chasse, troc…) + bio.
- **Emplacement** : Cavernes de Lave — zone « Cavernes de Lave » — tuile (144.5, 468.5)
- ✅ **Action du cahier** : type `legend` — « Forge des légendes » — récompense {}
- ✅ **Biographie** : Forgeron millénaire réveillé par la chute de Malvorak. Il pousse une arme au-delà de ses limites, une seule fois.
- ✍️ **À écrire** : 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : voix rude, concrète, vocabulaire d'atelier (proposition)

### Région : Temple Enfoui

**Dossier de région (lore existant à évoquer)**

- Zones : Temple Enfoui
- Boss : **L'Oracle enfoui** (`boss_temple`) en (272, 484) — sbires : gardien_temple, pretre_enfoui
  - ✅ Indice de lore sur sa dépouille : L'Oracle enfoui murmure : « Le Sans-Nom m'a demandé l'avenir. Je le lui ai donné. »
- ✅ Parole du refuge : « Ce temple a été englouti quand Nyx a touché la terre. Les fresques racontent le Premier Souffle, et ce qu'Aether a perdu ce jour-là. Aide-moi à atteindre l'Oracle. »
- Monstres rencontrés : Gardien du temple ×5, Serpent du temple ×5, Prêtre enfoui ×4, L'Oracle enfoui ×1
- Lieux de lore (6) :
  - **La fresque des deux puissances** (246, 472) — Une fresque presque intacte : une figure de lumière et une figure d'ombre se tendent la main au-dessus d'un monde en formation. Ni l'une ni l'autre n'a l'air menaçante.
  - **Les Abysses du Silence** (268, 498) — Un escalier qui descend sous le Temple Enfoui. Chaque marche étouffe un peu plus les bruits. Au bout, le silence est total.
  - **Abysses — la salle des échos muets** (262, 490) — Des bouches de pierre ouvertes sur les murs, toutes muettes. Au sol : « Ici, on ne parle pas. On écoute. »
  - **Abysses — la galerie des noms** (256, 482) — Des centaines de noms gravés, tous effacés au couteau sauf un : celui d'un prêtre d'Aether, Orvann l'Ancien.
  - **Abysses — la porte des trois voix** (250, 474) — Une porte sans poignée. Trois cavités dans la pierre : un soleil, un croissant de lune, un cercle brisé.
  - **Abysses — le sanctuaire du silence** (244, 466) — Une salle ronde où même ton souffle ne fait plus de bruit. Au centre, une silhouette de pierre se tourne vers toi.

#### Orvann, archéologue du temple

- **PNG** : `npc_mage` — `assets/looks/npc_mage.png`, `assets/demo/npc_mage_walk.png`, `godot/data/brumeval_v4/vie/npc_mage_walk.png`
- **Rôle** : `south` — Chef de refuge régional : accueil du voyageur, présentation de la région, quêtes secondaires de la région.
- **Emplacement** : Temple Enfoui — zone « Temple Enfoui » — tuile (236.0, 459.0)
- ✅ **Parole de refuge** : « Ce temple a été englouti quand Nyx a touché la terre. Les fresques racontent le Premier Souffle, et ce qu'Aether a perdu ce jour-là. Aide-moi à atteindre l'Oracle. »
- ✅ **Mission donnée D01** — Les Abysses du Silence (arc a6, niveau 76) : Sous le Temple Enfoui, un escalier descend vers les Abysses du Silence, où les prêtres d'Aether enfermaient ce qui ne devait jamais être dit.
  - Déclencheur : Orvann a trouvé l'escalier derrière l'autel de l'Oracle.
  - Proposition (déjà écrite) : « Derrière l'autel de l'Oracle, un escalier. Les textes l'appellent les **Abysses du Silence**. Quatre salles, une porte qui demande la bonne réponse, et un gardien. Mon ancêtre, Orvann l'Ancien, y est descendu. Il n'est pas remonté. »
- ✅ **Quête secondaire** — Q047 — Les gardiens du seuil : Les gardiens du temple empêchent les fouilles. Écarte-en **8**. (récompense 3400 or, 5100 XP)
- ✅ **Quête secondaire** — Q048 — L'Oracle enfoui : Au sud-est du temple, **l'Oracle** connaît la vérité sur Aether et Nyx. Il faudra le vaincre pour l'entendre. (récompense 7500 or, 12500 XP)
- ✍️ **À écrire** : 3 répliques de repos ; réaction après la mort du boss régional ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : mesurée, savante, un peu mystérieuse (proposition)

#### Nymor le copiste

- **PNG** : `npc_merchant` — `assets/looks/npc_merchant.png`, `assets/demo/npc_merchant_walk.png`, `godot/data/brumeval_v4/vie/npc_merchant_walk.png`
- **Rôle** : `shop` — Marchand : ouvre la boutique (achat/vente). Dialogue : accueil, négociation, refus faute d'or, adieux.
- **Emplacement** : Temple Enfoui — zone « Temple Enfoui » — tuile (233.0, 463.0)
- ✍️ **À écrire** : accueil + biographie (rien n'existe) ; textes de service (ouverture, succès, refus, adieux) ; 3 répliques de repos ; réactions jour/nuit et réputation.
- 🟡 **Ton de voix (PROPOSITION)** : bavard, chaleureux, parle de prix et de routes (proposition)

### Habitants du village absents de la liste de PNJ du monde

Trois habitants du village existent dans Godot (données de vie `vie.json` et répliques de `p2_bru_talk.gd`) mais ne figurent pas dans la liste des 96 PNJ de jeu3d : ils sont bien présents dans le jeu, ce n'est pas une erreur.

#### Hugues — le garde

- **PNG** : `npc_guard_walk` — `godot/data/brumeval_v4/vie/npc_guard_walk.png`
- **Emplacement** : village de Brumeval — domicile `None`
- ✅ **Emploi du temps** : 0 h pont (guard) ; 6 h place_n (work) ; 7 h place_n (patrol) ; 12 h aub_t4 (sit) ; 13 h place_n (patrol) ; 19 h fontaine_2 (chat) ; 20.5 h pont (guard)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`) :
  - « Halte… ah, ce n'est que toi. Je surveille le pont. »
  - « Le renard blanc ? Tu l'as suivi ? Alors il t'a choisi. »
  - « La nuit, de l'autre côté du pont, on voit parfois un renard blanc. On dit qu'il guide ceux qui le suivent. »
  - « Un, deux ! Un, deux ! — Pardon, l'entraînement du matin. »
  - «  Je fais ma ronde. Brumeval est calme, et je compte bien que ça dure. »
- ✍️ **À écrire** : biographie (aucune dans les données), répliques de repos supplémentaires, réactions à la réputation.
- 🟡 **Ton de voix (PROPOSITION)** : à définir avec le créateur.

#### Gwenna — l'aubergiste

- **PNG** : `npc_relic_walk` — `godot/data/brumeval_v4/vie/npc_relic_walk.png`
- **Emplacement** : village de Brumeval — domicile `auberge`
- ✅ **Emploi du temps** : 0 h aub_lit (sleep) ; 6.5 h aub_comptoir (work) ; 23 h aub_lit (sleep)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`) :
  - «  Bienvenue au Chêne Tranquille ! Soupe, pain, et un lit si tu en as besoin. »
  - « Tu as vu Mousse ? Mon chat. Il dort au soleil près de la porte, ce paresseux. »
  - « Mousse t'a adopté, on dirait ! »
  - « Édran ? Il parle toujours du soleil quand il range ses livres. Drôle d'homme. »
  - « Édran a l'air plus léger, ces temps-ci. »
- ✍️ **À écrire** : biographie (aucune dans les données), répliques de repos supplémentaires, réactions à la réputation.
- 🟡 **Ton de voix (PROPOSITION)** : à définir avec le créateur.

#### Frère Anselme — le chapelain

- **PNG** : `npc_runemaster_walk` — `godot/data/brumeval_v4/vie/npc_runemaster_walk.png`
- **Emplacement** : village de Brumeval — domicile `chapelle`
- ✅ **Emploi du temps** : 0 h chap_autel (sleep) ; 6 h chap_autel (pray) ; 9 h place_c (wander) ; 11 h chap_autel (pray) ; 13.5 h banc_chene2 (sit) ; 16 h chap_autel (pray) ; 19 h place_o (chat) ; 21 h chap_autel (sleep)
- ✅ **Répliques déjà portées dans Godot** (`p2_bru_talk.gd`) :
  - « … que l'aube garde Brumeval. — Ah, bienvenue dans la chapelle, voyageur. »
  - «  La chapelle est ouverte à tous. »
  - « La statue de grenouille, près de la cascade ? Les anciens disaient qu'elle ne s'éveille qu'à l'aube. »
  - « Tu as vu la grenouille s'éveiller ? Peu de gens peuvent en dire autant. »
- ✍️ **À écrire** : biographie (aucune dans les données), répliques de repos supplémentaires, réactions à la réputation.
- 🟡 **Ton de voix (PROPOSITION)** : à définir avec le créateur.

### Voyageurs aléatoires (rencontres sur les routes)

Des voyageurs apparaissent sur les routes : leurs noms, leurs sprites et leurs phrases existent déjà.

- ✅ **Noms** : Une colporteuse ; Un pèlerin ; Une éclaireuse ; Un vieux berger ; Un messager ; Une chasseuse ; Un ménestrel ; Une marchande de sel
- ✅ **Sprites** : `npc_merchant`, `npc_guard`, `npc_alchemist`, `npc_m_arc`, `npc_artisan`, `npc_mage`
- ✅ **Phrases** (`{dir}` = direction du lieu évoqué) :
  - « J'ai vu quelque chose d'étrange en passant, vers le {dir}. Je ne me suis pas arrêté : ce genre d'endroit, on le laisse aux héros. »
  - « Si tu cherches des histoires, va vers le {dir}. Les anciens de la région en parlent à voix basse. »
  - « On raconte qu'il y a un lieu oublié vers le {dir}. Moi, je n'y suis jamais allé. Personne n'y va. »
  - « Vers le {dir}, j'ai senti un drôle de froid, comme si l'endroit se souvenait de quelque chose. »
- ✍️ **À écrire** : phrases par région, selon la météo et l'heure, rumeurs sur les primes (Garrik Bras-d'Enclume…).

### Tableau récapitulatif : les maîtres d'armes

| Maître | Style | Niveau | Lieu (jeu3d) | PNG |
|---|---|---:|---|---|
| Kaelen, maîtresse d'armes | epee | 1 | au terrain d'entraînement, à l'ouest du village | `npc_m_epee` |
| Maître Ren | katana | 3 | à l'orée du camp gobelin, à l'est de la forêt | `npc_m_katana` |
| Sylwen la chasseuse | arc | 2 | près de l'étang, à l'ouest de la forêt | `npc_m_arc` |
| Morvane le faucheur | faux | 4 | à l'entrée du cimetière oublié, au nord-ouest | `npc_m_faux` |
| Gardien Bram | bouclier | 2 | à la porte nord du village | `npc_m_bouclier` |
| Vesh l'Ombre | dagues | 3 | dans les ruelles à l'est du village | `npc_m_dagues` |
| Tarik des marais | lance | 3 | au sud-est du village | `npc_m_lance` |

### Montures et compagnons (dialogues d'acquisition)

- **Cheval de Brumeval** (`cheval`, terrestre) — prix 400 or — Monture terrestre : +75 % de vitesse sur la terre ferme. Condition : `P => hasStyleAny(P) ? null : 'Apprends d\'abord un style de combat.'`
- **Raie des brumes** (`raie`, aquatique) — prix 1500 or — Monture aquatique : glisse sur l'eau des lacs, rivières et marais (pas sur la lave ni l'abîme). Condition : `() => (typeof SAGA !== 'undefined' && G.flags[SAGA.marais.flag]) ? null : 'Brise d\'abord le sceau des marais (Mère Odile, Vasebourg).'`
- **Griffon d'Aether** (`griffon`, volante) — prix 15000 or — Monture volante : survole le vide entre les Îles flottantes d'Aether. Condition : `() => null`
- **Destrier des Plaines** (`destrier`, terrestre) — prix 3000 or — Monture terrestre : +100 % de vitesse. Bien dressé, il ne te désarçonne pas au premier coup (il faut deux coups). Condition : `P => hasStyleAny(P) ? (P.lvl >= 10 ? null : 'Niveau 10 requis.') : 'Apprends d\'abord un style de combat.'`
- **Lynx des neiges de Givrenuit** (`lynx`, terrestre) — prix 8000 or — Monture rare des Pics de Givrenuit : +95 % de vitesse, ne se laisse jamais désarçonner. Monture rare régionale (nom : PROPOSITION). Condition : `() => G.flags.dead_boss_neige ? null : 'Le lynx ne suit que celui qui a vaincu Kragh, gardien des Pics.'`
- **Dragon de Cendrefeu** (`dragon`, volante) — prix 0 or — Monture volante, récompense de quête : +125 % de vitesse, survole l'eau, la lave et le vide d'Aether. Condition : `() => 'Ne s\'achète pas : il naît d\'un œuf (quête « L\'œuf de Cendrefeu »).'`
- **Kaël, chasseur** (`kael`, sprite `npc_m_arc`) — Archer : tire de loin sur les ennemis que tu combats. Déblocage : Mission « Kaël le chasseur » (Destinées personnelles).
- **Panthère d'ombre** (`panthere`, sprite `wolf_brute`) — Mêlée : bondit sur les ennemis proches et les fait reculer. Déblocage : Mission « Le lien » (Créatures et liens).

## 4. Missions et quêtes liées aux PNJ (vue d'ensemble)

Pour chaque mission déjà écrite : qui la donne, où, de quoi elle parle. Les textes complets d'introduction sont dans les fiches PNJ ci-dessus.

| ID | Titre | Arc | Niveau | Donneur | Contexte |
|---|---|---|---:|---|---|
| Q001 | Le registre d'Édran | a1 | 2 | edran | Les gobelins du camp de l'est ont pillé la maison d'Édran, l'archiviste. Les pages du registre de Brumeval ont été dispersées dans la forêt. |
| Q002 | Les lanternes éteintes | a1 | 3 | Maëlys l'artisane | Chaque nuit, les lanternes des portes de Brumeval s'éteignent toutes seules. Maëlys, qui les fabrique, est persuadée qu'il ne s'agit pas du  |
| Q003 | Ce que Torven a vu | a1 | 4 | torven | Torven, le bûcheron, a cessé de travailler du jour au lendemain. Il refuse d'expliquer pourquoi. |
| Q004 | La source amère | a1 | 4 | liora | Les remèdes de Liora perdent leur effet : l'eau de la source de la forêt a pris un goût de cendre. |
| Q005 | Le coffre de Bérick | a1 | 5 | berick | Bérick, un marchand ambulant, a été dépouillé par les gobelins du camp de l'est. Il a tout perdu, sauf un secret : son coffre contient plus  |
| Q006 | Les noms du cimetière | a1 | 6 | neria | Néria est la fille du fossoyeur qui entretenait le cimetière oublié. Depuis que les squelettes l'occupent, elle ne peut plus y aller. |
| Q007 | La page manquante d'Orlan | a1 | 5 | orlan | Orlan, ancien cartographe, n'a jamais terminé sa carte de la forêt : un lieu dont il a entendu parler n'y figure pas. |
| Q008 | Le souffle du roi | a1 | 7 | selyne | La brume est un souffle de Nyx resté là où Aldaran est tombé. Les sceaux noirs l'ont réveillé. |
| Q011 | Le message de Selyne | a2 | 14 | Ysold, gardienne du refuge | Selyne a envoyé le héros aux Hurlevents. Ysold y garde le premier des quatre lieux où un souffle de Nyx s'est accroché au monde. |
| Q012 | L'écho des cimes | a2 | 16 | Orélia, veilleuse des cimes | Un souffle de Nyx dort au belvédère des cimes, au-dessus du village d'Orélia. |
| Q013 | Les noms sur la borne | a2 | 46 | Morwen, veilleuse du Voile | Morwen garde la Vallée des Ombres, la cicatrice laissée par Nyx. Sur la borne du Voile sont gravés les noms de ceux qui l'ont franchie. |
| Q014 | Ce qui reste de l'Éclipse | a2 | 48 | Morwen, veilleuse du Voile | L'autel renversé est le lieu où l'Éclipse des Cent Nuits a commencé. Un écho y attend. |
| Q015 | Le cœur qui bat trop vite | a2 | 70 | Iska, gardienne des cavernes | Iska garde le cœur battant de la montagne. Depuis peu, il bat trop vite, et des braises vivantes en sortent. |
| Q016 | Le dernier Veilleur | a2 | 74 | Iska, gardienne des cavernes | Le dernier souffle de Nyx dort à la fournaise endormie, sous les îles d'Aether. |
| Q023 | Le journal de la Fortune grise | a3 | 20 | Nyméa, capitaine du port | Le Capitaine Morne est tombé, mais personne ne sait pourquoi il refusait de mourir. Son navire, la Fortune grise, gît quelque part sur la cô |
| Q024 | Le chant de la conque | a3 | 56 | Vess, cheffe de l'archipel | Nérissa chantait pour attirer les marins. Depuis sa chute, la grande conque continue de chanter seule. |
| Q031 | La route du sel | a4 | 34 | Kharim le caravanier | Le sel de l'oasis, le blé des plaines et le fer des monts voyagent sur la même route. Depuis peu, les convois arrivent incomplets. |
| Q032 | Le péage de fer | a4 | 38 | Haldor, seigneur de la forteresse | Un « Collecteur » rançonne les convois au col des Monts de Fer en se réclamant de Haldor. |
| Q035 | La clochette du nid | a5 | 30 | Rhogar l'herboriste | Les panthères d'ombre de Sangvert attaquent sans raison. Rhogar pense qu'elles n'ont pas toujours été sauvages. |
| Q036 | Celle qui attend | a5 | 32 | Vaëlys, éclaireuse de Sangvert | Une clochette nettoyée et des herbes apaisantes pourraient rendre aux panthères leur calme, sans combat. |
| Q053 | La sève noire | a7 | 58 | Nyra la purificatrice | L'arbre qui saigne s'étend chaque semaine. Des cultistes de Nyx viennent y recueillir la sève. |
| Q054 | Le Sans-Nom | a7 | 62 | Drazek, chef du dernier bastion | Le Sans-Nom passe par la crypte du dernier bastion. Les Veilleuses ont vu ses échos ; personne ne l'a jamais vu, lui. |
| Q057 | Les rubans du chêne | a8 | 8 | liora | Le registre de Brumeval le disait : en l'an 201, le mariage de Torven et Liora a été reporté à cause de la brume. La brume n'est plus. |
| Q058 | Le médaillon de Bérick | a8 | 10 | berick2 | Le médaillon de Bérick porte la couronne fendue de la tombe sans nom. Sa famille gardait une tombe à Brumeval. |
| Q037 | Les baleines égarées | a5 | 50 | Olyss la baleinière | Des baleines s'échouent sur la grève du fjord. Olyss, qui les chasse depuis l'enfance, refuse de croire au hasard. |
| Q038 | Le col des loups | a5 | 44 | Eirik le colporteur | Une meute de loups des Hurlevents s'est installée dans le refuge abandonné. Eirik ne peut plus passer avec ses marchandises. |
| Q039 | Le griffon blessé | a5 | 58 | Luthen, dresseur de griffons | Un jeune griffon est rentré blessé de l'Île du Néant. Luthen veut savoir ce qui l'a frappé, et le soigner. |
| Q040 | Le lien | a5 | 58 | Vaëlys, éclaireuse de Sangvert | Panthères, baleines, loups, griffon : partout, le héros a choisi de comprendre les bêtes plutôt que de les combattre. |
| Q055 | Les noms grattés | a7 | 62 | Morwen, veilleuse du Voile | Partout où le Sans-Nom passe, un nom est gratté au couteau. Morwen pense que c'est toujours le même. |
| Q056 | Le dernier sceau | a7 | 66 | Drazek, chef du dernier bastion | Les sceaux noirs sont forgés sur l'Île du Néant. Le forgeron y travaille encore. |
| Q059 | La carte d'Orlan | a8 | 12 | orlan | Orlan a fini la carte de la forêt. Il rêve maintenant d'une carte de tout Vélorne, mais ses yeux ne le portent plus. |
| Q060 | Les voix de Vélorne | a8 | 22 | edran | Édran veut écrire la chronique de la chute des quatre gardiens, avec les mots de ceux qui les ont vus tomber. |
| Q061 | La dernière garde du fossoyeur | a8 | 10 | neria | Le père de Néria est mort en gardant le cimetière. Depuis que la brume est partie, Néria rêve de lui chaque nuit, debout près du cercle de p |
| Q062 | Les trois lumières de Selyne | a8 | 30 | selyne | Selyne a eu une vision : trois lumières, dans trois lieux lointains, qu'il faut aller voir avant qu'elles ne s'éteignent. |
| Q063 | Les dettes de Bérick | a8 | 12 | berick2 | Bérick doit de l'argent à une bande de pillards du désert depuis sa faillite. Ils sont venus le menacer au camp d'Arkhan. |
| Q064 | Kaël le chasseur | a8 | 9 | kael | Kaël, un chasseur de la forêt, cherche quelqu'un avec qui chasser depuis que la brume a emporté son compagnon de route. |
| Q067 | L'épreuve du givre | a9 | 80 | odran | Maître Odran garde les cinq épreuves qui ouvrent le seuil du Monde des Dragons. |
| Q068 | L'épreuve des sables | a9 | 82 | odran | La deuxième épreuve se trouve au Sable Rouge. |
| Q069 | L'épreuve des âmes | a9 | 84 | odran | La troisième épreuve se trouve au Marais des Âmes. |
| Q070 | L'épreuve du volcan | a9 | 86 | odran | La quatrième épreuve se trouve au Volcan Endormi. |
| Q071 | L'épreuve des astres | a9 | 88 | odran | La cinquième épreuve se trouve dans la Forêt Astrale. |
| Q072 | Le seuil des dragons | a9 | 90 | odran | Les cinq épreuves sont surmontées. Le seuil du Monde des Dragons attend son gardien ultime. |
| D01 | Les Abysses du Silence | a6 | 76 | Orvann, archéologue du temple | Sous le Temple Enfoui, un escalier descend vers les Abysses du Silence, où les prêtres d'Aether enfermaient ce qui ne devait jamais être dit |
| D02 | Les Ruines d'Aether | a6 | 60 | Eshara, archéologue d'Aether | Au cœur des îles flottantes, une cité d'Aether n'a jamais fini de tomber. Eshara veut atteindre sa salle du trône. |

Arcs :

- `main` — **Le Sceau noir** : La trame principale : l'éveil, Grakhul, les quatre gardiens et la Citadelle de Malvorak.
- `a1` — **Débuts à Brumeval** : Depuis l'arrivée de Grakhul, une brume grise monte du vieux cimetière. Personne au village ne veut en parler.
- `a2` — **Les Quatre Veilleurs** : Quatre gardiens veillent sur les marches du monde. Le premier se trouve aux Hurlevents.
- `a3` — **Peuples de la mer** : Port-Épave, le fjord et l'archipel : ceux qui vivent de la mer et des épaves.
- `a4` — **Routes commerciales et peuples** : Les caravanes relient les Plaines d'Or, l'oasis et les Monts de Fer.
- `a5` — **Créatures et liens** : Les bêtes de Vélorne perdent la raison. Les Gardiens du Vivant cherchent pourquoi.
- `a6` — **Archéologues d'Aether** : Les ruines d'Aether gardent la mémoire de la Couronne d'Aube.
- `a7` — **Ombres et corruption** : Là où Nyx a laissé sa marque, la terre elle-même se corrompt.
- `a8` — **Destinées personnelles** : Les histoires de ceux que le héros a croisés en chemin.
- `a9` — **Épreuves légendaires** : Des épreuves réservées à ceux qui ont tout vu.

Chroniques fondatrices (existantes, à citer dans les dialogues d'érudits) :

- ✅ Chronique I — Il y a mille ans, Vélorne n'était qu'un seul royaume, uni sous la Couronne d'Aube.
- ✅ Chronique II — L'Éclipse des Cent Nuits brisa la couronne. Ses éclats tombèrent sur les terres et devinrent les premières armes de rang S.
- ✅ Chronique III — Le dernier roi, Aldaran, mourut en défendant Brumeval. On raconte que son âme garde encore le vieux cimetière.
- ✅ Chronique IV — Les orcs du nord ne sont pas venus par hasard : quelque chose, au-delà des montagnes, les chasse vers le sud.
- ✅ Chronique V — Les sanctuaires des lames furent bâtis par les forgerons-prêtres pour rappeler les armes perdues. Ils répondent encore à l'or.
- ✅ Chronique VI — Les Éclats d'Exception sont des fragments de la Couronne d'Aube. Les réunir, c'est appeler ce qui fut perdu.

## 5. Monstres, boss et créatures : PNG, lore, emplacements

Les ennemis n'ont pas de dialogue d'interlocuteur, mais ils portent du texte : **embuscades, indices de boss, plaintes de villageois, cris de combat**. Les PNG de monstres servent aussi de base aux répliques des PNJ (« Gare aux gelées ! »).

### Embuscades (✅ phrases existantes, à garder ou enrichir)

- `forest` — « Des brigands surgissent des fourrés ! » — ennemis : goblin_rogue, wolf_brute, orc_warrior, bee
- `ruins` — « Des morts se relèvent autour de toi ! » — ennemis : skeleton_archer, bat, dark_mage
- `camp` — « Les gobelins te tendent un piège ! » — ennemis : goblin_rogue, orc_warrior
- `desert` — « Des pillards jaillissent des dunes ! » — ennemis : chacal, pillard, serpent_sable, guerrier_sable
- `neige` — « Une meute sort de la tempête ! » — ennemis : loup_neiges, ogre_glace, squelette_gele, mage_givre
- `marais` — « Le marais s'agite : des créatures t'encerclent ! » — ennemis : gelee_toxique, moustique, ombre_marais, revenant
- `volcan` — « Des créatures de braise t'encerclent ! » — ennemis : salamandre, chauve_ardente, orc_forge, mage_cendre
- `citadelle` — « Des sbires de Malvorak te cernent ! » — ennemis : chevalier_demon, cultiste, garde_ossements

### Petits monstres animés (`assets/mon/`)

| PNG | Créature | Taille d'une image | Mort | Utilisée pour |
|---|---|---|---|---|
| `assets/mon/bat.png` | bat | 32×32 | `assets/mon/bat_death.png` | Chauve-souris, Chauve-souris ardente, Sylphe de cristal, Sylphe céleste, Chauve-souris de mithral, Chauve-souris de lave, Braise vivante |
| `assets/mon/bee.png` | bee | 32×32 | `assets/mon/bee_death.png` | Frelon géant, Moustique géant, Frelon doré, Harpie des cols, Harpie des tempêtes |
| `assets/mon/slime.png` | slime | 32×32 | `assets/mon/slime_death.png` | Gelée verte, Gelée toxique, Crabe des épaves, Crabe géant, Gelée corrompue |
| `assets/mon/snake.png` | snake | 32×32 | `assets/mon/snake_death.png` | Vipère, Serpent des sables, Serpent de Sangvert, Scorpion des mirages, Serpent des mers, Serpent du temple |
| `assets/mon/small_worm.png` | small_worm | 32×32 | — | — |
| `assets/mon/eyeball.png` | eyeball | 32×38 | — | Œil errant, Œil prismatique, Œil du Vide, Feu follet de brume |

### Ennemis par PNG (`assets/looks/`)

Pour chaque sprite : tous les types d'ennemis qui l'utilisent, leur élément, leurs points de vie, et les **régions où ils apparaissent** (d'après les points d'apparition du monde).

#### `dark_mage` — Mage noir (ennemi, lanceurs de sorts, sirènes, cultistes).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `dark_mage` | Nécromancien | — | 48 | 13 | caster | Forêt de Sylvemousse / Brumeval (1) |  |
| `ombre_marais` | Ombre du marais | — | 210 | 26 | caster | Marais de Grisebrume (4) |  |
| `sirene_brume` | Sirène des brumes | eau | 280 | 32 | caster | Côte des Épaves (2) |  |
| `mage_givre` | Mage du givre | — | 300 | 36 | caster | Pics de Givrenuit (4) |  |
| `sans_visage` | L'homme sans visage | — | 320 | 16 | caster | — |  |
| `mage_cendre` | Mage de cendre | — | 400 | 46 | caster | Cratère de Cendrefeu (4) |  |
| `cultiste` | Cultiste de Malvorak | — | 520 | 54 | caster | Citadelle de Malvorak (9) |  |
| `djinn` | Djinn des sables | feu | 620 | 64 | caster | Oasis des Mirages (4) |  |
| `ombre_errante` | Ombre errante | ombre | 1400 | 90 | caster | Vallée des Ombres (5) |  |
| `sirene` | Sirène de l'archipel | eau | 2000 | 108 | caster | Archipel des Sirènes (2) |  |
| `cultiste_nyx` | Cultiste de Nyx | ombre | 2400 | 126 | caster | Terres Corrompues (5) |  |
| `pretre_enfoui` | Prêtre enfoui | ombre | 3400 | 150 | caster | Temple Enfoui (4) |  |
| `boss_marais` | Mère Grisebrume, reine du marais | poison | 5200 | 52 | boss | Marais de Grisebrume (1) | oui |
| `echo_maree` | Écho de la marée | eau | 11000 | 116 | caster | — |  |
| `ombre_sans_nom` | Ombre du Sans-Nom | ombre | 13500 | 128 | caster | — |  |
| `boss_oasis` | Azhar, djinn des mirages | feu | 20125 | 100 | boss | Oasis des Mirages (1) | oui |
| `boss_archipel` | Nérissa, reine des sirènes | eau | 37950 | 140 | boss | Archipel des Sirènes (1) | oui |
| `gardien_astral` | Gardien des Astres | lumiere | 58000 | 204 | caster | — |  |

#### `demon_brute` — Brute démoniaque (ennemi, démons, magma).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `demon_brute` | Démon des ronces | — | 170 | 20 | melee | Forêt de Sylvemousse / Brumeval (1) |  |
| `elementaire` | Élémentaire de braise | feu | 760 | 58 | melee | Cratère de Cendrefeu (4) |  |
| `chevalier_demon` | Chevalier démon | — | 1000 | 66 | melee | Citadelle de Malvorak (6) |  |
| `golem_fer` | Golem de fer | — | 1400 | 78 | melee | Monts de Fer (2) |  |
| `horreur` | Horreur corrompue | — | 3400 | 132 | melee | Terres Corrompues (4) |  |
| `elementaire_magma` | Élémentaire de magma | feu | 4000 | 150 | melee | Cavernes de Lave (4) |  |
| `golem_mithral` | Golem de mithral | — | 4200 | 146 | melee | Mines de Mithral (3) |  |
| `boss_volcan` | Ignaroth, gardien de braise | feu | 10500 | 82 | boss | Cratère de Cendrefeu (1) | oui |
| `echo_magma` | Écho de la fournaise | feu | 15000 | 150 | melee | — |  |
| `boss_cristal` | Lumenor, colosse de cristal | lumiere | 16675 | 88 | boss | Forêt de Cristal (1) | oui |
| `forgeron_sceaux` | Forgeron des sceaux | ombre | 17000 | 150 | melee | — |  |
| `boss_monts` | Gorvak, golem-roi des forges | — | 24150 | 110 | boss | Monts de Fer (1) | oui |
| `boss_corrompues` | Nyrathos, rejeton de Nyx | ombre | 46000 | 154 | boss | Terres Corrompues (1) | oui |
| `gardien_volcan` | Gardien du Volcan | feu | 54000 | 196 | melee | — |  |
| `boss_lave` | Pyrrhos, cœur de magma | feu | 55200 | 168 | boss | Cavernes de Lave (1) | oui |
| `dragon_seuil` | Dragon du seuil | feu | 90000 | 230 | melee | — |  |

#### `goblin_rogue` — Gobelin voleur (ennemi).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `goblin_rogue` | Gobelin | — | 42 | 9 | melee | Forêt de Sylvemousse / Brumeval (4) |  |
| `pillard` | Pillard du désert | — | 130 | 17 | melee | Désert d'Arkhan (6) |  |
| `brigand` | Brigand des routes | — | 380 | 36 | melee | Plaines d'Or (8) |  |
| `pillard_fjord` | Pillard du fjord | — | 1600 | 96 | melee | Fjord des Baleines (5) |  |
| `corsaire` | Corsaire des sirènes | — | 2100 | 114 | melee | Archipel des Sirènes (3) |  |

#### `king_specter` — Spectre royal (ennemi, esprits et gardiens).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `king_specter` | Spectre du dernier roi | ombre | 760 | 19 | melee | — |  |
| `echo_brume` | Écho de la Brume | ombre | 1400 | 24 | melee | — |  |
| `echo_givre` | Écho du givre | glace | 2600 | 42 | melee | — |  |
| `echo_ombre` | Écho de l'Éclipse | ombre | 9500 | 108 | melee | — |  |
| `boss_malvorak` | Malvorak, Seigneur démon | ombre | 16000 | 100 | boss | Citadelle de Malvorak (1) | oui |
| `gardien_silence` | Gardien du Silence | ombre | 26000 | 165 | melee | — |  |
| `boss_ombres` | Vaelor le Déchu | ombre | 31050 | 126 | boss | Vallée des Ombres (1) | oui |
| `boss_aether` | Séraphel, gardien des îles d'Aether | lumiere | 41400 | 146 | boss | Îles flottantes d'Aether (1) | oui |
| `gardien_ames` | Gardien des Âmes | ombre | 50000 | 188 | melee | — |  |
| `boss_temple` | L'Oracle enfoui | ombre | 59800 | 176 | boss | Temple Enfoui (1) | oui |

#### `lizard_spearman` — Homme-lézard lancier (ennemi, tribus des sables et marais).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `lizard_spearman` | Homme-lézard | — | 54 | 12 | melee | Forêt de Sylvemousse / Brumeval (3) |  |
| `guerrier_sable` | Guerrier des sables | — | 190 | 22 | melee | Désert d'Arkhan (6) |  |
| `lezard_marais` | Chasseur des marais | poison | 300 | 28 | melee | Marais de Grisebrume (4) |  |
| `salamandre` | Salamandre | feu | 520 | 46 | melee | Cratère de Cendrefeu (6) |  |
| `lezard_sauvage` | Chasseur lézard sauvage | — | 700 | 58 | melee | Jungle Sangvert (5) |  |
| `boss_sultan` | Sultan Zahrak, roi des sables | feu | 3200 | 40 | boss | Désert d'Arkhan (1) | oui |
| `salamandre_geante` | Salamandre géante | feu | 3600 | 142 | melee | Cavernes de Lave (5) |  |
| `boss_jungle` | Ssyrath, reine-serpent | poison | 18975 | 94 | boss | Jungle Sangvert (1) | oui |
| `gardien_sable` | Gardien du Sable Rouge | terre | 46000 | 182 | melee | — |  |

#### `orc_chief` — Chef orc (boss de la forêt : Grakhul).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `boss_orc_chief` | Grakhul, Chef de guerre orc | — | 1100 | 22 | boss | Forêt de Sylvemousse / Brumeval (1) | oui |

#### `orc_warrior` — Guerrier orc (ennemi, aussi géants et seigneurs de guerre).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `orc_warrior` | Guerrier orc | — | 80 | 15 | melee | Forêt de Sylvemousse / Brumeval (3) |  |
| `ogre_glace` | Ogre des glaces | — | 520 | 42 | melee | Pics de Givrenuit (6) |  |
| `orc_forge` | Orc de la forge | — | 640 | 54 | melee | Cratère de Cendrefeu (4) |  |
| `golem_cristal` | Golem de cristal | — | 820 | 52 | melee | Forêt de Cristal (5) |  |
| `ogre_fer` | Ogre des forges | — | 1100 | 72 | melee | Monts de Fer (4) |  |
| `geant_roc` | Géant des rocs | — | 1800 | 92 | melee | Hurlevents (3) |  |
| `golem_celeste` | Golem céleste | — | 3000 | 124 | melee | Îles flottantes d'Aether (2) |  |
| `mineur_maudit` | Mineur maudit | — | 3200 | 134 | melee | Mines de Mithral (6) |  |
| `collecteur` | Le Collecteur | — | 6200 | 74 | melee | — |  |
| `boss_plaines` | Bralok, roi des brigands | — | 13225 | 78 | boss | Plaines d'Or (1) | oui |
| `boss_hurlevents` | Skald, géant des vents | — | 27600 | 118 | boss | Hurlevents (1) | oui |
| `boss_mines` | Durgrim, roi des mines | — | 50600 | 160 | boss | Mines de Mithral (1) | oui |

#### `skeleton_archer` — Squelette archer (ennemi, morts-vivants).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `skeleton_archer` | Squelette archer | — | 36 | 10 | archer | Forêt de Sylvemousse / Brumeval (3) |  |
| `momie_archere` | Momie archère | — | 120 | 18 | archer | Désert d'Arkhan (5) |  |
| `revenant` | Revenant noyé | — | 180 | 24 | archer | Marais de Grisebrume (5) |  |
| `squelette_gele` | Archer gelé | — | 250 | 30 | archer | Pics de Givrenuit (6) |  |
| `pirate_noye` | Pirate noyé | — | 300 | 30 | archer | Côte des Épaves (7) |  |
| `garde_ossements` | Garde d'ossements | — | 460 | 50 | archer | Citadelle de Malvorak (6) |  |
| `momie_ancienne` | Momie ancienne | — | 700 | 60 | archer | Oasis des Mirages (5) |  |
| `chevalier_dechu` | Chevalier déchu | — | 1700 | 96 | archer | Vallée des Ombres (5) |  |
| `gardien_aether` | Gardien d'Aether | — | 2600 | 120 | archer | Îles flottantes d'Aether (3) |  |
| `gardien_temple` | Gardien du temple | — | 3800 | 148 | archer | Temple Enfoui (5) |  |
| `boss_cote` | Capitaine Morne, le noyé | eau | 10350 | 70 | boss | Côte des Épaves (1) | oui |
| `gardien_trone` | Gardien du trône d'Aether | — | 15000 | 132 | archer | — |  |

#### `wolf_brute` — Loup brute (ennemi, aussi compagnon Panthère d'ombre).

| Clé | Nom | Élément | PV | Dégâts | IA | Régions d'apparition | Boss |
|---|---|---|---:|---:|---|---|---|
| `wolf_brute` | Loup-garou | — | 66 | 12 | charger | Forêt de Sylvemousse / Brumeval (2) |  |
| `chacal` | Chacal des dunes | — | 150 | 19 | charger | Désert d'Arkhan (9) |  |
| `loup_neiges` | Loup des neiges | — | 340 | 34 | charger | Pics de Givrenuit (9) |  |
| `loup_dore` | Loup des plaines | — | 420 | 38 | charger | Plaines d'Or (6) |  |
| `panthere` | Panthère d'ombre | — | 640 | 56 | charger | Jungle Sangvert (4) |  |
| `loup_vent` | Loup des hurlevents | — | 1300 | 82 | charger | Hurlevents (6) |  |
| `ours_glace` | Ours des glaces | — | 2200 | 104 | charger | Fjord des Baleines (4) |  |
| `loup_corrompu` | Loup corrompu | — | 2800 | 128 | charger | Terres Corrompues (5) |  |
| `boss_neige` | Kragh l'Alpha blanc | glace | 7600 | 66 | boss | Pics de Givrenuit (1) | oui |
| `boss_fjord` | Hrafn, roi des pillards du fjord | glace | 34500 | 134 | boss | Fjord des Baleines (1) | oui |
| `gardien_givre` | Gardien de Glaçâme | glace | 42000 | 175 | charger | — |  |

### Les 21 boss : lore et phrases

| Boss | Région | Position | Sprite | PV | Sbires | Indice de lore (✅ existant) |
|---|---|---|---|---:|---|---|
| Grakhul, Chef de guerre orc | Forêt de Sylvemousse / Brumeval | (48, 7) | `orc_chief` | 1100 | — | Sur le bouclier de Grakhul, un cercle brisé gravé, et une fiole vide : quelqu'un lui avait donné du courage en bouteille. |
| Sultan Zahrak, roi des sables | Désert d'Arkhan | (150, 30) | `lizard_spearman` | 3200 | pillard, guerrier_sable | Dans le turban de Zahrak, un sceau noir fendu. Une phrase brodée à l'intérieur : « Contre la peur. » |
| Kragh l'Alpha blanc | Pics de Givrenuit | (262, 26) | `wolf_brute` | 7600 | loup_neiges, ogre_glace | Au cou de Kragh, un collier de cuir portant un sceau noir, comme une médaille offerte. |
| Mère Grisebrume, reine du marais | Marais de Grisebrume | (44, 127) | `dark_mage` | 5200 | gelee_toxique, ombre_marais | Grisebrume serrait dans sa main un sceau noir et un remède inachevé. |
| Ignaroth, gardien de braise | Cratère de Cendrefeu | (150, 126) | `demon_brute` | 10500 | salamandre, elementaire | Le cœur d'Ignaroth s'éteint autour d'un sceau noir fondu dans la lave. |
| Malvorak, Seigneur démon | Citadelle de Malvorak | (246, 108) | `king_specter` | 16000 | chevalier_demon, cultiste | Malvorak, en tombant, murmure : « Je n'étais… que le premier… à dire oui… » |
| Capitaine Morne, le noyé | Côte des Épaves | (74, 184) | `skeleton_archer` | 9000 | pirate_noye, crabe_epave | Dans la cabine de Morne, une caisse vide marquée d'un cercle brisé. |
| Bralok, roi des brigands | Plaines d'Or | (176, 200) | `orc_warrior` | 11500 | brigand, loup_dore | La couronne de paille de Bralok cache une couronne de métal fendue, minuscule. |
| Lumenor, colosse de cristal | Forêt de Cristal | (270, 190) | `demon_brute` | 14500 | golem_cristal, oeil_prisme | Lumenor gardait un éclat de cristal en forme de couronne fendue. |
| Ssyrath, reine-serpent | Jungle Sangvert | (24, 268) | `lizard_spearman` | 16500 | serpent_jungle, lezard_sauvage | Ssyrath portait une clochette bouchée à la cire noire, comme celle de l'idole. |
| Azhar, djinn des mirages | Oasis des Mirages | (176, 276) | `dark_mage` | 17500 | djinn, scorpion_mirage | La lampe d'Azhar était scellée de cire noire, frappée d'un cercle brisé. |
| Gorvak, golem-roi des forges | Monts de Fer | (272, 272) | `demon_brute` | 21000 | golem_fer, ogre_fer | Dans le cœur de fer de Gorvak, un sceau noir sert de rivet. |
| Skald, géant des vents | Hurlevents | (24, 340) | `orc_warrior` | 24000 | loup_vent, geant_roc | Le géant des vents portait un sceau noir cousu dans sa ceinture. |
| Vaelor le Déchu | Vallée des Ombres | (176, 344) | `king_specter` | 27000 | ombre_errante, chevalier_dechu | Vaelor le Déchu, en mourant : « Il m'a promis de me rendre mon nom… » |
| Hrafn, roi des pillards du fjord | Fjord des Baleines | (272, 340) | `wolf_brute` | 30000 | pillard_fjord, ours_glace | Le roi des pillards gardait un coffret vide frappé d'un cercle brisé. |
| Nérissa, reine des sirènes | Archipel des Sirènes | (70, 412) | `dark_mage` | 33000 | sirene, corsaire | Nérissa chantait dans une conque scellée de cire noire. |
| Séraphel, gardien des îles d'Aether | Îles flottantes d'Aether | (172, 414) | `king_specter` | 36000 | gardien_aether, golem_celeste | Le dernier gardien d'Aether désigne, avant de s'éteindre, l'île noire au sud-est. |
| Nyrathos, rejeton de Nyx | Terres Corrompues | (272, 412) | `demon_brute` | 40000 | horreur, cultiste_nyx | Le rejeton de Nyx naît d'un sceau noir planté dans la terre comme une graine. |
| Durgrim, roi des mines | Mines de Mithral | (24, 484) | `orc_warrior` | 44000 | mineur_maudit, golem_mithral | Le roi sous la montagne tenait un sceau noir dans son poing de pierre. |
| Pyrrhos, cœur de magma | Cavernes de Lave | (176, 488) | `demon_brute` | 48000 | elementaire_magma, salamandre_geante | Pyrrhos portait un sceau noir incrusté dans son cœur de magma. |
| L'Oracle enfoui | Temple Enfoui | (272, 484) | `king_specter` | 52000 | gardien_temple, pretre_enfoui | L'Oracle enfoui murmure : « Le Sans-Nom m'a demandé l'avenir. Je le lui ai donné. » |

### Chambres de donjon à lore (✅)

- **Abysses — la salle des échos muets** — région `temple` (262, 490) — Des bouches de pierre ouvertes sur les murs, toutes muettes. Au sol : « Ici, on ne parle pas. On écoute. »
- **Abysses — la galerie des noms** — région `temple` (256, 482) — Des centaines de noms gravés, tous effacés au couteau sauf un : celui d'un prêtre d'Aether, Orvann l'Ancien.
- **Abysses — la porte des trois voix** — région `temple` (250, 474) — Une porte sans poignée. Trois cavités dans la pierre : un soleil, un croissant de lune, un cercle brisé.
- **Abysses — le sanctuaire du silence** — région `temple` (244, 466) — Une salle ronde où même ton souffle ne fait plus de bruit. Au centre, une silhouette de pierre se tourne vers toi.
- **Ruines — le parvis suspendu** — région `aether` (124, 378) — Un parvis de marbre qui tangue doucement. Des statues brisées montrent toutes la même direction : le cœur des ruines.
- **Ruines — la bibliothèque renversée** — région `aether` (130, 384) — Des étagères au plafond, des livres qui flottent. Un seul est ouvert : « La Couronne d'Aube ne fut pas brisée. Elle fut partagée. »
- **Ruines — l'horloge d'Aether** — région `aether` (136, 390) — Une horloge à quatre aiguilles, arrêtée. Sous le cadran : « Remets le temps dans l'ordre de la Création. »
- **Ruines — la salle du trône vide** — région `aether` (142, 396) — Un trône de lumière, vide. Une couronne fendue est posée dessus, translucide. Un gardien d'Aether s'éveille à ton approche.

### Compagnons de monstres et alphas (ajouts Godot P12)

Cinq alphas (Gorrak, Mère Grisebrume, Chef Taupe-Fer, Grand Cerf Cendré, Roi des Récifs) ont été ajoutés pendant la construction Godot : leurs noms et rôles sont de **PROPOSITION** non encore validée en lore ; leurs répliques d'appel/de meute sont ✍️ à écrire.

## 6. Animaux du village

| PNG | Animal | Variantes | Taille (px) | Où | Utilité pour les dialogues |
|---|---|---:|---|---|---|
| `godot/data/brumeval_v4/vie/animal_poule.png` | poule | 3 | 16×16 | Brumeval (poulailler / places) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |
| `godot/data/brumeval_v4/vie/animal_mouton.png` | mouton | 3 | 24×16 | Brumeval (enclos / pâtures) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |
| `godot/data/brumeval_v4/vie/animal_cheval.png` | cheval | 2 | 28×20 | Brumeval (écurie (lien avec les montures)) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |
| `godot/data/brumeval_v4/vie/animal_canard.png` | canard | 2 | 14×10 | Brumeval (étang, fontaine) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |
| `godot/data/brumeval_v4/vie/animal_oiseau.png` | oiseau | 3 | 8×8 | Brumeval (ciel du village) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |
| `godot/data/brumeval_v4/vie/animal_chat.png` | chat | 4 | 16×12 | Brumeval (ruelles, auberge) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |
| `godot/data/brumeval_v4/vie/animal_chien.png` | chien | 3 | 20×14 | Brumeval (ruelles, gardes) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |
| `godot/data/brumeval_v4/vie/animal_renard.png` | renard | 3 | 22×14 | Brumeval (lisière de la forêt) | Ambiance : remarque d'un PNJ, quête de dressage (Oraz), nom d'animal à inventer 🟡 |

## 7. Équipements et apparence (`assets/items/`)

Ces PNG sont des **calques** superposés pour composer un personnage (système LPC). Les fichiers `@f` sont les variantes féminines. Pour les dialogues : ils fournissent les mots pour décrire une tenue (« cape en lambeaux », « heaume cornu ») et les noms d'armes citables.

**Corps et visage** (26)

| PNG | Dimensions | Poids | Note |
|---|---|---|---|
| `assets/items/body.png` | 1024×362 | 90 Ko |  |
| `assets/items/body@f.png` | 1024×328 | 87 Ko | variante féminine ;  |
| `assets/items/brows_thick.png` | 1024×6 | 0 Ko |  |
| `assets/items/brows_thin.png` | 1024×5 | 0 Ko |  |
| `assets/items/ears_elven.png` | 1024×30 | 1 Ko |  |
| `assets/items/ears_long.png` | 1024×81 | 5 Ko |  |
| `assets/items/ears_medium.png` | 1024×63 | 3 Ko |  |
| `assets/items/hd_hf1.png` | 1024×154 | 11 Ko |  |
| `assets/items/hd_hf2.png` | 1024×140 | 11 Ko |  |
| `assets/items/hd_hf3.png` | 1024×154 | 12 Ko |  |
| `assets/items/hd_hm1.png` | 1024×154 | 12 Ko |  |
| `assets/items/hd_hm2.png` | 1024×161 | 12 Ko |  |
| `assets/items/hd_hm3.png` | 1024×161 | 13 Ko |  |
| `assets/items/hd_hm4.png` | 1024×154 | 13 Ko |  |
| `assets/items/hd_liz_f.png` | 1024×140 | 12 Ko |  |
| `assets/items/hd_liz_m.png` | 1024×140 | 12 Ko |  |
| `assets/items/hd_orc_f.png` | 1024×177 | 15 Ko |  |
| `assets/items/hd_orc_m.png` | 1024×154 | 17 Ko |  |
| `assets/items/head_human.png` | 1024×154 | 12 Ko |  |
| `assets/items/horns_back.png` | 1024×80 | 5 Ko |  |
| `assets/items/horns_curled.png` | 1024×105 | 9 Ko |  |
| `assets/items/nose_big.png` | 1024×12 | 1 Ko |  |
| `assets/items/nose_button.png` | 1024×6 | 0 Ko |  |
| `assets/items/nose_straight.png` | 1024×6 | 1 Ko |  |
| `assets/items/tail_lizard.png` | 1024×80 | 7 Ko |  |
| `assets/items/wings_bat.png` | 1024×1032 | 98 Ko |  |

**Cheveux** (18)

| PNG | Dimensions | Poids | Note |
|---|---|---|---|
| `assets/items/hair_afro.png` | 1024×239 | 17 Ko |  |
| `assets/items/hair_bangs.png` | 1024×195 | 17 Ko |  |
| `assets/items/hair_bangslong.png` | 1024×192 | 17 Ko |  |
| `assets/items/hair_bob.png` | 1024×208 | 24 Ko |  |
| `assets/items/hair_braid.png` | 1024×266 | 19 Ko |  |
| `assets/items/hair_bunches.png` | 1024×288 | 22 Ko |  |
| `assets/items/hair_buzzcut.png` | 1024×129 | 8 Ko |  |
| `assets/items/hair_curly_long.png` | 1024×322 | 33 Ko |  |
| `assets/items/hair_curtains.png` | 1024×176 | 14 Ko |  |
| `assets/items/hair_long.png` | 1024×224 | 21 Ko |  |
| `assets/items/hair_loose.png` | 1024×233 | 22 Ko |  |
| `assets/items/hair_messy.png` | 1024×211 | 23 Ko |  |
| `assets/items/hair_pixie.png` | 1024×180 | 17 Ko |  |
| `assets/items/hair_plain.png` | 1024×168 | 13 Ko |  |
| `assets/items/hair_ponytail.png` | 1024×246 | 17 Ko |  |
| `assets/items/hair_princess.png` | 1024×309 | 30 Ko |  |
| `assets/items/hair_spiked.png` | 1024×176 | 16 Ko |  |
| `assets/items/hair_wavy.png` | 1024×323 | 32 Ko |  |

**Barbes et moustache** (6)

| PNG | Dimensions | Poids | Note |
|---|---|---|---|
| `assets/items/beard.png` | 1024×21 | 1 Ko |  |
| `assets/items/beard_stubble.png` | 1024×32 | 1 Ko |  |
| `assets/items/beard_trim.png` | 1024×15 | 1 Ko |  |
| `assets/items/beard_winter.png` | 1024×75 | 9 Ko |  |
| `assets/items/beard_winter@f.png` | 1024×75 | 9 Ko | variante féminine ;  |
| `assets/items/mustache.png` | 1024×10 | 1 Ko |  |

**Casques et couvre-chefs** (10)

| PNG | Dimensions | Poids | Note |
|---|---|---|---|
| `assets/items/bandana.png` | 1024×119 | 7 Ko |  |
| `assets/items/helm_armet.png` | 1024×202 | 17 Ko |  |
| `assets/items/helm_barbuta.png` | 1024×196 | 20 Ko |  |
| `assets/items/helm_barbuta@f.png` | 1024×196 | 20 Ko | variante féminine ;  |
| `assets/items/helm_greathelm.png` | 1024×224 | 19 Ko |  |
| `assets/items/helm_greathelm@f.png` | 1024×224 | 19 Ko | variante féminine ;  |
| `assets/items/helm_horned.png` | 1024×261 | 28 Ko |  |
| `assets/items/helm_kettle.png` | 1024×220 | 23 Ko |  |
| `assets/items/hood.png` | 1024×268 | 41 Ko |  |
| `assets/items/wizard_hat.png` | 1024×245 | 12 Ko |  |

**Vêtements et armures** (43)

| PNG | Dimensions | Poids | Note |
|---|---|---|---|
| `assets/items/arms_plate.png` | 1024×91 | 17 Ko |  |
| `assets/items/arms_plate@f.png` | 1024×89 | 18 Ko | variante féminine ;  |
| `assets/items/belt.png` | 1024×24 | 3 Ko |  |
| `assets/items/belt@f.png` | 1024×105 | 5 Ko | variante féminine ;  |
| `assets/items/boots.png` | 1024×122 | 29 Ko |  |
| `assets/items/boots@f.png` | 1024×117 | 25 Ko | variante féminine ;  |
| `assets/items/bracers.png` | 1024×74 | 8 Ko |  |
| `assets/items/bracers@f.png` | 1024×56 | 7 Ko | variante féminine ;  |
| `assets/items/cape.png` | 1024×167 | 18 Ko |  |
| `assets/items/cape_tattered.png` | 1024×166 | 25 Ko |  |
| `assets/items/chainmail.png` | 1024×159 | 52 Ko |  |
| `assets/items/chainmail@f.png` | 1024×160 | 50 Ko | variante féminine ;  |
| `assets/items/feet_plate.png` | 1024×78 | 13 Ko |  |
| `assets/items/feet_plate@f.png` | 1024×75 | 12 Ko | variante féminine ;  |
| `assets/items/gloves.png` | 1024×140 | 19 Ko |  |
| `assets/items/gloves@f.png` | 1024×140 | 18 Ko | variante féminine ;  |
| `assets/items/leather.png` | 1024×108 | 23 Ko |  |
| `assets/items/leather@f.png` | 1024×105 | 24 Ko | variante féminine ;  |
| `assets/items/legion.png` | 1024×109 | 17 Ko |  |
| `assets/items/legion@f.png` | 1024×95 | 17 Ko | variante féminine ;  |
| `assets/items/legs_plate.png` | 1024×65 | 14 Ko |  |
| `assets/items/legs_plate@f.png` | 1024×149 | 16 Ko | variante féminine ;  |
| `assets/items/necklace.png` | 1024×51 | 5 Ko |  |
| `assets/items/necklace@f.png` | 1024×51 | 5 Ko | variante féminine ;  |
| `assets/items/pants.png` | 1024×113 | 24 Ko |  |
| `assets/items/pants@f.png` | 1024×94 | 21 Ko | variante féminine ;  |
| `assets/items/pauldrons.png` | 1024×42 | 5 Ko |  |
| `assets/items/pauldrons@f.png` | 1024×40 | 5 Ko | variante féminine ;  |
| `assets/items/plate.png` | 1024×113 | 23 Ko |  |
| `assets/items/plate@f.png` | 1024×110 | 26 Ko | variante féminine ;  |
| `assets/items/robe.png` | 1024×126 | 28 Ko |  |
| `assets/items/robe@f.png` | 1024×82 | 15 Ko | variante féminine ;  |
| `assets/items/scarf.png` | 1024×95 | 9 Ko |  |
| `assets/items/shirt.png` | 1024×146 | 43 Ko |  |
| `assets/items/shirt@f.png` | 1024×151 | 46 Ko | variante féminine ;  |
| `assets/items/shoes.png` | 1024×103 | 21 Ko |  |
| `assets/items/shoes@f.png` | 1024×89 | 19 Ko | variante féminine ;  |
| `assets/items/shorts.png` | 1024×92 | 20 Ko |  |
| `assets/items/shorts@f.png` | 1024×67 | 16 Ko | variante féminine ;  |
| `assets/items/shortsleeve.png` | 1024×118 | 34 Ko |  |
| `assets/items/shortsleeve@f.png` | 1024×116 | 34 Ko | variante féminine ;  |
| `assets/items/skirt.png` | 1024×72 | 13 Ko |  |
| `assets/items/skirt@f.png` | 1024×70 | 12 Ko | variante féminine ;  |

**Boucliers** (7)

| PNG | Dimensions | Poids | Note |
|---|---|---|---|
| `assets/items/shield_crusader.png` | 1024×149 | 13 Ko |  |
| `assets/items/shield_crusader@f.png` | 1024×149 | 13 Ko | variante féminine ;  |
| `assets/items/shield_round.png` | 1024×56 | 7 Ko |  |
| `assets/items/shield_round_silver.png` | 1024×56 | 7 Ko |  |
| `assets/items/shield_scutum.png` | 1024×129 | 6 Ko |  |
| `assets/items/shield_scutum@f.png` | 1024×129 | 7 Ko | variante féminine ;  |
| `assets/items/shield_spartan.png` | 1024×127 | 11 Ko |  |

**Armes et projectiles** (37)

| PNG | Dimensions | Poids | Note |
|---|---|---|---|
| `assets/items/w_arming.png` | 1024×194 | 21 Ko | épée d'armes |
| `assets/items/w_arming_copper.png` | 1024×194 | 22 Ko |  |
| `assets/items/w_arming_gold.png` | 1024×194 | 22 Ko |  |
| `assets/items/w_arrow.png` | 1024×11 | 1 Ko | flèche |
| `assets/items/w_bow.png` | 1024×118 | 9 Ko | arc |
| `assets/items/w_bow_great.png` | 1024×158 | 13 Ko |  |
| `assets/items/w_bow_recurve.png` | 1024×128 | 12 Ko |  |
| `assets/items/w_bow_recurve_bronze.png` | 1024×128 | 12 Ko |  |
| `assets/items/w_crystal.png` | 1024×11 | 2 Ko | cristal |
| `assets/items/w_dagger.png` | 1024×20 | 4 Ko | dague |
| `assets/items/w_dagger_serpent.png` | 1024×20 | 4 Ko |  |
| `assets/items/w_dagger_twilight.png` | 1024×20 | 4 Ko |  |
| `assets/items/w_dragonspear.png` | 1024×319 | 21 Ko | lance-dragon |
| `assets/items/w_glow_blue.png` | 1024×106 | 10 Ko | lueur bleue |
| `assets/items/w_glow_red.png` | 1024×106 | 11 Ko | lueur rouge |
| `assets/items/w_halberd.png` | 1024×247 | 14 Ko | hallebarde |
| `assets/items/w_katana.png` | 1024×101 | 4 Ko | katana |
| `assets/items/w_katana_abyss.png` | 1024×101 | 4 Ko |  |
| `assets/items/w_katana_thunder.png` | 1024×101 | 4 Ko |  |
| `assets/items/w_longspear.png` | 1024×262 | 12 Ko | pique |
| `assets/items/w_longspear_brass.png` | 1024×262 | 12 Ko |  |
| `assets/items/w_longsword.png` | 1024×219 | 27 Ko | épée longue |
| `assets/items/w_longsword_alt.png` | 1024×59 | 6 Ko |  |
| `assets/items/w_mace.png` | 1024×44 | 5 Ko | masse |
| `assets/items/w_rapier.png` | 1024×110 | 10 Ko | rapière |
| `assets/items/w_saber.png` | 1024×62 | 5 Ko | sabre |
| `assets/items/w_scimitar.png` | 1024×62 | 7 Ko | cimeterre |
| `assets/items/w_scythe.png` | 1024×70 | 11 Ko | faux |
| `assets/items/w_scythe_king.png` | 1024×70 | 11 Ko |  |
| `assets/items/w_scythe_mist.png` | 1024×70 | 11 Ko |  |
| `assets/items/w_spear.png` | 1024×130 | 5 Ko | lance |
| `assets/items/w_spear_storm.png` | 1024×130 | 5 Ko |  |
| `assets/items/w_staff.png` | 1024×66 | 8 Ko | bâton |
| `assets/items/w_trident.png` | 1024×377 | 26 Ko | trident |
| `assets/items/w_wand.png` | 1024×17 | 1 Ko | baguette |
| `assets/items/w_wand@f.png` | 1024×19 | 1 Ko | variante féminine ; baguette |
| `assets/items/w_waraxe.png` | 1024×136 | 11 Ko | hache de guerre |

## 8. Décors, terrains et accessoires (`assets/env/`)

Les PNG de décor n'ont pas de dialogue propre, mais chaque lieu est une **source de répliques** (« va voir Borin à la forge », « rendez-vous à la fontaine »). La colonne *Props* donne les identifiants de décor de jeu3d qui utilisent le PNG (donc où ils se retrouvent dans le monde).

| PNG | Dimensions | Contenu et lieux | Props jeu3d |
|---|---|---|---|
| `assets/env/anvils.png` | 128×64 | Enclumes — forges. | `anvil` |
| `assets/env/barrel.png` | 160×64 | Tonneaux. | `barrel`, `barrel2` |
| `assets/env/campfire.png` | 128×64 | Feux de camp. | `campfire`, `lore_fire` |
| `assets/env/chest.png` | 128×96 | Coffres et caches. | `chest`, `stash`, `cache` |
| `assets/env/cliff_summer.png` | 512×448 | Falaises. | — |
| `assets/env/crate.png` | 96×128 | Caisses. | `crate`, `crates` |
| `assets/env/fence.png` | 128×256 | Barrières. | — |
| `assets/env/forge.png` | 512×256 | Forge. | — |
| `assets/env/fountain.png` | 64×96 | Fontaine — place de Brumeval (lieu de rendez-vous des habitants). | `fountain` |
| `assets/env/house_a.png` | 256×224 | Maison type A — villages. | `house_a` |
| `assets/env/house_b.png` | 192×192 | Maison type B — villages. | `house_b` |
| `assets/env/house_c.png` | 160×160 | Maison type C — villages. | `house_c` |
| `assets/env/lamp.png` | 64×96 | Lampadaires. | `lamp`, `lore_lamp` |
| `assets/env/plants_summer.png` | 512×160 | Buissons, fougères, herbes hautes. | `bush0`, `bush1`, `bush2`, `bush3`, `bush4`, `bush5`, `conifer`, `fern`, `bigfern`, `tallgrass1` |
| `assets/env/rocks.png` | 192×384 | Rochers, autels, cercles arcaniques, minerai de fer. | `rockbig`, `rockmed`, `rocktall`, `rockflat`, `rocksm`, `pebble`, `rockgrey`, `rockgreybig`, `arcane_circle`, `sanctuary` |
| `assets/env/sot_bridges.png` | 192×224 | Ponts. | — |
| `assets/env/sot_castle_outside.png` | 544×352 | Remparts — Citadelle de Malvorak. | — |
| `assets/env/sot_cement.png` | 96×192 | Dallage. | — |
| `assets/env/sot_chests.png` | 64×96 | Coffres variés. | — |
| `assets/env/sot_dirt_night.png` | 96×192 | Terre de nuit. | — |
| `assets/env/sot_dungeon.png` | 416×256 | Intérieurs de donjon. | — |
| `assets/env/sot_evilchurch.png` | 236×177 | Église maudite. | — |
| `assets/env/sot_grass_night.png` | 96×192 | Herbe de nuit. | — |
| `assets/env/sot_gravestones.png` | 160×96 | Tombes — Cimetière oublié. | `grave1`, `grave2`, `grave3`, `tomb`, `lore_grave` |
| `assets/env/sot_lava.png` | 96×192 | Lave — Cratère de Cendrefeu, Cavernes de Lave. | — |
| `assets/env/sot_lavarock.png` | 96×192 | Roches de lave. | — |
| `assets/env/sot_mountains.png` | 416×288 | Montagnes. | — |
| `assets/env/sot_mushrooms.png` | 32×32 | Champignons — Marais. | `mushroom` |
| `assets/env/sot_sand.png` | 96×192 | Sable — Désert d'Arkhan. | — |
| `assets/env/sot_shrine.png` | 224×512 | Sanctuaire — Temple Enfoui. | — |
| `assets/env/sot_signpost.png` | 160×64 | Panneaux de signalisation. | — |
| `assets/env/sot_tent.png` | 128×160 | Tentes — Camp gobelin, Camp d'Arkhan. | `tent` |
| `assets/env/sot_town_buildings.png` | 543×128 | Bâtiments de ville. | — |
| `assets/env/sot_treetop.png` | 192×224 | Cimes d'arbres. | — |
| `assets/env/sot_trunk.png` | 192×96 | Troncs. | — |
| `assets/env/sot_water_anim.png` | 96×192 | Eau animée. | — |
| `assets/env/sot_waterfall.png` | 96×160 | Cascade (cascade de la forêt). | — |
| `assets/env/sot_well.png` | 256×256 | Puits. | — |
| `assets/env/sot_whitheredtree1.png` | 76×92 | Arbre mort. | `witheredtree`, `lore_dead` |
| `assets/env/splash.png` | 384×32 | Écran d'accueil. | — |
| `assets/env/terrain_summer.png` | 512×832 | Tuiles de sol d'été (herbe, terre, eau) — tous les biomes non neigeux. | — |
| `assets/env/terrain_winter.png` | 512×832 | Tuiles de sol d'hiver — Pics de Givrenuit. | `zz_winter` |
| `assets/env/trees_summer.png` | 512×576 | Arbres (chênes, sombres, pins) — forêts. | `oak1`, `oak2`, `oak3`, `oak6`, `oak8`, `oak9`, `dark13`, `dark14`, `dark15`, `pine17` |
| `assets/env/wildflowers_summer.png` | 144×160 | Fleurs sauvages. | `flower0`, `flower1`, `flower2`, `flower3`, `flower4`, `flower5` |

PNG « gen/ » référencés par jeu3d mais **absents du dépôt** (générés à l'exécution) : `gen/bones.png`, `gen/brazier.png`, `gen/cactus.png`, `gen/crystal.png`, `gen/crystaltree.png`, `gen/darkgate.png`, `gen/haystack.png`, `gen/icespike.png`, `gen/ironore.png`, `gen/mangrove.png`, `gen/obsidian.png`, `gen/palm.png`, `gen/pillar.png`, `gen/snowpine.png`, `gen/wheat.png`, `gen/wreck.png`.

## 9. Effets de sorts et interface

### Effets (`assets/fx/`)

| PNG | Dimensions | Ce que c'est | Utilité pour les dialogues |
|---|---|---|---|
| `assets/fx/bomb_explosion.png` | 512×256 | Explosion | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/effects01.png` | 320×320 | Planche d'effets divers | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/firelion_down.png` | 512×512 | Lion de feu (sort de Feu, 4 directions) | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/firelion_left.png` | 512×512 | Lion de feu (sort de Feu, 4 directions) | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/firelion_right.png` | 512×512 | Lion de feu (sort de Feu, 4 directions) | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/firelion_up.png` | 512×512 | Lion de feu (sort de Feu, 4 directions) | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/flash.png` | 160×160 | Éclair lumineux | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/iceshield.png` | 512×512 | Bouclier de glace | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/icetacle.png` | 512×512 | Tentacule de glace | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/lightning1.png` | 60×198 | Éclair | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/lightningclaw.png` | 512×512 | Griffe de foudre | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/quake.png` | 1536×128 | Séisme | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/rock_spikes.png` | 640×256 | Pointes de roche | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/snakebite_down.png` | 512×512 | Morsure de serpent | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/tornado.png` | 512×512 | Tornade | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/torrentacle.png` | 512×512 | Tentacule d'eau | Les maîtres/mages le décrivent (leçons, conseils de sorts) |
| `assets/fx/turtleshell_front.png` | 512×512 | Carapace de tortue (défense) | Les maîtres/mages le décrivent (leçons, conseils de sorts) |

### Interface (`assets/ui/`) et icônes

| PNG | Dimensions | Ce que c'est |
|---|---|---|
| `assets/ui/icons.png` | 512×224 | Planche d'icônes d'objets (armes, armures, consommables) |
| `assets/ui/spell_firelion.png` | 32×32 | Icône de sort « firelion » |
| `assets/ui/spell_icetacle.png` | 32×32 | Icône de sort « icetacle » |
| `assets/ui/spell_lightning.png` | 32×32 | Icône de sort « lightning » |
| `assets/ui/spell_shield.png` | 32×32 | Icône de sort « shield » |
| `assets/ui/spell_snakebite.png` | 32×32 | Icône de sort « snakebite » |
| `assets/ui/spell_watertacle.png` | 32×32 | Icône de sort « watertacle » |
| `icons/icon-180.png` | 180×180 | Icône d'application (PWA) |
| `icons/icon-192.png` | 192×192 | Icône d'application (PWA) |
| `icons/icon-32.png` | 32×32 | Icône d'application (PWA) |
| `icons/icon-512.png` | 512×512 | Icône d'application (PWA) |
| `icons/maskable-512.png` | 512×512 | Icône d'application (PWA) |
| `godot_web/index.apple-touch-icon.png` | 180×180 | Vignette/icône de la build web Godot |
| `godot_web/index.icon.png` | 128×128 | Vignette/icône de la build web Godot |
| `godot_web/index.png` | 800×600 | Vignette/icône de la build web Godot |

## 10. Textures cuites des modèles 3D (Godot)

Ces PNG sont extraits des modèles `.glb` (bâtiments, sol, décors, objets). Ils n'ont pas de lore individuel, mais ils définissent **les lieux du monde** que les dialogues peuvent nommer.

| Dossier | PNG | Lieu / contenu |
|---|---:|---|
| `godot/data/brumeval_v4` | 46 | Village de Brumeval : bâtiments, toits, terrain, instances, évolution |
| `godot/data/brumeval_v4/monde` | 20 | Monde autour du village : décors, objets, sol |
| `godot/data/regions` | 14 | Kits communs de décor partagés par les régions |
| `godot/data/regions/aether` | 1 | Îles flottantes d'Aether : sol et objets |
| `godot/data/regions/archipel` | 4 | Archipel des Sirènes : sol et objets |
| `godot/data/regions/citadelle` | 1 | Citadelle de Malvorak : sol et objets |
| `godot/data/regions/corrompues` | 1 | Terres Corrompues : sol et objets |
| `godot/data/regions/cote` | 5 | Côte des Épaves : sol et objets |
| `godot/data/regions/cristal` | 1 | Forêt de Cristal : sol et objets |
| `godot/data/regions/desert` | 1 | Désert d'Arkhan : sol et objets |
| `godot/data/regions/fjord` | 4 | Fjord des Baleines : sol et objets |
| `godot/data/regions/hurlevents` | 4 | Hurlevents : sol et objets |
| `godot/data/regions/jungle` | 1 | Jungle Sangvert : sol et objets |
| `godot/data/regions/lave` | 1 | Cavernes de Lave : sol et objets |
| `godot/data/regions/marais` | 5 | Marais de Grisebrume : sol et objets |
| `godot/data/regions/mines` | 1 | Mines de Mithral : sol et objets |
| `godot/data/regions/monts` | 4 | Monts de Fer : sol et objets |
| `godot/data/regions/neige` | 5 | Pics de Givrenuit : sol et objets |
| `godot/data/regions/oasis` | 1 | Oasis des Mirages : sol et objets |
| `godot/data/regions/ombres` | 1 | Vallée des Ombres : sol et objets |
| `godot/data/regions/plaines` | 4 | Plaines d'Or : sol et objets |
| `godot/data/regions/temple` | 1 | Temple Enfoui : sol et objets |
| `godot/data/regions/volcan` | 4 | Cratère de Cendrefeu : sol et objets |

## 11. Spécificités à prendre en compte pour les dialogues (ajouts)

Éléments du jeu qui doivent influencer l'écriture. Tout ce qui est marqué 🟡 est une proposition à valider.

### 11.1 Heures, météo, saisons

- ✅ Le village a un cycle jour/nuit et les habitants suivent un emploi du temps (voir leurs fiches) : un PNJ peut être endormi, au travail ou assis à l'auberge. 🟡 Prévoir 2 variantes de réplique par PNJ : jour et soir.
- ✅ Météo par région (proposée dans Godot) : une réplique peut réagir à la pluie, au brouillard, à la tempête en mer.
- ✅ Marais de Grisebrume : marée de 8 minutes ; l'île n'apparaît qu'à marée basse, la nuit. Gobo le passeur et Mère Odile peuvent en parler. 🟡

### 11.2 Systèmes qui déclenchent du texte

- **Primes et bandes criminelles** (Godot P4/P5) : 5 bandes ; chefs de prime : Aldous le Sergent Déchu, Rashid au Crochet, **Garrik Bras-d'Enclume** (Bande du Scorie Noir), Capitaine Morue-Noire, Hrolf Coupe-Givre. Rowan, chasseur de primes (Brumeval) et les chefs de refuge peuvent en parler. Textes de primes : 🟡 PROPOSITION.
- **Routes nommées** : Grande Route Royale, Route des Caravanes d'Arkhan, Voie des Métaux, Voie du Sel, Souterrains. Les caravaniers (Nadir, Kharim, Zaïra) peuvent les citer.
- **Armes cachées (7) et reliques (7)** : leurs textes sont 🟡 PROPOSITION ; Séraphine (reliques), Althéa (collectionneuse) et Sareth/Eshara (archéologues d'Aether) sont les PNJ naturels pour en parler.
- **Mines (3 niveaux)** : Brann (Mines de Mithral) et Varn (minerai) pour les alertes d'éboulement ; Durgrim est le boss des mines.
- **Océan** : Nyméa (port), Maelor (fjord), Vess (archipel), Neroth, Olyss. Zones sûres marines : Port-Baleine, Phare de la Vigie, Atoll des Navigateurs 🟡 (noms proposés, attachés aux ports existants — décision en attente).
- **Alphas de meute** : cris d'appel et réactions des chasseurs (Vaëlys, Sylwen, Oraz) ✍️ à écrire.

### 11.3 Règles de monde à respecter dans les textes

- Aucun PNJ ne justifie une mort sans signal préalable ; les zones sûres restent sûres (un PNJ peut y rassurer le joueur).
- Ne jamais inventer de lore validé : tout nom, événement ou personnage nouveau est marqué PROPOSITION et soumis au créateur.
- Le jeu reste solo : pas de répliques multijoueur ni PvP.
- Une option d'assistance doit exister pour chaque système : les PNJ peuvent proposer des conseils (« Aide »).

### 11.4 Incohérences relevées et leur traitement

- ✅ **Corrigé** — PNJ empilés sur la même case dans jeu3d : Oraz et Tarek (désert, 144,5 / 36,5) ; Rhovan, Iséria et Theryn (Plaines d'Or, 144,5 / 180,5). Godot les écarte désormais d'au moins 1,5 m à la pose (`RegionNode`), test `test_pnj_de_region_jamais_empiles` (échoue sans la correction, réussit avec). Les données brutes de jeu3d restent intactes.
- 🟡 **Pas encore placés dans Godot** — Eolan (barde) et Althéa (collectionneuse) partagent la case (49,5 / 60,5) à Brumeval dans jeu3d ; les PNJ « cahier » de la forêt ne sont pas encore posés dans Godot. La même règle d'écart devra s'appliquer à leur pose.
- ✅ **Pas une erreur** — « Bérick, marchand ambulant » et « Néria » apparaissent deux fois : ce sont deux états du même personnage (avant et après sa quête : Q005 pour Bérick, voyage pour Néria), un seul visible à la fois.
- ✅ **Pas une erreur** — Hugues, Gwenna et Frère Anselme sont des habitants du village présents dans Godot (voir plus haut), absents seulement de la liste des 96 PNJ de jeu3d.
- ✍️ **Reste à écrire (contenu, pas incohérence)** — la plupart des régions hors Brumeval n'ont que des noms et un « Bienvenue » générique ; les PNJ « cahier » (Thalwen, Griv, Oraz, Tarek, Sareth, Amon, Veyra, Kaelor, Eolan, Rhovan, Iséria, Theryn, Althéa, Varkos, Elyndra) ont une action et une biographie, mais pas de dialogue d'ouverture/de clôture.

## Annexe A — Index complet des PNG du jeu

Les 446 fichiers de jeu, un par ligne : chemin, dimensions, poids, catégorie. Le total est vérifié par le script (aucun PNG oublié).

| # | Chemin | Dimensions | Poids | Catégorie |
|---:|---|---|---|---|
| 1 | `assets/demo/goblin_rogue_slash.png` | 384×256 | 23 Ko | Feuilles de personnages animées (assets/demo) |
| 2 | `assets/demo/goblin_rogue_walk.png` | 576×256 | 31 Ko | Feuilles de personnages animées (assets/demo) |
| 3 | `assets/demo/hero_idle.png` | 128×256 | 9 Ko | Feuilles de personnages animées (assets/demo) |
| 4 | `assets/demo/hero_slash.png` | 384×256 | 21 Ko | Feuilles de personnages animées (assets/demo) |
| 5 | `assets/demo/hero_walk.png` | 576×256 | 29 Ko | Feuilles de personnages animées (assets/demo) |
| 6 | `assets/demo/hero_walk_arme.png` | 576×256 | 29 Ko | Feuilles de personnages animées (assets/demo) |
| 7 | `assets/demo/npc_alchemist_walk.png` | 576×256 | 27 Ko | Feuilles de personnages animées (assets/demo) |
| 8 | `assets/demo/npc_archmage_walk.png` | 576×256 | 33 Ko | Feuilles de personnages animées (assets/demo) |
| 9 | `assets/demo/npc_artisan_walk.png` | 576×256 | 29 Ko | Feuilles de personnages animées (assets/demo) |
| 10 | `assets/demo/npc_elder_walk.png` | 576×256 | 27 Ko | Feuilles de personnages animées (assets/demo) |
| 11 | `assets/demo/npc_guard_slash.png` | 512×256 | 24 Ko | Feuilles de personnages animées (assets/demo) |
| 12 | `assets/demo/npc_guard_walk.png` | 576×256 | 31 Ko | Feuilles de personnages animées (assets/demo) |
| 13 | `assets/demo/npc_m_arc_walk.png` | 1152×512 | 49 Ko | Feuilles de personnages animées (assets/demo) |
| 14 | `assets/demo/npc_m_bouclier_slash.png` | 384×256 | 22 Ko | Feuilles de personnages animées (assets/demo) |
| 15 | `assets/demo/npc_m_bouclier_walk.png` | 576×256 | 30 Ko | Feuilles de personnages animées (assets/demo) |
| 16 | `assets/demo/npc_m_epee_slash.png` | 768×512 | 34 Ko | Feuilles de personnages animées (assets/demo) |
| 17 | `assets/demo/npc_m_epee_walk.png` | 576×256 | 29 Ko | Feuilles de personnages animées (assets/demo) |
| 18 | `assets/demo/npc_m_lance_slash.png` | 1536×768 | 57 Ko | Feuilles de personnages animées (assets/demo) |
| 19 | `assets/demo/npc_m_lance_walk.png` | 1152×512 | 49 Ko | Feuilles de personnages animées (assets/demo) |
| 20 | `assets/demo/npc_mage_walk.png` | 576×256 | 28 Ko | Feuilles de personnages animées (assets/demo) |
| 21 | `assets/demo/npc_merchant_walk.png` | 576×256 | 27 Ko | Feuilles de personnages animées (assets/demo) |
| 22 | `assets/demo/npc_relic_walk.png` | 576×256 | 27 Ko | Feuilles de personnages animées (assets/demo) |
| 23 | `assets/demo/npc_runemaster_walk.png` | 576×256 | 28 Ko | Feuilles de personnages animées (assets/demo) |
| 24 | `assets/demo/npc_smith_walk.png` | 576×256 | 29 Ko | Feuilles de personnages animées (assets/demo) |
| 25 | `assets/demo/orc_warrior_slash.png` | 1152×768 | 51 Ko | Feuilles de personnages animées (assets/demo) |
| 26 | `assets/demo/orc_warrior_walk.png` | 576×256 | 33 Ko | Feuilles de personnages animées (assets/demo) |
| 27 | `assets/demo/skeleton_archer_walk.png` | 1152×512 | 47 Ko | Feuilles de personnages animées (assets/demo) |
| 28 | `assets/demo/wolf_brute_slash.png` | 1152×768 | 47 Ko | Feuilles de personnages animées (assets/demo) |
| 29 | `assets/demo/wolf_brute_walk.png` | 576×256 | 32 Ko | Feuilles de personnages animées (assets/demo) |
| 30 | `assets/env/anvils.png` | 128×64 | 2 Ko | Décors & terrains (assets/env) |
| 31 | `assets/env/barrel.png` | 160×64 | 5 Ko | Décors & terrains (assets/env) |
| 32 | `assets/env/campfire.png` | 128×64 | 3 Ko | Décors & terrains (assets/env) |
| 33 | `assets/env/chest.png` | 128×96 | 4 Ko | Décors & terrains (assets/env) |
| 34 | `assets/env/cliff_summer.png` | 512×448 | 72 Ko | Décors & terrains (assets/env) |
| 35 | `assets/env/crate.png` | 96×128 | 6 Ko | Décors & terrains (assets/env) |
| 36 | `assets/env/fence.png` | 128×256 | 2 Ko | Décors & terrains (assets/env) |
| 37 | `assets/env/forge.png` | 512×256 | 20 Ko | Décors & terrains (assets/env) |
| 38 | `assets/env/fountain.png` | 64×96 | 3 Ko | Décors & terrains (assets/env) |
| 39 | `assets/env/house_a.png` | 256×224 | 8 Ko | Décors & terrains (assets/env) |
| 40 | `assets/env/house_b.png` | 192×192 | 5 Ko | Décors & terrains (assets/env) |
| 41 | `assets/env/house_c.png` | 160×160 | 3 Ko | Décors & terrains (assets/env) |
| 42 | `assets/env/lamp.png` | 64×96 | 1 Ko | Décors & terrains (assets/env) |
| 43 | `assets/env/plants_summer.png` | 512×160 | 26 Ko | Décors & terrains (assets/env) |
| 44 | `assets/env/rocks.png` | 192×384 | 29 Ko | Décors & terrains (assets/env) |
| 45 | `assets/env/sot_bridges.png` | 192×224 | 3 Ko | Décors & terrains (assets/env) |
| 46 | `assets/env/sot_castle_outside.png` | 544×352 | 10 Ko | Décors & terrains (assets/env) |
| 47 | `assets/env/sot_cement.png` | 96×192 | 1 Ko | Décors & terrains (assets/env) |
| 48 | `assets/env/sot_chests.png` | 64×96 | 1 Ko | Décors & terrains (assets/env) |
| 49 | `assets/env/sot_dirt_night.png` | 96×192 | 3 Ko | Décors & terrains (assets/env) |
| 50 | `assets/env/sot_dungeon.png` | 416×256 | 5 Ko | Décors & terrains (assets/env) |
| 51 | `assets/env/sot_evilchurch.png` | 236×177 | 20 Ko | Décors & terrains (assets/env) |
| 52 | `assets/env/sot_grass_night.png` | 96×192 | 2 Ko | Décors & terrains (assets/env) |
| 53 | `assets/env/sot_gravestones.png` | 160×96 | 2 Ko | Décors & terrains (assets/env) |
| 54 | `assets/env/sot_lava.png` | 96×192 | 3 Ko | Décors & terrains (assets/env) |
| 55 | `assets/env/sot_lavarock.png` | 96×192 | 3 Ko | Décors & terrains (assets/env) |
| 56 | `assets/env/sot_mountains.png` | 416×288 | 12 Ko | Décors & terrains (assets/env) |
| 57 | `assets/env/sot_mushrooms.png` | 32×32 | 0 Ko | Décors & terrains (assets/env) |
| 58 | `assets/env/sot_sand.png` | 96×192 | 3 Ko | Décors & terrains (assets/env) |
| 59 | `assets/env/sot_shrine.png` | 224×512 | 7 Ko | Décors & terrains (assets/env) |
| 60 | `assets/env/sot_signpost.png` | 160×64 | 1 Ko | Décors & terrains (assets/env) |
| 61 | `assets/env/sot_tent.png` | 128×160 | 3 Ko | Décors & terrains (assets/env) |
| 62 | `assets/env/sot_town_buildings.png` | 543×128 | 13 Ko | Décors & terrains (assets/env) |
| 63 | `assets/env/sot_treetop.png` | 192×224 | 4 Ko | Décors & terrains (assets/env) |
| 64 | `assets/env/sot_trunk.png` | 192×96 | 1 Ko | Décors & terrains (assets/env) |
| 65 | `assets/env/sot_water_anim.png` | 96×192 | 2 Ko | Décors & terrains (assets/env) |
| 66 | `assets/env/sot_waterfall.png` | 96×160 | 1 Ko | Décors & terrains (assets/env) |
| 67 | `assets/env/sot_well.png` | 256×256 | 3 Ko | Décors & terrains (assets/env) |
| 68 | `assets/env/sot_whitheredtree1.png` | 76×92 | 1 Ko | Décors & terrains (assets/env) |
| 69 | `assets/env/splash.png` | 384×32 | 1 Ko | Décors & terrains (assets/env) |
| 70 | `assets/env/terrain_summer.png` | 512×832 | 70 Ko | Décors & terrains (assets/env) |
| 71 | `assets/env/terrain_winter.png` | 512×832 | 69 Ko | Décors & terrains (assets/env) |
| 72 | `assets/env/trees_summer.png` | 512×576 | 45 Ko | Décors & terrains (assets/env) |
| 73 | `assets/env/wildflowers_summer.png` | 144×160 | 4 Ko | Décors & terrains (assets/env) |
| 74 | `assets/fx/bomb_explosion.png` | 512×256 | 92 Ko | Effets de sorts (assets/fx) |
| 75 | `assets/fx/effects01.png` | 320×320 | 2 Ko | Effets de sorts (assets/fx) |
| 76 | `assets/fx/firelion_down.png` | 512×512 | 9 Ko | Effets de sorts (assets/fx) |
| 77 | `assets/fx/firelion_left.png` | 512×512 | 9 Ko | Effets de sorts (assets/fx) |
| 78 | `assets/fx/firelion_right.png` | 512×512 | 9 Ko | Effets de sorts (assets/fx) |
| 79 | `assets/fx/firelion_up.png` | 512×512 | 8 Ko | Effets de sorts (assets/fx) |
| 80 | `assets/fx/flash.png` | 160×160 | 8 Ko | Effets de sorts (assets/fx) |
| 81 | `assets/fx/iceshield.png` | 512×512 | 11 Ko | Effets de sorts (assets/fx) |
| 82 | `assets/fx/icetacle.png` | 512×512 | 12 Ko | Effets de sorts (assets/fx) |
| 83 | `assets/fx/lightning1.png` | 60×198 | 6 Ko | Effets de sorts (assets/fx) |
| 84 | `assets/fx/lightningclaw.png` | 512×512 | 9 Ko | Effets de sorts (assets/fx) |
| 85 | `assets/fx/quake.png` | 1536×128 | 75 Ko | Effets de sorts (assets/fx) |
| 86 | `assets/fx/rock_spikes.png` | 640×256 | 4 Ko | Effets de sorts (assets/fx) |
| 87 | `assets/fx/snakebite_down.png` | 512×512 | 5 Ko | Effets de sorts (assets/fx) |
| 88 | `assets/fx/tornado.png` | 512×512 | 6 Ko | Effets de sorts (assets/fx) |
| 89 | `assets/fx/torrentacle.png` | 512×512 | 10 Ko | Effets de sorts (assets/fx) |
| 90 | `assets/fx/turtleshell_front.png` | 512×512 | 7 Ko | Effets de sorts (assets/fx) |
| 91 | `assets/items/arms_plate.png` | 1024×91 | 17 Ko | Équipements & apparence (assets/items) |
| 92 | `assets/items/arms_plate@f.png` | 1024×89 | 18 Ko | Équipements & apparence (assets/items) |
| 93 | `assets/items/bandana.png` | 1024×119 | 7 Ko | Équipements & apparence (assets/items) |
| 94 | `assets/items/beard.png` | 1024×21 | 1 Ko | Équipements & apparence (assets/items) |
| 95 | `assets/items/beard_stubble.png` | 1024×32 | 1 Ko | Équipements & apparence (assets/items) |
| 96 | `assets/items/beard_trim.png` | 1024×15 | 1 Ko | Équipements & apparence (assets/items) |
| 97 | `assets/items/beard_winter.png` | 1024×75 | 9 Ko | Équipements & apparence (assets/items) |
| 98 | `assets/items/beard_winter@f.png` | 1024×75 | 9 Ko | Équipements & apparence (assets/items) |
| 99 | `assets/items/belt.png` | 1024×24 | 3 Ko | Équipements & apparence (assets/items) |
| 100 | `assets/items/belt@f.png` | 1024×105 | 5 Ko | Équipements & apparence (assets/items) |
| 101 | `assets/items/body.png` | 1024×362 | 90 Ko | Équipements & apparence (assets/items) |
| 102 | `assets/items/body@f.png` | 1024×328 | 87 Ko | Équipements & apparence (assets/items) |
| 103 | `assets/items/boots.png` | 1024×122 | 29 Ko | Équipements & apparence (assets/items) |
| 104 | `assets/items/boots@f.png` | 1024×117 | 25 Ko | Équipements & apparence (assets/items) |
| 105 | `assets/items/bracers.png` | 1024×74 | 8 Ko | Équipements & apparence (assets/items) |
| 106 | `assets/items/bracers@f.png` | 1024×56 | 7 Ko | Équipements & apparence (assets/items) |
| 107 | `assets/items/brows_thick.png` | 1024×6 | 0 Ko | Équipements & apparence (assets/items) |
| 108 | `assets/items/brows_thin.png` | 1024×5 | 0 Ko | Équipements & apparence (assets/items) |
| 109 | `assets/items/cape.png` | 1024×167 | 18 Ko | Équipements & apparence (assets/items) |
| 110 | `assets/items/cape_tattered.png` | 1024×166 | 25 Ko | Équipements & apparence (assets/items) |
| 111 | `assets/items/chainmail.png` | 1024×159 | 52 Ko | Équipements & apparence (assets/items) |
| 112 | `assets/items/chainmail@f.png` | 1024×160 | 50 Ko | Équipements & apparence (assets/items) |
| 113 | `assets/items/ears_elven.png` | 1024×30 | 1 Ko | Équipements & apparence (assets/items) |
| 114 | `assets/items/ears_long.png` | 1024×81 | 5 Ko | Équipements & apparence (assets/items) |
| 115 | `assets/items/ears_medium.png` | 1024×63 | 3 Ko | Équipements & apparence (assets/items) |
| 116 | `assets/items/feet_plate.png` | 1024×78 | 13 Ko | Équipements & apparence (assets/items) |
| 117 | `assets/items/feet_plate@f.png` | 1024×75 | 12 Ko | Équipements & apparence (assets/items) |
| 118 | `assets/items/gloves.png` | 1024×140 | 19 Ko | Équipements & apparence (assets/items) |
| 119 | `assets/items/gloves@f.png` | 1024×140 | 18 Ko | Équipements & apparence (assets/items) |
| 120 | `assets/items/hair_afro.png` | 1024×239 | 17 Ko | Équipements & apparence (assets/items) |
| 121 | `assets/items/hair_bangs.png` | 1024×195 | 17 Ko | Équipements & apparence (assets/items) |
| 122 | `assets/items/hair_bangslong.png` | 1024×192 | 17 Ko | Équipements & apparence (assets/items) |
| 123 | `assets/items/hair_bob.png` | 1024×208 | 24 Ko | Équipements & apparence (assets/items) |
| 124 | `assets/items/hair_braid.png` | 1024×266 | 19 Ko | Équipements & apparence (assets/items) |
| 125 | `assets/items/hair_bunches.png` | 1024×288 | 22 Ko | Équipements & apparence (assets/items) |
| 126 | `assets/items/hair_buzzcut.png` | 1024×129 | 8 Ko | Équipements & apparence (assets/items) |
| 127 | `assets/items/hair_curly_long.png` | 1024×322 | 33 Ko | Équipements & apparence (assets/items) |
| 128 | `assets/items/hair_curtains.png` | 1024×176 | 14 Ko | Équipements & apparence (assets/items) |
| 129 | `assets/items/hair_long.png` | 1024×224 | 21 Ko | Équipements & apparence (assets/items) |
| 130 | `assets/items/hair_loose.png` | 1024×233 | 22 Ko | Équipements & apparence (assets/items) |
| 131 | `assets/items/hair_messy.png` | 1024×211 | 23 Ko | Équipements & apparence (assets/items) |
| 132 | `assets/items/hair_pixie.png` | 1024×180 | 17 Ko | Équipements & apparence (assets/items) |
| 133 | `assets/items/hair_plain.png` | 1024×168 | 13 Ko | Équipements & apparence (assets/items) |
| 134 | `assets/items/hair_ponytail.png` | 1024×246 | 17 Ko | Équipements & apparence (assets/items) |
| 135 | `assets/items/hair_princess.png` | 1024×309 | 30 Ko | Équipements & apparence (assets/items) |
| 136 | `assets/items/hair_spiked.png` | 1024×176 | 16 Ko | Équipements & apparence (assets/items) |
| 137 | `assets/items/hair_wavy.png` | 1024×323 | 32 Ko | Équipements & apparence (assets/items) |
| 138 | `assets/items/hd_hf1.png` | 1024×154 | 11 Ko | Équipements & apparence (assets/items) |
| 139 | `assets/items/hd_hf2.png` | 1024×140 | 11 Ko | Équipements & apparence (assets/items) |
| 140 | `assets/items/hd_hf3.png` | 1024×154 | 12 Ko | Équipements & apparence (assets/items) |
| 141 | `assets/items/hd_hm1.png` | 1024×154 | 12 Ko | Équipements & apparence (assets/items) |
| 142 | `assets/items/hd_hm2.png` | 1024×161 | 12 Ko | Équipements & apparence (assets/items) |
| 143 | `assets/items/hd_hm3.png` | 1024×161 | 13 Ko | Équipements & apparence (assets/items) |
| 144 | `assets/items/hd_hm4.png` | 1024×154 | 13 Ko | Équipements & apparence (assets/items) |
| 145 | `assets/items/hd_liz_f.png` | 1024×140 | 12 Ko | Équipements & apparence (assets/items) |
| 146 | `assets/items/hd_liz_m.png` | 1024×140 | 12 Ko | Équipements & apparence (assets/items) |
| 147 | `assets/items/hd_orc_f.png` | 1024×177 | 15 Ko | Équipements & apparence (assets/items) |
| 148 | `assets/items/hd_orc_m.png` | 1024×154 | 17 Ko | Équipements & apparence (assets/items) |
| 149 | `assets/items/head_human.png` | 1024×154 | 12 Ko | Équipements & apparence (assets/items) |
| 150 | `assets/items/helm_armet.png` | 1024×202 | 17 Ko | Équipements & apparence (assets/items) |
| 151 | `assets/items/helm_barbuta.png` | 1024×196 | 20 Ko | Équipements & apparence (assets/items) |
| 152 | `assets/items/helm_barbuta@f.png` | 1024×196 | 20 Ko | Équipements & apparence (assets/items) |
| 153 | `assets/items/helm_greathelm.png` | 1024×224 | 19 Ko | Équipements & apparence (assets/items) |
| 154 | `assets/items/helm_greathelm@f.png` | 1024×224 | 19 Ko | Équipements & apparence (assets/items) |
| 155 | `assets/items/helm_horned.png` | 1024×261 | 28 Ko | Équipements & apparence (assets/items) |
| 156 | `assets/items/helm_kettle.png` | 1024×220 | 23 Ko | Équipements & apparence (assets/items) |
| 157 | `assets/items/hood.png` | 1024×268 | 41 Ko | Équipements & apparence (assets/items) |
| 158 | `assets/items/horns_back.png` | 1024×80 | 5 Ko | Équipements & apparence (assets/items) |
| 159 | `assets/items/horns_curled.png` | 1024×105 | 9 Ko | Équipements & apparence (assets/items) |
| 160 | `assets/items/leather.png` | 1024×108 | 23 Ko | Équipements & apparence (assets/items) |
| 161 | `assets/items/leather@f.png` | 1024×105 | 24 Ko | Équipements & apparence (assets/items) |
| 162 | `assets/items/legion.png` | 1024×109 | 17 Ko | Équipements & apparence (assets/items) |
| 163 | `assets/items/legion@f.png` | 1024×95 | 17 Ko | Équipements & apparence (assets/items) |
| 164 | `assets/items/legs_plate.png` | 1024×65 | 14 Ko | Équipements & apparence (assets/items) |
| 165 | `assets/items/legs_plate@f.png` | 1024×149 | 16 Ko | Équipements & apparence (assets/items) |
| 166 | `assets/items/mustache.png` | 1024×10 | 1 Ko | Équipements & apparence (assets/items) |
| 167 | `assets/items/necklace.png` | 1024×51 | 5 Ko | Équipements & apparence (assets/items) |
| 168 | `assets/items/necklace@f.png` | 1024×51 | 5 Ko | Équipements & apparence (assets/items) |
| 169 | `assets/items/nose_big.png` | 1024×12 | 1 Ko | Équipements & apparence (assets/items) |
| 170 | `assets/items/nose_button.png` | 1024×6 | 0 Ko | Équipements & apparence (assets/items) |
| 171 | `assets/items/nose_straight.png` | 1024×6 | 1 Ko | Équipements & apparence (assets/items) |
| 172 | `assets/items/pants.png` | 1024×113 | 24 Ko | Équipements & apparence (assets/items) |
| 173 | `assets/items/pants@f.png` | 1024×94 | 21 Ko | Équipements & apparence (assets/items) |
| 174 | `assets/items/pauldrons.png` | 1024×42 | 5 Ko | Équipements & apparence (assets/items) |
| 175 | `assets/items/pauldrons@f.png` | 1024×40 | 5 Ko | Équipements & apparence (assets/items) |
| 176 | `assets/items/plate.png` | 1024×113 | 23 Ko | Équipements & apparence (assets/items) |
| 177 | `assets/items/plate@f.png` | 1024×110 | 26 Ko | Équipements & apparence (assets/items) |
| 178 | `assets/items/robe.png` | 1024×126 | 28 Ko | Équipements & apparence (assets/items) |
| 179 | `assets/items/robe@f.png` | 1024×82 | 15 Ko | Équipements & apparence (assets/items) |
| 180 | `assets/items/scarf.png` | 1024×95 | 9 Ko | Équipements & apparence (assets/items) |
| 181 | `assets/items/shield_crusader.png` | 1024×149 | 13 Ko | Équipements & apparence (assets/items) |
| 182 | `assets/items/shield_crusader@f.png` | 1024×149 | 13 Ko | Équipements & apparence (assets/items) |
| 183 | `assets/items/shield_round.png` | 1024×56 | 7 Ko | Équipements & apparence (assets/items) |
| 184 | `assets/items/shield_round_silver.png` | 1024×56 | 7 Ko | Équipements & apparence (assets/items) |
| 185 | `assets/items/shield_scutum.png` | 1024×129 | 6 Ko | Équipements & apparence (assets/items) |
| 186 | `assets/items/shield_scutum@f.png` | 1024×129 | 7 Ko | Équipements & apparence (assets/items) |
| 187 | `assets/items/shield_spartan.png` | 1024×127 | 11 Ko | Équipements & apparence (assets/items) |
| 188 | `assets/items/shirt.png` | 1024×146 | 43 Ko | Équipements & apparence (assets/items) |
| 189 | `assets/items/shirt@f.png` | 1024×151 | 46 Ko | Équipements & apparence (assets/items) |
| 190 | `assets/items/shoes.png` | 1024×103 | 21 Ko | Équipements & apparence (assets/items) |
| 191 | `assets/items/shoes@f.png` | 1024×89 | 19 Ko | Équipements & apparence (assets/items) |
| 192 | `assets/items/shorts.png` | 1024×92 | 20 Ko | Équipements & apparence (assets/items) |
| 193 | `assets/items/shorts@f.png` | 1024×67 | 16 Ko | Équipements & apparence (assets/items) |
| 194 | `assets/items/shortsleeve.png` | 1024×118 | 34 Ko | Équipements & apparence (assets/items) |
| 195 | `assets/items/shortsleeve@f.png` | 1024×116 | 34 Ko | Équipements & apparence (assets/items) |
| 196 | `assets/items/skirt.png` | 1024×72 | 13 Ko | Équipements & apparence (assets/items) |
| 197 | `assets/items/skirt@f.png` | 1024×70 | 12 Ko | Équipements & apparence (assets/items) |
| 198 | `assets/items/tail_lizard.png` | 1024×80 | 7 Ko | Équipements & apparence (assets/items) |
| 199 | `assets/items/w_arming.png` | 1024×194 | 21 Ko | Équipements & apparence (assets/items) |
| 200 | `assets/items/w_arming_copper.png` | 1024×194 | 22 Ko | Équipements & apparence (assets/items) |
| 201 | `assets/items/w_arming_gold.png` | 1024×194 | 22 Ko | Équipements & apparence (assets/items) |
| 202 | `assets/items/w_arrow.png` | 1024×11 | 1 Ko | Équipements & apparence (assets/items) |
| 203 | `assets/items/w_bow.png` | 1024×118 | 9 Ko | Équipements & apparence (assets/items) |
| 204 | `assets/items/w_bow_great.png` | 1024×158 | 13 Ko | Équipements & apparence (assets/items) |
| 205 | `assets/items/w_bow_recurve.png` | 1024×128 | 12 Ko | Équipements & apparence (assets/items) |
| 206 | `assets/items/w_bow_recurve_bronze.png` | 1024×128 | 12 Ko | Équipements & apparence (assets/items) |
| 207 | `assets/items/w_crystal.png` | 1024×11 | 2 Ko | Équipements & apparence (assets/items) |
| 208 | `assets/items/w_dagger.png` | 1024×20 | 4 Ko | Équipements & apparence (assets/items) |
| 209 | `assets/items/w_dagger_serpent.png` | 1024×20 | 4 Ko | Équipements & apparence (assets/items) |
| 210 | `assets/items/w_dagger_twilight.png` | 1024×20 | 4 Ko | Équipements & apparence (assets/items) |
| 211 | `assets/items/w_dragonspear.png` | 1024×319 | 21 Ko | Équipements & apparence (assets/items) |
| 212 | `assets/items/w_glow_blue.png` | 1024×106 | 10 Ko | Équipements & apparence (assets/items) |
| 213 | `assets/items/w_glow_red.png` | 1024×106 | 11 Ko | Équipements & apparence (assets/items) |
| 214 | `assets/items/w_halberd.png` | 1024×247 | 14 Ko | Équipements & apparence (assets/items) |
| 215 | `assets/items/w_katana.png` | 1024×101 | 4 Ko | Équipements & apparence (assets/items) |
| 216 | `assets/items/w_katana_abyss.png` | 1024×101 | 4 Ko | Équipements & apparence (assets/items) |
| 217 | `assets/items/w_katana_thunder.png` | 1024×101 | 4 Ko | Équipements & apparence (assets/items) |
| 218 | `assets/items/w_longspear.png` | 1024×262 | 12 Ko | Équipements & apparence (assets/items) |
| 219 | `assets/items/w_longspear_brass.png` | 1024×262 | 12 Ko | Équipements & apparence (assets/items) |
| 220 | `assets/items/w_longsword.png` | 1024×219 | 27 Ko | Équipements & apparence (assets/items) |
| 221 | `assets/items/w_longsword_alt.png` | 1024×59 | 6 Ko | Équipements & apparence (assets/items) |
| 222 | `assets/items/w_mace.png` | 1024×44 | 5 Ko | Équipements & apparence (assets/items) |
| 223 | `assets/items/w_rapier.png` | 1024×110 | 10 Ko | Équipements & apparence (assets/items) |
| 224 | `assets/items/w_saber.png` | 1024×62 | 5 Ko | Équipements & apparence (assets/items) |
| 225 | `assets/items/w_scimitar.png` | 1024×62 | 7 Ko | Équipements & apparence (assets/items) |
| 226 | `assets/items/w_scythe.png` | 1024×70 | 11 Ko | Équipements & apparence (assets/items) |
| 227 | `assets/items/w_scythe_king.png` | 1024×70 | 11 Ko | Équipements & apparence (assets/items) |
| 228 | `assets/items/w_scythe_mist.png` | 1024×70 | 11 Ko | Équipements & apparence (assets/items) |
| 229 | `assets/items/w_spear.png` | 1024×130 | 5 Ko | Équipements & apparence (assets/items) |
| 230 | `assets/items/w_spear_storm.png` | 1024×130 | 5 Ko | Équipements & apparence (assets/items) |
| 231 | `assets/items/w_staff.png` | 1024×66 | 8 Ko | Équipements & apparence (assets/items) |
| 232 | `assets/items/w_trident.png` | 1024×377 | 26 Ko | Équipements & apparence (assets/items) |
| 233 | `assets/items/w_wand.png` | 1024×17 | 1 Ko | Équipements & apparence (assets/items) |
| 234 | `assets/items/w_wand@f.png` | 1024×19 | 1 Ko | Équipements & apparence (assets/items) |
| 235 | `assets/items/w_waraxe.png` | 1024×136 | 11 Ko | Équipements & apparence (assets/items) |
| 236 | `assets/items/wings_bat.png` | 1024×1032 | 98 Ko | Équipements & apparence (assets/items) |
| 237 | `assets/items/wizard_hat.png` | 1024×245 | 12 Ko | Équipements & apparence (assets/items) |
| 238 | `assets/looks/dark_mage.png` | 1024×199 | 49 Ko | Looks de personnages composés (assets/looks) |
| 239 | `assets/looks/demon_brute.png` | 1024×198 | 48 Ko | Looks de personnages composés (assets/looks) |
| 240 | `assets/looks/goblin_rogue.png` | 1024×185 | 50 Ko | Looks de personnages composés (assets/looks) |
| 241 | `assets/looks/king_specter.png` | 1024×194 | 56 Ko | Looks de personnages composés (assets/looks) |
| 242 | `assets/looks/lizard_spearman.png` | 1024×198 | 40 Ko | Looks de personnages composés (assets/looks) |
| 243 | `assets/looks/npc_alchemist.png` | 1024×50 | 14 Ko | Looks de personnages composés (assets/looks) |
| 244 | `assets/looks/npc_archmage.png` | 1024×172 | 36 Ko | Looks de personnages composés (assets/looks) |
| 245 | `assets/looks/npc_artisan.png` | 1024×50 | 16 Ko | Looks de personnages composés (assets/looks) |
| 246 | `assets/looks/npc_elder.png` | 1024×49 | 15 Ko | Looks de personnages composés (assets/looks) |
| 247 | `assets/looks/npc_guard.png` | 1024×220 | 38 Ko | Looks de personnages composés (assets/looks) |
| 248 | `assets/looks/npc_m_arc.png` | 1024×227 | 59 Ko | Looks de personnages composés (assets/looks) |
| 249 | `assets/looks/npc_m_bouclier.png` | 1024×155 | 32 Ko | Looks de personnages composés (assets/looks) |
| 250 | `assets/looks/npc_m_dagues.png` | 1024×99 | 28 Ko | Looks de personnages composés (assets/looks) |
| 251 | `assets/looks/npc_m_epee.png` | 1024×156 | 36 Ko | Looks de personnages composés (assets/looks) |
| 252 | `assets/looks/npc_m_faux.png` | 1024×158 | 46 Ko | Looks de personnages composés (assets/looks) |
| 253 | `assets/looks/npc_m_katana.png` | 1024×178 | 33 Ko | Looks de personnages composés (assets/looks) |
| 254 | `assets/looks/npc_m_lance.png` | 1024×372 | 50 Ko | Looks de personnages composés (assets/looks) |
| 255 | `assets/looks/npc_mage.png` | 1024×115 | 15 Ko | Looks de personnages composés (assets/looks) |
| 256 | `assets/looks/npc_merchant.png` | 1024×50 | 14 Ko | Looks de personnages composés (assets/looks) |
| 257 | `assets/looks/npc_relic.png` | 1024×49 | 14 Ko | Looks de personnages composés (assets/looks) |
| 258 | `assets/looks/npc_runemaster.png` | 1024×115 | 15 Ko | Looks de personnages composés (assets/looks) |
| 259 | `assets/looks/npc_smith.png` | 1024×49 | 14 Ko | Looks de personnages composés (assets/looks) |
| 260 | `assets/looks/orc_chief.png` | 1024×391 | 74 Ko | Looks de personnages composés (assets/looks) |
| 261 | `assets/looks/orc_warrior.png` | 1024×198 | 44 Ko | Looks de personnages composés (assets/looks) |
| 262 | `assets/looks/skeleton_archer.png` | 1024×221 | 52 Ko | Looks de personnages composés (assets/looks) |
| 263 | `assets/looks/wolf_brute.png` | 1024×144 | 37 Ko | Looks de personnages composés (assets/looks) |
| 264 | `assets/mon/bat.png` | 96×128 | 1 Ko | Petits monstres animés (assets/mon) |
| 265 | `assets/mon/bat_death.png` | 160×128 | 3 Ko | Petits monstres animés (assets/mon) |
| 266 | `assets/mon/bee.png` | 96×128 | 1 Ko | Petits monstres animés (assets/mon) |
| 267 | `assets/mon/bee_death.png` | 160×128 | 3 Ko | Petits monstres animés (assets/mon) |
| 268 | `assets/mon/eyeball.png` | 96×152 | 2 Ko | Petits monstres animés (assets/mon) |
| 269 | `assets/mon/slime.png` | 96×128 | 2 Ko | Petits monstres animés (assets/mon) |
| 270 | `assets/mon/slime_death.png` | 160×128 | 3 Ko | Petits monstres animés (assets/mon) |
| 271 | `assets/mon/small_worm.png` | 96×128 | 1 Ko | Petits monstres animés (assets/mon) |
| 272 | `assets/mon/snake.png` | 96×128 | 1 Ko | Petits monstres animés (assets/mon) |
| 273 | `assets/mon/snake_death.png` | 160×128 | 3 Ko | Petits monstres animés (assets/mon) |
| 274 | `assets/ui/icons.png` | 512×224 | 39 Ko | Interface (assets/ui) |
| 275 | `assets/ui/spell_firelion.png` | 32×32 | 0 Ko | Interface (assets/ui) |
| 276 | `assets/ui/spell_icetacle.png` | 32×32 | 1 Ko | Interface (assets/ui) |
| 277 | `assets/ui/spell_lightning.png` | 32×32 | 0 Ko | Interface (assets/ui) |
| 278 | `assets/ui/spell_shield.png` | 32×32 | 0 Ko | Interface (assets/ui) |
| 279 | `assets/ui/spell_snakebite.png` | 32×32 | 0 Ko | Interface (assets/ui) |
| 280 | `assets/ui/spell_watertacle.png` | 32×32 | 0 Ko | Interface (assets/ui) |
| 281 | `godot/addons/gut/gui/arrow.png` | 20×20 | 0 Ko | Outil de test GUT (hors jeu) |
| 282 | `godot/addons/gut/gui/play.png` | 20×20 | 0 Ko | Outil de test GUT (hors jeu) |
| 283 | `godot/addons/gut/icon.png` | 16×16 | 0 Ko | Outil de test GUT (hors jeu) |
| 284 | `godot/addons/gut/images/green.png` | 20×20 | 0 Ko | Outil de test GUT (hors jeu) |
| 285 | `godot/addons/gut/images/red.png` | 20×20 | 0 Ko | Outil de test GUT (hors jeu) |
| 286 | `godot/addons/gut/images/yellow.png` | 20×20 | 0 Ko | Outil de test GUT (hors jeu) |
| 287 | `godot/data/brumeval_v4/brumeval_v4_evolution_0.png` | 128×128 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 288 | `godot/data/brumeval_v4/brumeval_v4_evolution_1.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 289 | `godot/data/brumeval_v4/brumeval_v4_evolution_2.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 290 | `godot/data/brumeval_v4/brumeval_v4_instances_0.png` | 128×128 | 12 Ko | Textures cuites des modèles 3D (godot/data) |
| 291 | `godot/data/brumeval_v4/brumeval_v4_instances_1.png` | 256×256 | 72 Ko | Textures cuites des modèles 3D (godot/data) |
| 292 | `godot/data/brumeval_v4/brumeval_v4_instances_10.png` | 64×64 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 293 | `godot/data/brumeval_v4/brumeval_v4_instances_11.png` | 64×64 | 5 Ko | Textures cuites des modèles 3D (godot/data) |
| 294 | `godot/data/brumeval_v4/brumeval_v4_instances_2.png` | 256×256 | 71 Ko | Textures cuites des modèles 3D (godot/data) |
| 295 | `godot/data/brumeval_v4/brumeval_v4_instances_3.png` | 64×64 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 296 | `godot/data/brumeval_v4/brumeval_v4_instances_4.png` | 256×256 | 68 Ko | Textures cuites des modèles 3D (godot/data) |
| 297 | `godot/data/brumeval_v4/brumeval_v4_instances_5.png` | 128×128 | 34 Ko | Textures cuites des modèles 3D (godot/data) |
| 298 | `godot/data/brumeval_v4/brumeval_v4_instances_6.png` | 256×256 | 73 Ko | Textures cuites des modèles 3D (godot/data) |
| 299 | `godot/data/brumeval_v4/brumeval_v4_instances_7.png` | 256×256 | 76 Ko | Textures cuites des modèles 3D (godot/data) |
| 300 | `godot/data/brumeval_v4/brumeval_v4_instances_8.png` | 128×128 | 19 Ko | Textures cuites des modèles 3D (godot/data) |
| 301 | `godot/data/brumeval_v4/brumeval_v4_instances_9.png` | 64×64 | 6 Ko | Textures cuites des modèles 3D (godot/data) |
| 302 | `godot/data/brumeval_v4/brumeval_v4_terrain_0.png` | 256×256 | 69 Ko | Textures cuites des modèles 3D (godot/data) |
| 303 | `godot/data/brumeval_v4/brumeval_v4_toits_0.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 304 | `godot/data/brumeval_v4/brumeval_v4_toits_1.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 305 | `godot/data/brumeval_v4/brumeval_v4_toits_2.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 306 | `godot/data/brumeval_v4/brumeval_v4_toits_3.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 307 | `godot/data/brumeval_v4/brumeval_v4_toits_4.png` | 128×128 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 308 | `godot/data/brumeval_v4/brumeval_v4_toits_5.png` | 128×128 | 32 Ko | Textures cuites des modèles 3D (godot/data) |
| 309 | `godot/data/brumeval_v4/brumeval_v4_village_0.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 310 | `godot/data/brumeval_v4/brumeval_v4_village_1.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 311 | `godot/data/brumeval_v4/brumeval_v4_village_10.png` | 512×512 | 129 Ko | Textures cuites des modèles 3D (godot/data) |
| 312 | `godot/data/brumeval_v4/brumeval_v4_village_11.png` | 512×512 | 157 Ko | Textures cuites des modèles 3D (godot/data) |
| 313 | `godot/data/brumeval_v4/brumeval_v4_village_12.png` | 512×512 | 140 Ko | Textures cuites des modèles 3D (godot/data) |
| 314 | `godot/data/brumeval_v4/brumeval_v4_village_13.png` | 512×512 | 144 Ko | Textures cuites des modèles 3D (godot/data) |
| 315 | `godot/data/brumeval_v4/brumeval_v4_village_14.png` | 512×512 | 139 Ko | Textures cuites des modèles 3D (godot/data) |
| 316 | `godot/data/brumeval_v4/brumeval_v4_village_15.png` | 512×512 | 135 Ko | Textures cuites des modèles 3D (godot/data) |
| 317 | `godot/data/brumeval_v4/brumeval_v4_village_16.png` | 48×16 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 318 | `godot/data/brumeval_v4/brumeval_v4_village_17.png` | 72×16 | 1 Ko | Textures cuites des modèles 3D (godot/data) |
| 319 | `godot/data/brumeval_v4/brumeval_v4_village_18.png` | 56×20 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 320 | `godot/data/brumeval_v4/brumeval_v4_village_19.png` | 28×10 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 321 | `godot/data/brumeval_v4/brumeval_v4_village_2.png` | 256×256 | 5 Ko | Textures cuites des modèles 3D (godot/data) |
| 322 | `godot/data/brumeval_v4/brumeval_v4_village_20.png` | 24×8 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 323 | `godot/data/brumeval_v4/brumeval_v4_village_21.png` | 64×12 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 324 | `godot/data/brumeval_v4/brumeval_v4_village_22.png` | 60×14 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 325 | `godot/data/brumeval_v4/brumeval_v4_village_23.png` | 66×14 | 1 Ko | Textures cuites des modèles 3D (godot/data) |
| 326 | `godot/data/brumeval_v4/brumeval_v4_village_3.png` | 256×256 | 62 Ko | Textures cuites des modèles 3D (godot/data) |
| 327 | `godot/data/brumeval_v4/brumeval_v4_village_4.png` | 64×64 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 328 | `godot/data/brumeval_v4/brumeval_v4_village_5.png` | 64×64 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 329 | `godot/data/brumeval_v4/brumeval_v4_village_6.png` | 64×64 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 330 | `godot/data/brumeval_v4/brumeval_v4_village_7.png` | 512×512 | 152 Ko | Textures cuites des modèles 3D (godot/data) |
| 331 | `godot/data/brumeval_v4/brumeval_v4_village_8.png` | 512×512 | 140 Ko | Textures cuites des modèles 3D (godot/data) |
| 332 | `godot/data/brumeval_v4/brumeval_v4_village_9.png` | 512×512 | 144 Ko | Textures cuites des modèles 3D (godot/data) |
| 333 | `godot/data/brumeval_v4/monde/monde_decors_0.png` | 64×64 | 6 Ko | Textures cuites des modèles 3D (godot/data) |
| 334 | `godot/data/brumeval_v4/monde/monde_decors_1.png` | 128×128 | 12 Ko | Textures cuites des modèles 3D (godot/data) |
| 335 | `godot/data/brumeval_v4/monde/monde_decors_10.png` | 256×256 | 66 Ko | Textures cuites des modèles 3D (godot/data) |
| 336 | `godot/data/brumeval_v4/monde/monde_decors_11.png` | 64×64 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 337 | `godot/data/brumeval_v4/monde/monde_decors_12.png` | 128×128 | 12 Ko | Textures cuites des modèles 3D (godot/data) |
| 338 | `godot/data/brumeval_v4/monde/monde_decors_2.png` | 256×256 | 72 Ko | Textures cuites des modèles 3D (godot/data) |
| 339 | `godot/data/brumeval_v4/monde/monde_decors_3.png` | 256×256 | 68 Ko | Textures cuites des modèles 3D (godot/data) |
| 340 | `godot/data/brumeval_v4/monde/monde_decors_4.png` | 128×128 | 34 Ko | Textures cuites des modèles 3D (godot/data) |
| 341 | `godot/data/brumeval_v4/monde/monde_decors_5.png` | 256×256 | 67 Ko | Textures cuites des modèles 3D (godot/data) |
| 342 | `godot/data/brumeval_v4/monde/monde_decors_6.png` | 64×64 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 343 | `godot/data/brumeval_v4/monde/monde_decors_7.png` | 256×256 | 73 Ko | Textures cuites des modèles 3D (godot/data) |
| 344 | `godot/data/brumeval_v4/monde/monde_decors_8.png` | 128×128 | 19 Ko | Textures cuites des modèles 3D (godot/data) |
| 345 | `godot/data/brumeval_v4/monde/monde_decors_9.png` | 256×256 | 76 Ko | Textures cuites des modèles 3D (godot/data) |
| 346 | `godot/data/brumeval_v4/monde/monde_objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 347 | `godot/data/brumeval_v4/monde/monde_objets_1.png` | 256×256 | 73 Ko | Textures cuites des modèles 3D (godot/data) |
| 348 | `godot/data/brumeval_v4/monde/monde_objets_2.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 349 | `godot/data/brumeval_v4/monde/monde_objets_3.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 350 | `godot/data/brumeval_v4/monde/monde_objets_4.png` | 128×128 | 32 Ko | Textures cuites des modèles 3D (godot/data) |
| 351 | `godot/data/brumeval_v4/monde/monde_objets_5.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 352 | `godot/data/brumeval_v4/monde/monde_objets_6.png` | 128×128 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 353 | `godot/data/brumeval_v4/vie/animal_canard.png` | 28×10 | 0 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 354 | `godot/data/brumeval_v4/vie/animal_chat.png` | 64×12 | 0 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 355 | `godot/data/brumeval_v4/vie/animal_cheval.png` | 56×20 | 0 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 356 | `godot/data/brumeval_v4/vie/animal_chien.png` | 60×14 | 0 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 357 | `godot/data/brumeval_v4/vie/animal_mouton.png` | 72×16 | 1 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 358 | `godot/data/brumeval_v4/vie/animal_oiseau.png` | 24×8 | 0 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 359 | `godot/data/brumeval_v4/vie/animal_poule.png` | 48×16 | 0 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 360 | `godot/data/brumeval_v4/vie/animal_renard.png` | 66×14 | 1 Ko | Animaux du village (godot/data/brumeval_v4/vie) |
| 361 | `godot/data/brumeval_v4/vie/npc_alchemist_walk.png` | 576×512 | 53 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 362 | `godot/data/brumeval_v4/vie/npc_archmage_walk.png` | 576×512 | 67 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 363 | `godot/data/brumeval_v4/vie/npc_artisan_walk.png` | 576×512 | 58 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 364 | `godot/data/brumeval_v4/vie/npc_elder_walk.png` | 576×512 | 54 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 365 | `godot/data/brumeval_v4/vie/npc_guard_slash.png` | 512×512 | 50 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 366 | `godot/data/brumeval_v4/vie/npc_guard_walk.png` | 576×512 | 63 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 367 | `godot/data/brumeval_v4/vie/npc_m_arc_walk.png` | 1152×512 | 33 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 368 | `godot/data/brumeval_v4/vie/npc_m_epee_slash.png` | 768×512 | 23 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 369 | `godot/data/brumeval_v4/vie/npc_m_epee_walk.png` | 576×512 | 59 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 370 | `godot/data/brumeval_v4/vie/npc_mage_walk.png` | 576×512 | 55 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 371 | `godot/data/brumeval_v4/vie/npc_merchant_walk.png` | 576×512 | 53 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 372 | `godot/data/brumeval_v4/vie/npc_relic_walk.png` | 576×512 | 54 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 373 | `godot/data/brumeval_v4/vie/npc_runemaster_walk.png` | 576×512 | 57 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 374 | `godot/data/brumeval_v4/vie/npc_smith_walk.png` | 576×512 | 58 Ko | Feuilles de PNJ du village (godot/data/brumeval_v4/vie) |
| 375 | `godot/data/regions/aether/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 376 | `godot/data/regions/archipel/objets_0.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 377 | `godot/data/regions/archipel/objets_1.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 378 | `godot/data/regions/archipel/objets_2.png` | 128×128 | 32 Ko | Textures cuites des modèles 3D (godot/data) |
| 379 | `godot/data/regions/archipel/objets_3.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 380 | `godot/data/regions/citadelle/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 381 | `godot/data/regions/corrompues/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 382 | `godot/data/regions/cote/objets_0.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 383 | `godot/data/regions/cote/objets_1.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 384 | `godot/data/regions/cote/objets_2.png` | 128×128 | 32 Ko | Textures cuites des modèles 3D (godot/data) |
| 385 | `godot/data/regions/cote/objets_3.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 386 | `godot/data/regions/cote/objets_4.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 387 | `godot/data/regions/cristal/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 388 | `godot/data/regions/desert/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 389 | `godot/data/regions/fjord/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 390 | `godot/data/regions/fjord/objets_1.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 391 | `godot/data/regions/fjord/objets_2.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 392 | `godot/data/regions/fjord/objets_3.png` | 128×128 | 32 Ko | Textures cuites des modèles 3D (godot/data) |
| 393 | `godot/data/regions/hurlevents/objets_0.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 394 | `godot/data/regions/hurlevents/objets_1.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 395 | `godot/data/regions/hurlevents/objets_2.png` | 128×128 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 396 | `godot/data/regions/hurlevents/objets_3.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 397 | `godot/data/regions/jungle/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 398 | `godot/data/regions/kits_0.png` | 64×64 | 6 Ko | Textures cuites des modèles 3D (godot/data) |
| 399 | `godot/data/regions/kits_1.png` | 128×128 | 12 Ko | Textures cuites des modèles 3D (godot/data) |
| 400 | `godot/data/regions/kits_10.png` | 128×128 | 12 Ko | Textures cuites des modèles 3D (godot/data) |
| 401 | `godot/data/regions/kits_11.png` | 256×256 | 66 Ko | Textures cuites des modèles 3D (godot/data) |
| 402 | `godot/data/regions/kits_12.png` | 64×64 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 403 | `godot/data/regions/kits_13.png` | 64×64 | 5 Ko | Textures cuites des modèles 3D (godot/data) |
| 404 | `godot/data/regions/kits_2.png` | 256×256 | 68 Ko | Textures cuites des modèles 3D (godot/data) |
| 405 | `godot/data/regions/kits_3.png` | 256×256 | 72 Ko | Textures cuites des modèles 3D (godot/data) |
| 406 | `godot/data/regions/kits_4.png` | 256×256 | 67 Ko | Textures cuites des modèles 3D (godot/data) |
| 407 | `godot/data/regions/kits_5.png` | 128×128 | 34 Ko | Textures cuites des modèles 3D (godot/data) |
| 408 | `godot/data/regions/kits_6.png` | 64×64 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 409 | `godot/data/regions/kits_7.png` | 128×128 | 19 Ko | Textures cuites des modèles 3D (godot/data) |
| 410 | `godot/data/regions/kits_8.png` | 256×256 | 76 Ko | Textures cuites des modèles 3D (godot/data) |
| 411 | `godot/data/regions/kits_9.png` | 256×256 | 73 Ko | Textures cuites des modèles 3D (godot/data) |
| 412 | `godot/data/regions/lave/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 413 | `godot/data/regions/marais/objets_0.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 414 | `godot/data/regions/marais/objets_1.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 415 | `godot/data/regions/marais/objets_2.png` | 128×128 | 32 Ko | Textures cuites des modèles 3D (godot/data) |
| 416 | `godot/data/regions/marais/objets_3.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 417 | `godot/data/regions/marais/objets_4.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 418 | `godot/data/regions/mines/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 419 | `godot/data/regions/monts/objets_0.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 420 | `godot/data/regions/monts/objets_1.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 421 | `godot/data/regions/monts/objets_2.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 422 | `godot/data/regions/monts/objets_3.png` | 128×128 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 423 | `godot/data/regions/neige/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 424 | `godot/data/regions/neige/objets_1.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 425 | `godot/data/regions/neige/objets_2.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 426 | `godot/data/regions/neige/objets_3.png` | 128×128 | 32 Ko | Textures cuites des modèles 3D (godot/data) |
| 427 | `godot/data/regions/neige/objets_4.png` | 128×128 | 4 Ko | Textures cuites des modèles 3D (godot/data) |
| 428 | `godot/data/regions/oasis/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 429 | `godot/data/regions/ombres/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 430 | `godot/data/regions/plaines/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 431 | `godot/data/regions/plaines/objets_1.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 432 | `godot/data/regions/plaines/objets_2.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 433 | `godot/data/regions/plaines/objets_3.png` | 128×128 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 434 | `godot/data/regions/temple/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 435 | `godot/data/regions/volcan/objets_0.png` | 34×18 | 0 Ko | Textures cuites des modèles 3D (godot/data) |
| 436 | `godot/data/regions/volcan/objets_1.png` | 256×256 | 14 Ko | Textures cuites des modèles 3D (godot/data) |
| 437 | `godot/data/regions/volcan/objets_2.png` | 256×256 | 113 Ko | Textures cuites des modèles 3D (godot/data) |
| 438 | `godot/data/regions/volcan/objets_3.png` | 128×128 | 3 Ko | Textures cuites des modèles 3D (godot/data) |
| 439 | `godot_web/index.apple-touch-icon.png` | 180×180 | 12 Ko | Icônes d'application et vignette web |
| 440 | `godot_web/index.icon.png` | 128×128 | 6 Ko | Icônes d'application et vignette web |
| 441 | `godot_web/index.png` | 800×600 | 21 Ko | Icônes d'application et vignette web |
| 442 | `icons/icon-180.png` | 180×180 | 21 Ko | Icônes d'application et vignette web |
| 443 | `icons/icon-192.png` | 192×192 | 26 Ko | Icônes d'application et vignette web |
| 444 | `icons/icon-32.png` | 32×32 | 1 Ko | Icônes d'application et vignette web |
| 445 | `icons/icon-512.png` | 512×512 | 109 Ko | Icônes d'application et vignette web |
| 446 | `icons/maskable-512.png` | 512×512 | 103 Ko | Icônes d'application et vignette web |

## Annexe B — Captures de preuve (hors jeu)

281 PNG sous `echanges/rapports/**` : captures de tests et de rapports, sans usage de dialogue. Répartition par dossier :

| Dossier | PNG |
|---|---:|
| `echanges/rapports/GODOT/P1-01/captures` | 12 |
| `echanges/rapports/GODOT/P1-03/captures` | 3 |
| `echanges/rapports/GODOT/P1-04/captures` | 4 |
| `echanges/rapports/GODOT/P1-05/captures` | 1 |
| `echanges/rapports/GODOT/P1-06/captures` | 3 |
| `echanges/rapports/GODOT/P1-07/captures` | 3 |
| `echanges/rapports/GODOT/P1-08/captures` | 7 |
| `echanges/rapports/GODOT/P1-09/captures` | 6 |
| `echanges/rapports/GODOT/P1-10/captures` | 5 |
| `echanges/rapports/GODOT/P1-11/captures` | 2 |
| `echanges/rapports/GODOT/P1-12/captures` | 2 |
| `echanges/rapports/GODOT/P1-14/captures` | 46 |
| `echanges/rapports/GODOT/P10_MINES/captures` | 2 |
| `echanges/rapports/GODOT/P12_ALPHAS/captures` | 1 |
| `echanges/rapports/GODOT/P2-01/captures` | 12 |
| `echanges/rapports/GODOT/P2-02/captures` | 6 |
| `echanges/rapports/GODOT/P2-03/captures` | 4 |
| `echanges/rapports/GODOT/P2-04` | 7 |
| `echanges/rapports/GODOT/P2-05` | 7 |
| `echanges/rapports/GODOT/P2-06` | 5 |
| `echanges/rapports/GODOT/P2-07` | 2 |
| `echanges/rapports/GODOT/P2-08/captures` | 7 |
| `echanges/rapports/GODOT/P2_ARCHITECTURE/captures` | 5 |
| `echanges/rapports/GODOT/P3_ROUTES/captures` | 2 |
| `echanges/rapports/GODOT/P4_DANGERS_FACTIONS/captures` | 3 |
| `echanges/rapports/GODOT/P5_TRAQUES/captures` | 4 |
| `echanges/rapports/GODOT/P6_REGIONS_MARAIS/captures` | 7 |
| `echanges/rapports/GODOT/P7_COMBAT_MAGIES/captures` | 6 |
| `echanges/rapports/GODOT/PHASE_11_OCEAN/captures` | 2 |
| `echanges/rapports/GODOT/PHASE_1B/B-01` | 10 |
| `echanges/rapports/GODOT/PHASE_1B/B-02` | 8 |
| `echanges/rapports/GODOT/PHASE_1B/B-03` | 5 |
| `echanges/rapports/GODOT/PHASE_1B/B-04` | 7 |
| `echanges/rapports/GODOT/PHASE_1B/B-05` | 10 |
| `echanges/rapports/GODOT/PHASE_1B/B-06/captures` | 3 |
| `echanges/rapports/M-01_M-02/preuves/captures` | 6 |
| `echanges/rapports/M-03/preuves/captures` | 8 |
| `echanges/rapports/M-04/preuves/captures` | 8 |
| `echanges/rapports/M-04/preuves/web` | 18 |
| `echanges/rapports/M-05/preuves/captures` | 10 |
| `echanges/rapports/M-05/preuves/web` | 12 |

