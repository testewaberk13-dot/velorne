# Encyclopédie de production 3D des créatures de Vélorne

Version du 15/12/2026. **Statut : proposé, validé d'avance par le créateur (« tout ce que tu vas faire sera validé »).** Seul le premier loup (Loup des plaines) est fabriqué : voir `LOUP_TEST/BILAN.md`.

## Contenu

- **125 fiches individuelles** (une par monstre de `ennemis.json`), rangées par famille : `<FAMILLE>/<id>.md`. Les identifiants et les noms ne sont pas modifiés.
- **24 fiches de familles** : `<FAMILLE>/_FAMILLE.md` (modèle de base, squelette, anatomie, matières, budget, animations partagées).
- **4 fiches de dragons de combat** (Varkharys, Néragor, Tharz'ul, Dragon du seuil) et une fiche du dragon narratif **Ysgarath** (`DRAGON/ysgarath.md`).
- **24 boss** dans les 125 fiches, avec une section « présence et signature ».
- `palettes.csv` et `dimensions.csv` : toutes les couleurs et mesures en tableau.
- `STANDARD_PRODUCTION_3D.md` : la méthode de fabrication (sculpture, retopologie, cuisson, textures, rig, animation, LOD, export) et ce que Claude peut ou ne peut pas faire.
- `alphas/` : bibliothèque d'alphas de sculpture générée pour Vélorne.

## Règle de fidélité

Chaque fiche distingue la **source** (nom, élément, IA, statistiques, et les phrases tirées des arcs, citées dans la section « Sources ») de la **proposition artistique** (apparence, couleurs, mesures, anatomie). Aucun texte du jeu ne décrivait l'apparence des monstres : tout le visuel est proposé.

## Index

### [BETE_GEANTE](BETE_GEANTE/_FAMILLE.md) — Bêtes géantes du Nord (4)

[Hrafn, roi des pillards du fjord](BETE_GEANTE/boss_fjord.md) (boss), [Kragh l'Alpha blanc](BETE_GEANTE/boss_neige.md) (boss), [Gardien de Glaçâme](BETE_GEANTE/gardien_givre.md), [Ours des glaces](BETE_GEANTE/ours_glace.md)

### [BETE_LOUP](BETE_LOUP/_FAMILLE.md) — Loups et grands prédateurs (7)

[Chacal des dunes](BETE_LOUP/chacal.md), [Loup corrompu](BETE_LOUP/loup_corrompu.md), [Loup des plaines](BETE_LOUP/loup_dore.md), [Loup des neiges](BETE_LOUP/loup_neiges.md), [Loup des hurlevents](BETE_LOUP/loup_vent.md), [Panthère d'ombre](BETE_LOUP/panthere.md), [Loup-garou](BETE_LOUP/wolf_brute.md)

### [CHAUVE_SOURIS](CHAUVE_SOURIS/_FAMILLE.md) — Chauves-souris (5)

[Chauve-souris](CHAUVE_SOURIS/bat.md), [Braise vivante](CHAUVE_SOURIS/braise_vive.md), [Chauve-souris ardente](CHAUVE_SOURIS/chauve_ardente.md), [Chauve-souris de lave](CHAUVE_SOURIS/chauve_lave.md), [Chauve-souris de mithral](CHAUVE_SOURIS/chauve_mithral.md)

### [CRABE](CRABE/_FAMILLE.md) — Crabes (2)

[Crabe des épaves](CRABE/crabe_epave.md), [Crabe géant](CRABE/crabe_geant.md)

### [DEMON_BRUTE](DEMON_BRUTE/_FAMILLE.md) — Démons brutes (5)

[Nyrathos, rejeton de Nyx](DEMON_BRUTE/boss_corrompues.md) (boss), [Chevalier démon](DEMON_BRUTE/chevalier_demon.md), [Démon des ronces](DEMON_BRUTE/demon_brute.md), [Forgeron des sceaux](DEMON_BRUTE/forgeron_sceaux.md), [Horreur corrompue](DEMON_BRUTE/horreur.md)

### [DJINN](DJINN/_FAMILLE.md) — Djinns (2)

[Azhar, djinn des mirages](DJINN/boss_oasis.md) (boss), [Djinn des sables](DJINN/djinn.md)

### [DRAGON](DRAGON/_FAMILLE.md) — Dragons (4)

[Néragor, le Fléau des abysses](DRAGON/boss_neragor.md) (boss), [Tharz'ul, le Briseur des cieux](DRAGON/boss_tharzul.md) (boss), [Varkharys, le Dévoreur de soleils](DRAGON/boss_varkharys.md) (boss), [Dragon du seuil](DRAGON/dragon_seuil.md)

### [GOBELIN_BRIGAND](GOBELIN_BRIGAND/_FAMILLE.md) — Gobelins et brigands (5)

[Brigand des routes](GOBELIN_BRIGAND/brigand.md), [Corsaire des sirènes](GOBELIN_BRIGAND/corsaire.md), [Gobelin](GOBELIN_BRIGAND/goblin_rogue.md), [Pillard du désert](GOBELIN_BRIGAND/pillard.md), [Pillard du fjord](GOBELIN_BRIGAND/pillard_fjord.md)

### [GOLEM](GOLEM/_FAMILLE.md) — Golems et élémentaires (13)

[Lumenor, colosse de cristal](GOLEM/boss_cristal.md) (boss), [Pyrrhos, cœur de magma](GOLEM/boss_lave.md) (boss), [Gorvak, golem-roi des forges](GOLEM/boss_monts.md) (boss), [Ignaroth, gardien de braise](GOLEM/boss_volcan.md) (boss), [Écho de la fournaise](GOLEM/echo_magma.md), [Élémentaire de braise](GOLEM/elementaire.md), [Élémentaire de magma](GOLEM/elementaire_magma.md), [Gardien du Volcan](GOLEM/gardien_volcan.md), [Géant des rocs](GOLEM/geant_roc.md), [Golem céleste](GOLEM/golem_celeste.md), [Golem de cristal](GOLEM/golem_cristal.md), [Golem de fer](GOLEM/golem_fer.md), [Golem de mithral](GOLEM/golem_mithral.md)

### [HOMME_LEZARD](HOMME_LEZARD/_FAMILLE.md) — Hommes-lézards et salamandres (9)

[Ssyrath, reine-serpent](HOMME_LEZARD/boss_jungle.md) (boss), [Sultan Zahrak, roi des sables](HOMME_LEZARD/boss_sultan.md) (boss), [Gardien du Sable Rouge](HOMME_LEZARD/gardien_sable.md), [Guerrier des sables](HOMME_LEZARD/guerrier_sable.md), [Chasseur des marais](HOMME_LEZARD/lezard_marais.md), [Chasseur lézard sauvage](HOMME_LEZARD/lezard_sauvage.md), [Homme-lézard](HOMME_LEZARD/lizard_spearman.md), [Salamandre](HOMME_LEZARD/salamandre.md), [Salamandre géante](HOMME_LEZARD/salamandre_geante.md)

### [INSECTE_VOLANT](INSECTE_VOLANT/_FAMILLE.md) — Insectes volants géants (3)

[Frelon géant](INSECTE_VOLANT/bee.md), [Frelon doré](INSECTE_VOLANT/frelon_dore.md), [Moustique géant](INSECTE_VOLANT/moustique.md)

### [MAGE_ROBE](MAGE_ROBE/_FAMILLE.md) — Mages en robe (9)

[Mère Grisebrume, reine du marais](MAGE_ROBE/boss_marais.md) (boss), [Cultiste de Malvorak](MAGE_ROBE/cultiste.md), [Cultiste de Nyx](MAGE_ROBE/cultiste_nyx.md), [Nécromancien](MAGE_ROBE/dark_mage.md), [Écho de la marée](MAGE_ROBE/echo_maree.md), [Gardien des Astres](MAGE_ROBE/gardien_astral.md), [Mage de cendre](MAGE_ROBE/mage_cendre.md), [Mage du givre](MAGE_ROBE/mage_givre.md), [Prêtre enfoui](MAGE_ROBE/pretre_enfoui.md)

### [MANNEQUIN](MANNEQUIN/_FAMILLE.md) — Mannequin d'entraînement (1)

[Mannequin d'entraînement](MANNEQUIN/dummy.md)

### [MOMIE](MOMIE/_FAMILLE.md) — Momies (2)

[Momie ancienne](MOMIE/momie_ancienne.md), [Momie archère](MOMIE/momie_archere.md)

### [OEIL](OEIL/_FAMILLE.md) — Yeux flottants (4)

[Œil errant](OEIL/eyeball.md), [Feu follet de brume](OEIL/feu_brume.md), [Œil prismatique](OEIL/oeil_prisme.md), [Œil du Vide](OEIL/oeil_vide.md)

### [OGRE](OGRE/_FAMILLE.md) — Ogres (2)

[Ogre des forges](OGRE/ogre_fer.md), [Ogre des glaces](OGRE/ogre_glace.md)

### [ORC](ORC/_FAMILLE.md) — Orcs et nains maudits (8)

[Skald, géant des vents](ORC/boss_hurlevents.md) (boss), [Durgrim, roi des mines](ORC/boss_mines.md) (boss), [Grakhul, Chef de guerre orc](ORC/boss_orc_chief.md) (boss), [Bralok, roi des brigands](ORC/boss_plaines.md) (boss), [Le Collecteur](ORC/collecteur.md), [Mineur maudit](ORC/mineur_maudit.md), [Orc de la forge](ORC/orc_forge.md), [Guerrier orc](ORC/orc_warrior.md)

### [SCORPION](SCORPION/_FAMILLE.md) — Scorpions (1)

[Scorpion des mirages](SCORPION/scorpion_mirage.md)

### [SERPENT](SERPENT/_FAMILLE.md) — Serpents (5)

[Serpent de Sangvert](SERPENT/serpent_jungle.md), [Serpent des mers](SERPENT/serpent_mer.md), [Serpent des sables](SERPENT/serpent_sable.md), [Serpent du temple](SERPENT/serpent_temple.md), [Vipère](SERPENT/snake.md)

### [SIRENE](SIRENE/_FAMILLE.md) — Sirènes (3)

[Nérissa, reine des sirènes](SIRENE/boss_archipel.md) (boss), [Sirène de l'archipel](SIRENE/sirene.md), [Sirène des brumes](SIRENE/sirene_brume.md)

### [SLIME](SLIME/_FAMILLE.md) — Gelées (3)

[Gelée corrompue](SLIME/gelee_brume.md), [Gelée toxique](SLIME/gelee_toxique.md), [Gelée verte](SLIME/slime.md)

### [SPECTRE](SPECTRE/_FAMILLE.md) — Spectres et ombres (14)

[Séraphel, gardien des îles d'Aether](SPECTRE/boss_aether.md) (boss), [Malvorak, Seigneur démon](SPECTRE/boss_malvorak.md) (boss), [Vaelor le Déchu](SPECTRE/boss_ombres.md) (boss), [L'Oracle enfoui](SPECTRE/boss_temple.md) (boss), [Écho de la Brume](SPECTRE/echo_brume.md), [Écho du givre](SPECTRE/echo_givre.md), [Écho de l'Éclipse](SPECTRE/echo_ombre.md), [Gardien des Âmes](SPECTRE/gardien_ames.md), [Gardien du Silence](SPECTRE/gardien_silence.md), [Spectre du dernier roi](SPECTRE/king_specter.md), [Ombre errante](SPECTRE/ombre_errante.md), [Ombre du marais](SPECTRE/ombre_marais.md), [Ombre du Sans-Nom](SPECTRE/ombre_sans_nom.md), [L'homme sans visage](SPECTRE/sans_visage.md)

### [SQUELETTE](SQUELETTE/_FAMILLE.md) — Squelettes et noyés (10)

[Capitaine Morne, le noyé](SQUELETTE/boss_cote.md) (boss), [Chevalier déchu](SQUELETTE/chevalier_dechu.md), [Garde d'ossements](SQUELETTE/garde_ossements.md), [Gardien d'Aether](SQUELETTE/gardien_aether.md), [Gardien du temple](SQUELETTE/gardien_temple.md), [Gardien du trône d'Aether](SQUELETTE/gardien_trone.md), [Pirate noyé](SQUELETTE/pirate_noye.md), [Revenant noyé](SQUELETTE/revenant.md), [Squelette archer](SQUELETTE/skeleton_archer.md), [Archer gelé](SQUELETTE/squelette_gele.md)

### [VOLANT_HUMANOIDE](VOLANT_HUMANOIDE/_FAMILLE.md) — Humanoïdes ailés (4)

[Harpie des cols](VOLANT_HUMANOIDE/harpie.md), [Harpie des tempêtes](VOLANT_HUMANOIDE/harpie_tempete.md), [Sylphe céleste](VOLANT_HUMANOIDE/sylphe_celeste.md), [Sylphe de cristal](VOLANT_HUMANOIDE/sylphe_cristal.md)

