# Catalogue visuel des 125 monstres de Vélorne

**Statut : PROPOSÉ.** Rien n'est téléchargé, importé ni compilé. Recherche faite le 15/12 sur Fab, les pages Marketplace et les forums d'Epic. Prix, licence et version moteur ne sont pas affichés de façon fiable par les pages Fab : **chaque pack est à vérifier à la main avant achat ou téléchargement**. Moteur du projet : Unreal 5.0.3.

## Constats

- Les 125 monstres se ramènent à **24 familles visuelles** (tableau plus bas). La table complète monstre par monstre est dans `ue5/Velorne/Content/Data/fiches/monstres_visuels.csv` (colonnes : famille, pack candidat, remarque, teinte par matériau).
- Les packs récents sur Fab visent surtout Unreal 5.5 à 5.8. Le projet est en 5.0.3 : le dossier de l'asset doit contenir **FBX/GLB**, ou une version 5.0 explicite, sinon l'import direct échoue. À vérifier pack par pack.
- Les skins par élément (feu, glace, poison, ombre…) se font **sans Blender**, par instances de matériau dans Unreal (teinte, émissif, translucidité). Une seule base de modèle sert donc plusieurs monstres.
- **Gratuit et sûr** : les packs Paragon d'Epic (Grux, Sevarog, Khaimera…) : licence « Unreal Engine uniquement », gratuits, faits pour UE4 et importables ; ils restent à convertir/vérifier en 5.0.
- **Sans équivalent trouvé** (Blender ou commande sur mesure) : humanoïdes ailés (harpies, sylphes), sirènes, djinns. Dragons : aucun pack trouvé compatible 5.0.3 directement (les récents exigent 5.5+), à régler avec l'export FBX.
- Les spectres et ombres (14 monstres) n'ont pas besoin de modèle dédié : base squelette ou humanoïde + matériau fantôme.

## Familles, nombre de monstres, pack candidat

| Famille | Monstres | Pack candidat | Moteur / remarque |
|---|---|---|---|
| SPECTRE | 14 | Pas de modèle dédié : squelette ou humanoïde + matériau fantôme (translucide, brume) fait dans Unreal | — ; sans Blender (matériau) |
| GOLEM | 13 | Golem Creature 2 (PossumStore, squelette Epic, 3 teintes) ; Dark Elemental Lava Golem | non vérifié ; payant ? à vérifier |
| SQUELETTE | 10 | Modular Skeleton Archer / Swordsman / Warrior (Fab, squelette Epic) | 5.0 et plus ; payant ? à vérifier |
| HOMME_LEZARD | 9 | Fantasy Enemy Pack (Lizardman Barbarian / Knight) | non vérifié ; à vérifier |
| MAGE_ROBE | 9 | Necromancer Girl (a4m, squelette Epic) ; humanoïde à robe de base à teinter | non vérifié ; à vérifier ; sirènes et djinns : sur mesure |
| ORC | 8 | Fantasy Enemy Pack : Orcs, Skeletons, Lizardmen (19 personnages, squelette Epic) | non vérifié ; payant ? à vérifier |
| BETE_LOUP | 7 | Stylized Fantasy Animals Pack (loup, 6 pelages) ; ou Animalia Gray Wolf | 5.0 à 5.4 / non vérifié ; le premier : listing non migré sur Fab |
| CHAUVE_SOURIS | 5 | Stylized Fantasy Forest Creatures (N-Hance : chauve-souris, serpent, araignée, guêpe, teintes variables) | 5.0 à 5.4 (page Marketplace) ; à confirmer : disponibilité sur Fab |
| DEMON_BRUTE | 5 | Paragon : Grux / Sevarog (gratuits, Epic) ; Mythforge Mutant Brute ; Existence Demon Troll | UE4 (Paragon) ; 5.0 à 5.8 (Mutant Brute) ; Paragon gratuit |
| GOBELIN_BRIGAND | 5 | Fantasy Enemy Pack (gobelins) ; 3Devils Orc Warrior and Goblin | 5.0+ (3Devils, Nanite) ; à vérifier |
| SERPENT | 5 | Stylized Fantasy Forest Creatures (serpent) | 5.0 à 5.4 ; à confirmer |
| BETE_GEANTE | 4 | Paragon : Khaimera (gratuit, Epic) pour bêtes bipèdes ; loup agrandi pour Kragh / Hrafn | UE4, importable en 5.0 ; gratuit |
| DRAGON | 4 | Aucun dragon trouvé compatible 5.0.3 : les packs récents exigent 5.5 à 5.8 ; N-Hance Stylized Fantasy Dragon (Epic skeleton) à vérifier | 5.5+ pour les récents ; point bloquant pour 4 monstres |
| OEIL | 4 | Monster eye 2 (low poly, 21 animations) | 5.0 à 5.4 ; à confirmer |
| VOLANT_HUMANOIDE | 4 | Aucun équivalent trouvé : humanoïde ailé (harpie, sylphe) | — ; sur mesure (Blender) |
| INSECTE_VOLANT | 3 | Même pack (guêpe) ; ou Animalia Honeybee (réaliste) | 5.0 à 5.4 / non vérifié ; à confirmer |
| SIRENE | 3 | Aucun équivalent trouvé | — ; sur mesure (Blender) |
| SLIME | 3 | Stylized Fantasy Slime (N-Hance, 4 styles : sang, huile, eau, toxique) | 5.0 à 5.4 ; listing Marketplace non migré sur Fab : peut-être indisponible |
| DJINN | 2 | Aucun équivalent trouvé (humanoïde à queue de fumée) | — ; sur mesure (Blender) ou effet de particules |
| CRABE | 2 | Creatures Pack (crabe, insectes, araignée) ou Red-Clawed Crab (réaliste) | non vérifié ; payant ? à vérifier |
| MOMIE | 2 | Mummy (Fab, rig humanoïde UE5) | 5.1+ ; à vérifier |
| OGRE | 2 | Fantasy Enemy Pack (troll) ou Mythforge Mutant Brute (jeux d'armures) | 5.0 à 5.8 (Mutant Brute) ; à vérifier |
| MANNEQUIN | 1 | Mannequin Unreal (déjà fourni avec le moteur) | 5.0 ; gratuit |
| SCORPION | 1 | Scorpion | Monster Creature (Fab, rig humanoïde UE5) | 5.1+ ; payant ? à vérifier ; incompatible 5.0.3 à confirmer |

## Liens utiles (à ouvrir toi-même, connecté à Epic)

- Paragon (Grux) : https://www.fab.com/listings/8c4bac2c-f7f7-4632-a644-47f4e104f5d8
- Paragon (Sevarog) : https://www.fab.com/listings/a4882b5e-cfad-4830-a3dd-46a6c31a79b2
- Paragon (Khaimera) : https://www.fab.com/listings/e7c665c1-8c13-42f0-9152-0753008853d7
- Modular Skeleton Archer / Warrior (squelette Epic, 5.0+) : https://www.fab.com/listings/07d783b1-b04d-449a-a98b-f86ffbc539e0
- Fantasy Enemy Pack, orcs / squelettes / hommes-lézards (19 persos) : https://www.fab.com/listings/d2321acc-7c25-4231-9224-b69477e0aa05
- Orc Warrior and Goblin : https://www.fab.com/listings/8bb3a287-19f0-4566-a1c5-1dfd91c5e5b5
- Creatures Pack (insectes, crabe, araignée) : https://www.fab.com/listings/e5d2d163-fe4f-490d-93e8-31351328ca14
- Golem Creature 2 (squelette Epic) : https://www.fab.com/listings/df27b08c-d5ce-40ad-945a-e8ab96d57da1
- Stylized Fantasy Forest Creatures (chauve-souris, serpent, araignée, guêpe) : page Marketplace « stylized-fantasy-forest-creatures » (non migrée sur Fab, peut être indisponible)
- Scorpion, momie, golems de sable (rig humanoïde UE5, 5.1+) : https://www.fab.com/listings/e9771c67-f418-4c17-a1db-aee131543b36

## Ce que je peux faire / ce qui demande toi

**Je peux** : tenir ce catalogue, préparer le script d'import et les instances de matériau par élément, brancher les modèles aux fiches (`source_look`) une fois les fichiers sur ton PC.
**Il faut toi** : te connecter à Epic, accepter les licences, télécharger les packs, les ajouter au projet depuis le lanceur Epic ou déposer les FBX dans le dossier du projet. Je ne peux ni télécharger depuis Fab ni importer dans l'éditeur.
**Blender** : seulement pour harpies/sylphes, sirènes, djinns et éventuellement dragons. À valider (choix 201).
