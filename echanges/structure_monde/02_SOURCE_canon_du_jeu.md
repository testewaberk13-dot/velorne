# 02 — SOURCE : canon du jeu (extrait des données)

> **Statut : SOURCE.** Tout ce fichier est extrait automatiquement de `godot/data/brut/*.json` (copie gelée des données de jeu3d, source de vérité du lore) par `tools/doc/generer_structure_monde_source.py`. Aucune phrase n'est de moi. Les textes sont recopiés tels quels (balises retirées).

## 1. Chroniques fondatrices (`LORE`)

- Chronique I — Il y a mille ans, Vélorne n'était qu'un seul royaume, uni sous la Couronne d'Aube.
- Chronique II — L'Éclipse des Cent Nuits brisa la couronne. Ses éclats tombèrent sur les terres et devinrent les premières armes de rang S.
- Chronique III — Le dernier roi, Aldaran, mourut en défendant Brumeval. On raconte que son âme garde encore le vieux cimetière.
- Chronique IV — Les orcs du nord ne sont pas venus par hasard : quelque chose, au-delà des montagnes, les chasse vers le sud.
- Chronique V — Les sanctuaires des lames furent bâtis par les forgerons-prêtres pour rappeler les armes perdues. Ils répondent encore à l'or.
- Chronique VI — Les Éclats d'Exception sont des fragments de la Couronne d'Aube. Les réunir, c'est appeler ce qui fut perdu.

## 2. Les arcs de quêtes du jeu (`ARCS`)

| Clé | Titre | Description |
|---|---|---|
| `main` | Le Sceau noir | La trame principale : l'éveil, Grakhul, les quatre gardiens et la Citadelle de Malvorak. |
| `a1` | Débuts à Brumeval | Depuis l'arrivée de Grakhul, une brume grise monte du vieux cimetière. Personne au village ne veut en parler. |
| `a2` | Les Quatre Veilleurs | Quatre gardiens veillent sur les marches du monde. Le premier se trouve aux Hurlevents. |
| `a3` | Peuples de la mer | Port-Épave, le fjord et l'archipel : ceux qui vivent de la mer et des épaves. |
| `a4` | Routes commerciales et peuples | Les caravanes relient les Plaines d'Or, l'oasis et les Monts de Fer. |
| `a5` | Créatures et liens | Les bêtes de Vélorne perdent la raison. Les Gardiens du Vivant cherchent pourquoi. |
| `a6` | Archéologues d'Aether | Les ruines d'Aether gardent la mémoire de la Couronne d'Aube. |
| `a7` | Ombres et corruption | Là où Nyx a laissé sa marque, la terre elle-même se corrompt. |
| `a8` | Destinées personnelles | Les histoires de ceux que le héros a croisés en chemin. |
| `a9` | Épreuves légendaires | Des épreuves réservées à ceux qui ont tout vu. |

## 3. Trame principale « Le Sceau noir » (`SAGA`, `SEAL_KEYS`)

Ordre des quatre sceaux à briser (`SEAL_KEYS`) : **desert → marais → neige → volcan**, puis la Citadelle (`final`).

| Clé | Région | Boss | Niveau | Lieu | Introduction (chef de saga) | Fin |
|---|---|---|---:|---|---|---|
| `desert` | Désert d'Arkhan | `boss_sultan` | 6 | à l'est de la forêt, au palais en ruines | Le Sultan Zahrak règne sur les dunes depuis qu'un étranger lui a offert un sceau noir. Il pille chaque caravane. Son palais est au cœur du désert, à l'est de l'oasis. | Zahrak est tombé ! Les caravanes pourront enfin passer. Voici ta part du butin. |
| `marais` | Marais de Grisebrume | `boss_marais` | 10 | au sud de la forêt, au fond du marais | Mère Grisebrume était guérisseuse avant que le sceau noir ne la ronge. Son marais empoisonne tout. Va au bout du chemin de pilotis, vers le sud : emporte des antidotes. | Elle repose enfin… Merci, voyageur. Le marais pourra guérir. Prends ceci. |
| `neige` | Pics de Givrenuit | `boss_neige` | 14 | à l'extrémité est du désert, dans les cimes | Kragh, l'Alpha blanc, mène les loups des neiges depuis qu'il porte le sceau. Il se tient au nord-est des cimes. Couvre-toi : le froid ralentit. | Le blizzard se calme déjà. Tu as brisé le sceau des cimes. Prends cette récompense. |
| `volcan` | Cratère de Cendrefeu | `boss_volcan` | 18 | au sud du désert ou à l'est du marais, au cœur du cratère | Ignaroth, gardien de braise, forge les armes de l'armée démoniaque. Il se tient au fond du cratère, au sud-est. Sa lave ne pardonne pas : reste sur les chemins ! | La forge s'éteint… Les armées de Malvorak n'auront plus d'acier. Tiens, tu l'as mérité. |
| `final` | Citadelle de Malvorak | `boss_malvorak` | 22 | au fond de la citadelle |  |  |

## 4. Indices laissés par les 21 boss (`BOSS_LINKS`)

| Boss | Nom | Indice |
|---|---|---|
| `boss_orc_chief` | Grakhul, Chef de guerre orc | Sur le bouclier de Grakhul, un cercle brisé gravé, et une fiole vide : quelqu'un lui avait donné du courage en bouteille. |
| `boss_sultan` | Sultan Zahrak, roi des sables | Dans le turban de Zahrak, un sceau noir fendu. Une phrase brodée à l'intérieur : « Contre la peur. » |
| `boss_marais` | Mère Grisebrume, reine du marais | Grisebrume serrait dans sa main un sceau noir et un remède inachevé. |
| `boss_neige` | Kragh l'Alpha blanc | Au cou de Kragh, un collier de cuir portant un sceau noir, comme une médaille offerte. |
| `boss_volcan` | Ignaroth, gardien de braise | Le cœur d'Ignaroth s'éteint autour d'un sceau noir fondu dans la lave. |
| `boss_malvorak` | Malvorak, Seigneur démon | Malvorak, en tombant, murmure : « Je n'étais… que le premier… à dire oui… » |
| `boss_cote` | Capitaine Morne, le noyé | Dans la cabine de Morne, une caisse vide marquée d'un cercle brisé. |
| `boss_plaines` | Bralok, roi des brigands | La couronne de paille de Bralok cache une couronne de métal fendue, minuscule. |
| `boss_cristal` | Lumenor, colosse de cristal | Lumenor gardait un éclat de cristal en forme de couronne fendue. |
| `boss_jungle` | Ssyrath, reine-serpent | Ssyrath portait une clochette bouchée à la cire noire, comme celle de l'idole. |
| `boss_oasis` | Azhar, djinn des mirages | La lampe d'Azhar était scellée de cire noire, frappée d'un cercle brisé. |
| `boss_monts` | Gorvak, golem-roi des forges | Dans le cœur de fer de Gorvak, un sceau noir sert de rivet. |
| `boss_hurlevents` | Skald, géant des vents | Le géant des vents portait un sceau noir cousu dans sa ceinture. |
| `boss_ombres` | Vaelor le Déchu | Vaelor le Déchu, en mourant : « Il m'a promis de me rendre mon nom… » |
| `boss_fjord` | Hrafn, roi des pillards du fjord | Le roi des pillards gardait un coffret vide frappé d'un cercle brisé. |
| `boss_archipel` | Nérissa, reine des sirènes | Nérissa chantait dans une conque scellée de cire noire. |
| `boss_aether` | Séraphel, gardien des îles d'Aether | Le dernier gardien d'Aether désigne, avant de s'éteindre, l'île noire au sud-est. |
| `boss_corrompues` | Nyrathos, rejeton de Nyx | Le rejeton de Nyx naît d'un sceau noir planté dans la terre comme une graine. |
| `boss_mines` | Durgrim, roi des mines | Le roi sous la montagne tenait un sceau noir dans son poing de pierre. |
| `boss_lave` | Pyrrhos, cœur de magma | Pyrrhos portait un sceau noir incrusté dans son cœur de magma. |
| `boss_temple` | L'Oracle enfoui | L'Oracle enfoui murmure : « Le Sans-Nom m'a demandé l'avenir. Je le lui ai donné. » |

## 5. Missions narratives (`MISSIONS`) : Q001 à Q072, D01, D02

Les missions du tableau `MISSIONS` portent un récit (étapes, dialogues). Les quêtes régionales de `SIDEQ` (section 6) complètent la numérotation Q001-Q072.

| ID | Arc | Niv. | Donneur | Titre | Prérequis | Déclencheur | Contexte |
|---|---|---:|---|---|---|---|---|
| Q001 | `a1` | 2 | edran | Le registre d'Édran | `() => hasStyleAny(G.player) && G.quests.main >= 1` | Édran t'interpelle à ton retour au village, une page déchirée à la main. | Les gobelins du camp de l'est ont pillé la maison d'Édran, l'archiviste. Les pages du registre de Brumeval ont été dispersées dans la forêt. |
| Q002 | `a1` | 3 | Maëlys l'artisane | Les lanternes éteintes | `() => narrDone('q001')` | Édran t'a conseillé d'aller voir Maëlys. | Chaque nuit, les lanternes des portes de Brumeval s'éteignent toutes seules. Maëlys, qui les fabrique, est persuadée qu'il ne s'agit pas du vent. |
| Q003 | `a1` | 4 | torven | Ce que Torven a vu | `() => narrDone('q001')` | Son nom figure sur une page du registre. Il accepte de parler à quelqu'un qui n'est pas du village. | Torven, le bûcheron, a cessé de travailler du jour au lendemain. Il refuse d'expliquer pourquoi. |
| Q004 | `a1` | 4 | liora | La source amère | `() => narrDone('q001')` | Liora te reconnaît : « C'est toi qui as retrouvé les pages d'Édran ? » | Les remèdes de Liora perdent leur effet : l'eau de la source de la forêt a pris un goût de cendre. |
| Q005 | `a1` | 5 | berick | Le coffre de Bérick | `() => narrDone('q001')` | Bérick fait les cent pas à la sortie sud du village. | Bérick, un marchand ambulant, a été dépouillé par les gobelins du camp de l'est. Il a tout perdu, sauf un secret : son coffre contient plus que des marchandises. |
| Q006 | `a1` | 6 | neria | Les noms du cimetière | `() => narrDone('q003')` | Néria a entendu parler du cercle brisé. Elle pense savoir où chercher. | Néria est la fille du fossoyeur qui entretenait le cimetière oublié. Depuis que les squelettes l'occupent, elle ne peut plus y aller. |
| Q007 | `a1` | 5 | orlan | La page manquante d'Orlan | `() => narrDone('q001')` | Orlan remarque que tu explores beaucoup. | Orlan, ancien cartographe, n'a jamais terminé sa carte de la forêt : un lieu dont il a entendu parler n'y figure pas. |
| Q008 | `a1` | 7 | selyne | Le souffle du roi | `() => narrDone('q006') && narrDone('q002') && narrDone('q004')` | Néria t'envoie voir Selyne, la vieille voyante. | La brume est un souffle de Nyx resté là où Aldaran est tombé. Les sceaux noirs l'ont réveillé. |
| Q011 | `a2` | 14 | Ysold, gardienne du refuge | Le message de Selyne | `() => narrDone('q008')` | Ysold reconnaît le nom de Selyne. | Selyne a envoyé le héros aux Hurlevents. Ysold y garde le premier des quatre lieux où un souffle de Nyx s'est accroché au monde. |
| Q012 | `a2` | 16 | Orélia, veilleuse des cimes | L'écho des cimes | `() => narrDone('q011')` | Orélia a compris ce que montrait la sentinelle. | Un souffle de Nyx dort au belvédère des cimes, au-dessus du village d'Orélia. |
| Q013 | `a2` | 46 | Morwen, veilleuse du Voile | Les noms sur la borne | `() => narrDone('q012') && G.player.lvl >= 40` | Orélia t'a envoyé vers Morwen. | Morwen garde la Vallée des Ombres, la cicatrice laissée par Nyx. Sur la borne du Voile sont gravés les noms de ceux qui l'ont franchie. |
| Q014 | `a2` | 48 | Morwen, veilleuse du Voile | Ce qui reste de l'Éclipse | `() => narrDone('q013')` | Morwen te charge de faire taire l'écho de l'autel. | L'autel renversé est le lieu où l'Éclipse des Cent Nuits a commencé. Un écho y attend. |
| Q015 | `a2` | 70 | Iska, gardienne des cavernes | Le cœur qui bat trop vite | `() => narrDone('q014') && G.player.lvl >= 66` | Morwen t'a envoyé vers Iska. | Iska garde le cœur battant de la montagne. Depuis peu, il bat trop vite, et des braises vivantes en sortent. |
| Q016 | `a2` | 74 | Iska, gardienne des cavernes | Le dernier Veilleur | `() => narrDone('q015')` | Iska sait où se trouve le dernier écho. | Le dernier souffle de Nyx dort à la fournaise endormie, sous les îles d'Aether. |
| Q023 | `a3` | 20 | Nyméa, capitaine du port | Le journal de la Fortune grise | `() => sideDoneId('q018')` | Nyméa veut comprendre ce qui a maudit son ancien rival. | Le Capitaine Morne est tombé, mais personne ne sait pourquoi il refusait de mourir. Son navire, la Fortune grise, gît quelque part sur la côte. |
| Q024 | `a3` | 56 | Vess, cheffe de l'archipel | Le chant de la conque | `() => narrDone('q023') && sideDoneId('q022')` | Maelor t'a envoyé vers Vess. | Nérissa chantait pour attirer les marins. Depuis sa chute, la grande conque continue de chanter seule. |
| Q031 | `a4` | 34 | Kharim le caravanier | La route du sel | `() => sideDoneId('q027') && sideDoneId('q026')` | Kharim compte ses sacs de sel pour la troisième fois. | Le sel de l'oasis, le blé des plaines et le fer des monts voyagent sur la même route. Depuis peu, les convois arrivent incomplets. |
| Q032 | `a4` | 38 | Haldor, seigneur de la forteresse | Le péage de fer | `() => narrDone('q031') && sideDoneId('q030')` | Haldor apprend qu'on usurpe son nom. | Un « Collecteur » rançonne les convois au col des Monts de Fer en se réclamant de Haldor. |
| Q035 | `a5` | 30 | Rhogar l'herboriste | La clochette du nid | `() => sideDoneId('q033')` | Rhogar soigne une panthère blessée attachée à sa cabane. | Les panthères d'ombre de Sangvert attaquent sans raison. Rhogar pense qu'elles n'ont pas toujours été sauvages. |
| Q036 | `a5` | 32 | Vaëlys, éclaireuse de Sangvert | Celle qui attend | `() => narrDone('q035')` | Vaëlys a nettoyé la clochette de Sylva. | Une clochette nettoyée et des herbes apaisantes pourraient rendre aux panthères leur calme, sans combat. |
| Q053 | `a7` | 58 | Nyra la purificatrice | La sève noire | `() => sideDoneId('q051')` | Nyra revient de sa mesure hebdomadaire, le visage fermé. | L'arbre qui saigne s'étend chaque semaine. Des cultistes de Nyx viennent y recueillir la sève. |
| Q054 | `a7` | 62 | Drazek, chef du dernier bastion | Le Sans-Nom | `() => narrDone('q053') && narrDone('q016')` | Drazek te confie la clé de la crypte. | Le Sans-Nom passe par la crypte du dernier bastion. Les Veilleuses ont vu ses échos ; personne ne l'a jamais vu, lui. |
| Q057 | `a8` | 8 | liora | Les rubans du chêne | `() => narrDone('q008') && narrDone('q003') && narrDone('q004')` | Liora te parle avec un sourire inhabituel. | Le registre de Brumeval le disait : en l'an 201, le mariage de Torven et Liora a été reporté à cause de la brume. La brume n'est plus. |
| Q058 | `a8` | 10 | berick2 | Le médaillon de Bérick | `() => narrDone('q005') && narrDone('q006')` | Bérick a appris ce que tu as découvert au cimetière. | Le médaillon de Bérick porte la couronne fendue de la tombe sans nom. Sa famille gardait une tombe à Brumeval. |
| Q037 | `a5` | 50 | Olyss la baleinière | Les baleines égarées | `() => sideDoneId('q019')` | Olyss contemple une baleine échouée, sans son harpon. | Des baleines s'échouent sur la grève du fjord. Olyss, qui les chasse depuis l'enfance, refuse de croire au hasard. |
| Q038 | `a5` | 44 | Eirik le colporteur | Le col des loups | `() => sideDoneId('q009')` | Eirik a dû rebrousser chemin trois fois. | Une meute de loups des Hurlevents s'est installée dans le refuge abandonné. Eirik ne peut plus passer avec ses marchandises. |
| Q039 | `a5` | 58 | Luthen, dresseur de griffons | Le griffon blessé | `() => sideDoneId('q043')` | Luthen veille un griffon couché dans la paille. | Un jeune griffon est rentré blessé de l'Île du Néant. Luthen veut savoir ce qui l'a frappé, et le soigner. |
| Q040 | `a5` | 58 | Vaëlys, éclaireuse de Sangvert | Le lien | `() => narrDone('q036') && narrDone('q037') && narrDone('q038') && narrDone('q039` | Vaëlys a entendu parler de tes voyages. | Panthères, baleines, loups, griffon : partout, le héros a choisi de comprendre les bêtes plutôt que de les combattre. |
| Q055 | `a7` | 62 | Morwen, veilleuse du Voile | Les noms grattés | `() => narrDone('q054')` | Morwen a appris ce qui s'est passé dans la crypte. | Partout où le Sans-Nom passe, un nom est gratté au couteau. Morwen pense que c'est toujours le même. |
| Q056 | `a7` | 66 | Drazek, chef du dernier bastion | Le dernier sceau | `() => narrDone('q055') && narrClue('forge_sceaux')` | Drazek a recoupé tes indices. | Les sceaux noirs sont forgés sur l'Île du Néant. Le forgeron y travaille encore. |
| Q059 | `a8` | 12 | orlan | La carte d'Orlan | `() => narrDone('q007')` | Orlan déroule un parchemin presque vide. | Orlan a fini la carte de la forêt. Il rêve maintenant d'une carte de tout Vélorne, mais ses yeux ne le portent plus. |
| Q060 | `a8` | 22 | edran | Les voix de Vélorne | `() => narrDone('q001') && G.flags.dead_boss_sultan && G.flags.dead_boss_marais &` | Édran a rempli son encrier. | Édran veut écrire la chronique de la chute des quatre gardiens, avec les mots de ceux qui les ont vus tomber. |
| Q061 | `a8` | 10 | neria | La dernière garde du fossoyeur | `() => narrDone('q058')` | Néria a les yeux cernés. | Le père de Néria est mort en gardant le cimetière. Depuis que la brume est partie, Néria rêve de lui chaque nuit, debout près du cercle de pierres. |
| Q062 | `a8` | 30 | selyne | Les trois lumières de Selyne | `() => narrDone('q016')` | Selyne te retient par la manche. | Selyne a eu une vision : trois lumières, dans trois lieux lointains, qu'il faut aller voir avant qu'elles ne s'éteignent. |
| Q063 | `a8` | 12 | berick2 | Les dettes de Bérick | `() => narrDone('q058')` | Bérick a un œil au beurre noir. | Bérick doit de l'argent à une bande de pillards du désert depuis sa faillite. Ils sont venus le menacer au camp d'Arkhan. |
| Q064 | `a8` | 9 | kael | Kaël le chasseur | `() => narrDone('q008')` | Kaël est arrivé à Brumeval après la fin de la brume. | Kaël, un chasseur de la forêt, cherche quelqu'un avec qui chasser depuis que la brume a emporté son compagnon de route. |
| Q067 | `a9` | 80 | odran | L'épreuve du givre | `() => typeof sagaDone === 'function' && sagaDone() && narrDone('q062')` | Maître Odran est arrivé à Brumeval. | Maître Odran garde les cinq épreuves qui ouvrent le seuil du Monde des Dragons. |
| Q068 | `a9` | 82 | odran | L'épreuve des sables | `() => narrDone('q067')` | Odran désigne le sud du désert. | La deuxième épreuve se trouve au Sable Rouge. |
| Q069 | `a9` | 84 | odran | L'épreuve des âmes | `() => narrDone('q068')` | Odran baisse la voix. | La troisième épreuve se trouve au Marais des Âmes. |
| Q070 | `a9` | 86 | odran | L'épreuve du volcan | `() => narrDone('q069')` | Odran regarde vers les Monts de Fer. | La quatrième épreuve se trouve au Volcan Endormi. |
| Q071 | `a9` | 88 | odran | L'épreuve des astres | `() => narrDone('q070')` | Odran lève les yeux vers le ciel. | La cinquième épreuve se trouve dans la Forêt Astrale. |
| Q072 | `a9` | 90 | odran | Le seuil des dragons | `() => narrDone('q071')` | Odran t'accompagne jusqu'au pied des Hurlevents. | Les cinq épreuves sont surmontées. Le seuil du Monde des Dragons attend son gardien ultime. |
| D01 | `a6` | 76 | Orvann, archéologue du temple | Les Abysses du Silence | `() => sideDoneId('q048')` | Orvann a trouvé l'escalier derrière l'autel de l'Oracle. | Sous le Temple Enfoui, un escalier descend vers les Abysses du Silence, où les prêtres d'Aether enfermaient ce qui ne devait jamais être dit. |
| D02 | `a6` | 60 | Eshara, archéologue d'Aether | Les Ruines d'Aether | `() => sideDoneId('q044')` | Le dernier gardien des îles est tombé : le chemin des ruines est libre. | Au cœur des îles flottantes, une cité d'Aether n'a jamais fini de tomber. Eshara veut atteindre sa salle du trône. |

## 6. Quêtes régionales (`SIDEQ`)

| ID | Région | Titre | Description | Or | XP |
|---|---|---|---|---:|---:|
| nuisibles | `bourg` | Nuisibles de la forêt | Les gelées, abeilles et serpents saccagent nos récoltes. Élimines-en 8. | 90 | 60 |
| osfoss | `bourg` | Archers du cimetière | Des archers squelettes tirent sur les voyageurs, à l'ouest. Détruis-en 6. | 160 | 100 |
| crocs | `bourg` | Crocs de bêtes | Rapporte-moi 4 crocs de bête (loups, chacals, serpents) : un artisan en a besoin. | 140 | 80 |
| pillards | `desert` | Pillards des dunes | Les pillards attaquent nos caravanes. Élimines-en 6. | 280 | 180 |
| ecailles | `desert` | Écailles de drake | Les guerriers des sables portent des écailles précieuses. Rapporte-m'en 3. | 340 | 200 |
| gelees | `marais` | Gelées toxiques | Les gelées empoisonnent l'eau du village. Détruis-en 6. | 380 | 240 |
| cristaux | `marais` | Cristaux magiques | Je prépare un remède : il me faut 3 cristaux magiques (ombres du marais). | 440 | 260 |
| loupsb | `neige` | La meute blanche | Les loups des neiges attaquent le village. Abats-en 6. | 560 | 340 |
| archers | `neige` | Archers gelés | Des squelettes gelés tirent depuis le brouillard. Détruis-en 5. | 600 | 360 |
| salam | `volcan` | Salamandres | Les salamandres rongent nos conduites de lave. Élimines-en 5. | 760 | 450 |
| cendres | `volcan` | Cendres pures | La forge manque de cendres. Rapporte-moi 5 cendres. | 820 | 480 |
| chev | `final` | Chevaliers déchus | Les chevaliers démons étaient mes soldats. Libère-les : détruis-en 4. | 1300 | 800 |
| q017 | `cote` | Q017 — Les noyés de la baie | Les pirates noyés remontent des épaves la nuit. Renvoie-en 6 au fond. | 600 | 900 |
| q018 | `cote` | Q018 — Le capitaine qui ne meurt pas | Le Capitaine Morne commande les noyés depuis l'épave à l'est du port. Libère la baie. | 1500 | 2500 |
| q025 | `plaines` | Q025 — Routes sûres | Les brigands rançonnent nos convois. Élimines-en 8. | 800 | 1200 |
| q026 | `plaines` | Q026 — La couronne de paille | Bralok, qui se dit roi des brigands, campe au sud-est des plaines. Mets fin à son règne. | 1900 | 3100 |
| q041 | `cristal` | Q041 — Éclats chantants | Les golems de cristal portent des éclats anciens. Brise 5 golems pour mes recherches. | 1000 | 1500 |
| q042 | `cristal` | Q042 — Le cœur de la forêt | Lumenor, colosse né de la Couronne brisée, garde l'est de la forêt. Je dois savoir ce qu'il protège. | 2300 | 3800 |
| q033 | `jungle` | Q033 — Le chant des panthères | Les panthères d'ombre ont perdu la raison. Apaise-en 5 (de force). | 1200 | 1800 |
| q034 | `jungle` | Q034 — La reine-serpent | Ssyrath règne sur le sud-ouest de la jungle. Les Gardiens du Vivant veulent qu'on l'arrête. | 2600 | 4300 |
| q027 | `oasis` | Q027 — Le sel et le sable | Les scorpions des mirages attaquent la route du sel. Élimines-en 8. | 1300 | 2000 |
| q028 | `oasis` | Q028 — Le djinn qui ment | Azhar fait boire aux voyageurs l'eau de ses mirages. Il se cache au sud-est de l'oasis. | 2800 | 4700 |
| q029 | `monts` | Q029 — Les cols gardés | Les harpies empêchent les mineurs de passer. Abats-en 8. | 1500 | 2300 |
| q030 | `monts` | Q030 — Le roi de fer | Gorvak, golem-roi, s'est réveillé au fond des forges du sud-est. Arrête-le avant qu'il ne forge une armée. | 3200 | 5300 |
| q009 | `hurlevents` | Q009 — Les cols hurlants | Les loups des hurlevents rôdent autour du refuge. Chasse-en 8. | 1700 | 2600 |
| q010 | `hurlevents` | Q010 — Le géant qui commande au vent | Skald, géant des vents, attise les tempêtes depuis le sud-ouest. Fais-le taire. | 3600 | 6000 |
| q049 | `ombres` | Q049 — Ce qui marche dans l'ombre | Les ombres errantes gagnent du terrain. Dissipe-en 8. | 1900 | 2900 |
| q050 | `ombres` | Q050 — Le chevalier qui a trahi l'Aube | Vaelor le Déchu sert désormais Nyx, au sud-est de la vallée. Les Veilleurs du Voile demandent sa fin. | 4000 | 6700 |
| q019 | `fjord` | Q019 — Le chant des baleines | Les serpents des mers effraient les baleines. Chasse-en 6. | 2100 | 3200 |
| q020 | `fjord` | Q020 — Le roi des pillards | Hrafn rançonne les baleiniers depuis le sud-est du fjord. Rends le port à Maelor. | 4500 | 7500 |
| q021 | `archipel` | Q021 — Les corsaires des sirènes | Des corsaires pillent les îles. Élimines-en 3 (prends la Raie pour rejoindre leurs îles). | 2400 | 3600 |
| q022 | `archipel` | Q022 — Le chant de Nérissa | Nérissa, reine des sirènes, attire les marins sur l'île du sud-est. Brise son chant. | 5000 | 8200 |
| q043 | `aether` | Q043 — Les gardiens endormis | Les gardiens d'Aether se sont réveillés hostiles. Apaises-en 3. | 2600 | 3900 |
| q044 | `aether` | Q044 — Le dernier gardien | Séraphel garde l'île la plus haute, au sud-est. Il faudra un griffon pour l'atteindre. | 5500 | 9000 |
| q051 | `corrompues` | Q051 — Purifier le sol | Les cultistes de Nyx entretiennent la corruption. Élimines-en 8. | 2800 | 4200 |
| q052 | `corrompues` | Q052 — Le rejeton de Nyx | Nyrathos, né de la corruption, grandit au sud-est des Terres. Tue-le avant qu'il ne devienne un second Malvorak. | 6000 | 10000 |
| q045 | `mines` | Q045 — Les mineurs maudits | Une malédiction a frappé les mineurs disparus. Libère 8 mineurs maudits. | 3000 | 4500 |
| q046 | `mines` | Q046 — Le roi sous la montagne | Durgrim, roi des mines, garde le filon le plus pur au sud-ouest. Il ne laissera passer personne. | 6500 | 10800 |
| q065 | `lave` | Q065 — Épreuve du magma | Première épreuve légendaire : abats 6 élémentaires de magma. | 3200 | 4800 |
| q066 | `lave` | Q066 — Le cœur de la montagne | Pyrrhos, cœur de magma, bat au sud-est des cavernes. Éteins-le. | 7000 | 11500 |
| q047 | `temple` | Q047 — Les gardiens du seuil | Les gardiens du temple empêchent les fouilles. Écarte-en 8. | 3400 | 5100 |
| q048 | `temple` | Q048 — L'Oracle enfoui | Au sud-est du temple, l'Oracle connaît la vérité sur Aether et Nyx. Il faudra le vaincre pour l'entendre. | 7500 | 12500 |

**Contrôle de numérotation** : Q001 à Q072 présentes dans `MISSIONS` + `SIDEQ` : toutes ; D01 et D02 présentes : oui.

## 7. Lieux de lore (`PLACES`) — 72 lieux

| Région | Tuile | Lieu | Texte |
|---|---|---|---|
| Forêt de Sylvemousse / Brumeval | (26, 37) | **L'étang de Sylwen** | Une pierre plate au bord de l'eau. On y a gravé des encoches : une par saison de pêche. Les dernières sont récentes, puis plus rien depuis l'automne. |
| Forêt de Sylvemousse / Brumeval | (42, 30) | **Le Chêne des serments** | Au pied d'un chêne immense, des dizaines de rubans délavés sont noués aux racines. Les gens de Brumeval venaient s'y promettre des choses. Plus personne ne vient. |
| Forêt de Sylvemousse / Brumeval | (60, 35) | **La borne de la route de l'est** | Une borne de pierre, couverte de mousse : « BRUMEVAL — 2 lieues · ARKHAN — 9 lieues ». Quelqu'un a gratté le mot « Arkhan » avec un couteau. |
| Forêt de Sylvemousse / Brumeval | (22, 29) | **La souche noire** | Un arbre mort, noirci comme par un feu qui n'aurait pas brûlé. Sur l'écorce, un symbole tracé à la cendre : un cercle brisé en son milieu. |
| Forêt de Sylvemousse / Brumeval | (23, 44) | **La source de la forêt** | L'eau sort d'entre deux pierres. Elle a un reflet gris, et les herbes autour sont jaunies sur un pas de large. |
| ruins | (12, 9) | **La tombe sans nom** | Une tombe plus ancienne que les autres. Aucun nom : seulement une couronne gravée, fendue en deux, et une date effacée par le temps. |
| ruins | (21, 15) | **La stèle de l'Éclipse** | « Ici reposent ceux qui ont tenu pendant les Cent Nuits. Le soleil n'est pas revenu pour eux ; il est revenu grâce à eux. » |
| ruins | (9, 19) | **L'ossuaire** | Des ossements rangés avec soin, comme si quelqu'un continuait de les entretenir. Sur le mur, une phrase : « Le roi est tombé ici. Le souffle est resté. » |
| ruins | (17, 12) | **Le cercle de la brume** | Des pierres disposées en cercle, à l'endroit où la brume est la plus épaisse. L'air y est froid, même en plein jour. |
| camp | (80, 33) | **Le butin du camp gobelin** | Près du feu des gobelins, un coffre de marchand frappé des initiales « B. » : le coffre de Bérick, encore fermé. |
| village | (49, 48) | **La lanterne de la porte nord** | La lanterne est éteinte. Au fond du verre, une fine poussière grise, froide au toucher, qui ne ressemble à aucune cendre. |
| village | (28, 59) | **La lanterne de la porte ouest** | Éteinte, elle aussi. La même poussière grise. Quelqu'un — ou quelque chose — a soufflé dessus. |
| village | (70, 57) | **La lanterne du chemin de l'est** | Éteinte. La poussière forme une traînée qui mène hors du village, vers le nord-ouest. |
| Forêt de Sylvemousse / Brumeval | (86, 9) | **Le Puits d'Aube** | Un puits de pierre blanche, intact au milieu des ronces. Sur la margelle, le soleil levant des Cartographes de l'Aube, et ces mots : « Ce que l'on cherche vraiment se trouve toujours un peu plus loin. » |
| boss | (49, 9) | **Les restes du camp de Grakhul** | Les tentes de Grakhul ont brûlé. Parmi les cendres, un morceau de cire noire fondue, frappée d'un cercle brisé. |
| Désert d'Arkhan | (132, 30) | **La caravane ensablée** | Des jarres brisées, des ossements de chameaux, un drapeau aux couleurs d'Arkhan à moitié enterré. Les pillards ne laissent jamais rien de valeur. |
| Désert d'Arkhan | (165, 18) | **La stèle du mirage** | Une stèle qui semble reculer quand on avance. Gravé dessus : « Zahrak n'a pas pris le sceau. On le lui a offert. » |
| Pics de Givrenuit | (228, 30) | **Le cairn des éclaireurs** | Un tas de pierres coiffé d'un casque gelé. Chaque éclaireur d'Orélia y ajoute une pierre avant de monter. Beaucoup ne sont pas redescendus. |
| Pics de Givrenuit | (258, 12) | **La sentinelle prise dans la glace** | Un soldat figé dans un bloc de glace bleue, la main tendue vers le sud. Son armure porte un soleil levant : l'emblème de la Couronne d'Aube. |
| Marais de Grisebrume | (30, 110) | **La cabane de la guérisseuse** | Une cabane sur pilotis, abandonnée. Des pots de remèdes alignés, tous étiquetés de la même écriture soignée. Le dernier pot est vide, son étiquette griffonnée : « pour moi ». |
| Marais de Grisebrume | (70, 128) | **Le bosquet des noyés** | Des arbres aux racines plongées dans une eau noire. Accrochés aux branches, des dizaines de petits sacs de toile : des offrandes à Mère Grisebrume, du temps où elle soignait encore. |
| Cratère de Cendrefeu | (150, 95) | **L'enclume brisée** | Une enclume gigantesque, fendue en deux. Les forgerons de Cendrefeu disent qu'Ignaroth l'a brisée le jour où il a accepté le sceau. |
| Cratère de Cendrefeu | (176, 130) | **La coulée pétrifiée** | Une vague de lave figée en plein élan. Dans l'obsidienne, on distingue des silhouettes de soldats qui fuyaient. |
| Citadelle de Malvorak | (215, 100) | **La bannière déchirée** | Une bannière en lambeaux, aux couleurs effacées. On devine encore un soleil levant : la Citadelle fut une forteresse de la Couronne d'Aube avant d'être celle de Malvorak. |
| Côte des Épaves | (22, 158) | **Le phare éteint** | Un phare sans feu. À l'intérieur, un registre de veille : « Troisième nuit sans lumière. Les noyés montent quand le phare dort. » |
| Côte des Épaves | (70, 200) | **L'épave de la Fortune grise** | Une coque retournée, à moitié enfouie dans le sable. Sur la proue, un nom : « La Fortune grise ». C'était le navire du Capitaine Morne, avant qu'il ne refuse de mourir. |
| Plaines d'Or | (120, 160) | **Le moulin brûlé** | Il ne reste du moulin que sa meule et des poutres noircies. Sur la meule, quelqu'un a peint une couronne de paille : le signe de Bralok. |
| Plaines d'Or | (172, 205) | **Le menhir des moissons** | Un menhir au milieu des blés, entouré de gerbes séchées. Le Hameau des Blés y dépose la première gerbe de chaque été, « pour qu'Aether se souvienne de nous ». |
| Forêt de Cristal | (240, 165) | **L'éclat de la Couronne** | Un cristal plus grand que les autres, en forme de pointe brisée. Aelion pense que c'est ici que l'onde de la Couronne d'Aube a frappé, la nuit où la forêt s'est cristallisée. |
| Forêt de Cristal | (270, 205) | **Le cercle des sylphes** | Des cristaux disposés en spirale. Quand le vent passe, ils jouent une mélodie de quatre notes, toujours la même. |
| Jungle Sangvert | (22, 232) | **L'idole aux yeux de jade** | Une idole envahie par les lianes. Ses yeux de jade ont été arrachés ; à leur place, quelqu'un a glissé deux écailles de serpent. |
| Jungle Sangvert | (76, 272) | **Le nid des panthères** | Un nid abandonné, entouré d'os rongés. Au centre, un collier de cuir avec une clochette : les panthères d'ombre ont été apprivoisées, un jour. |
| Oasis des Mirages | (120, 232) | **Le puits de sel** | Un ancien puits comblé de sel. Les caravaniers y versent une poignée en passant, « pour que le djinn ait de quoi boire autre chose que nos rêves ». |
| Oasis des Mirages | (176, 275) | **La lampe oubliée** | Une lampe de cuivre à demi enterrée. Elle est vide. Sur son flanc : « Azhar — prisonnier d'Aether, libéré par Nyx ». |
| Monts de Fer | (255, 232) | **La forge des anciens** | Une forge creusée dans la montagne, froide depuis des siècles. Des moules en forme de cœur sont alignés sur l'établi : des cœurs pour des golems. |
| Monts de Fer | (210, 278) | **Le tombeau du premier forgeron** | Une tombe taillée dans le fer. L'épitaphe : « Il a donné un cœur au métal. Le métal ne le lui a jamais pardonné. » |
| Hurlevents | (20, 300) | **La harpe du vent** | Deux piliers reliés par des cordes tendues. Le vent y joue sans cesse. Ysold dit que c'est la voix du premier des Quatre Veilleurs. |
| Hurlevents | (80, 345) | **Le refuge abandonné** | Un abri de pierre, porte arrachée par le vent. Sur la table, quatre bols, trois retournés. Le quatrième est encore plein de neige. |
| Vallée des Ombres | (120, 300) | **La borne du Voile** | Une borne noire marque la limite que les Veilleurs du Voile ne franchissent jamais seuls. Des noms y sont gravés : ceux qui l'ont franchie quand même. |
| Vallée des Ombres | (175, 348) | **L'autel renversé** | Un autel couché sur le flanc. Son socle porte un cercle brisé, le même symbole que sur la souche noire de Sylvemousse. |
| Fjord des Baleines | (260, 300) | **Le squelette de baleine** | Les côtes d'une baleine géante forment une arche sur la grève. Les enfants de Maelor y gravent leur nom le jour de leur premier voyage en mer. |
| Archipel des Sirènes | (50, 400) | **La conque de Nérissa** | Une conque énorme posée sur un rocher. En y collant l'oreille, on entend un chant lointain, triste, qui ne finit jamais. |
| Îles flottantes d'Aether | (148, 396) | **Le cadran d'Aether** | Un cadran de pierre blanche dont l'aiguille tourne à l'envers. Eshara pense qu'il mesure le temps qui reste avant que les îles ne retombent. |
| Terres Corrompues | (246, 400) | **L'arbre qui saigne** | Un arbre dont l'écorce suinte une sève noire. Rien ne pousse à trois pas de lui. Nyra vient chaque semaine mesurer le cercle : il s'agrandit. |
| Mines de Mithral | (50, 470) | **Le dernier wagonnet** | Un wagonnet renversé, rempli de mithral brut. Les mineurs l'ont abandonné en fuyant. Personne n'est revenu le chercher. |
| Cavernes de Lave | (150, 470) | **Le cœur battant** | Une roche rouge qui pulse lentement, comme un cœur. Iska dit que la montagne est vivante, et que ceci est la preuve. |
| Temple Enfoui | (246, 472) | **La fresque des deux puissances** | Une fresque presque intacte : une figure de lumière et une figure d'ombre se tendent la main au-dessus d'un monde en formation. Ni l'une ni l'autre n'a l'air menaçante. |
| Pics de Givrenuit | (246, 10) | **Le belvédère des cimes** | Un promontoire balayé par le vent. La neige y forme un cercle parfait, comme si quelque chose y tournait sans cesse. |
| Cavernes de Lave | (122, 490) | **La fournaise endormie** | Une cheminée de lave refroidie. Dans l'obsidienne, la même couronne fendue que sur la tombe sans nom de Brumeval. |
| Monts de Fer | (236, 262) | **Le col du péage** | Une barrière de rondins barre le col. Une pancarte clouée : « Péage — par ordre du Collecteur ». Aucun sceau de Haldor dessus. |
| Terres Corrompues | (268, 418) | **La crypte du dernier bastion** | Une crypte creusée sous le bastion. Sur chaque tombe, le même nom a été gratté au couteau. Au fond, une odeur de cire chaude. |
| Pics de Givrenuit | (212, 50) | **Glaçâme** | Un lac gelé si clair qu'on voit le fond. Sous la glace, des silhouettes immobiles : des cerfs, des loups, un traîneau. Tout ce qui est tombé dans Glaçâme y est resté, intact, comme une mémoire. |
| Cratère de Cendrefeu | (112, 134) | **Terres Brûlées** | Un plateau de cendre où rien ne repousse. Des souches noires, des armures fondues. C'est ici qu'Ignaroth a appris à aimer le feu. |
| Désert d'Arkhan | (150, 62) | **Sable Rouge** | Des dunes couleur de rouille. Les caravaniers disent que le sable a bu le sang d'une armée entière, pendant l'Éclipse, et qu'il ne l'a jamais rendu. |
| Fjord des Baleines | (230, 330) | **La Mer Intérieure** | Au bout du fjord, l'eau s'élargit en une mer calme, entourée de falaises. Les baleines viennent y mettre bas, loin des tempêtes. |
| Archipel des Sirènes | (30, 424) | **Les récifs Corailnoir** | Des coraux noirs aux reflets violets, coupants comme du verre. Les sirènes y cachaient leurs trésors ; les pêcheurs de perles y laissent leurs mains. |
| Îles flottantes d'Aether | (118, 372) | **Les Ruines d'Aether** | Des colonnes blanches qui flottent à quelques pouces du sol. Une cité d'Aether, figée au moment de sa chute, et qui n'a jamais fini de tomber. |
| Îles flottantes d'Aether | (182, 424) | **L'Île du Néant** | Un îlot noir qui ne reflète aucune lumière. Le son s'y éteint. Seul un griffon ose s'y poser. |
| Marais de Grisebrume | (12, 134) | **Le Marais des Âmes** | Des feux pâles dansent au-dessus de l'eau noire. Mère Odile dit que ce sont les âmes de ceux que Grisebrume n'a pas pu sauver. |
| Monts de Fer | (274, 222) | **Le Volcan Endormi** | Un cratère éteint, tapissé de mousse rouge. La terre est tiède sous les pieds. Les forgerons de Haldor viennent y chercher un fer qui ne rouille jamais. |
| Forêt de Cristal | (278, 152) | **La Forêt Astrale** | Ici, les cristaux reflètent un ciel qui n'est pas celui de Vélorne : des étoiles inconnues, des constellations qui bougent. |
| Hurlevents | (12, 294) | **Le seuil du Monde des Dragons** | Une arche de pierre ouverte sur le vide, au sommet des Hurlevents. Le vent qui en sort est chaud et sent le soufre. Une inscription : « Seuls ceux qui ont surmonté les cinq épreuves peuvent passer. » |
| Côte des Épaves | (6, 208) | **La Fosse Abyssale** | Au bord de la falaise, la mer plonge d'un coup dans un bleu presque noir. Les marins disent que la Fosse n'a pas de fond, et qu'au fond, quelque chose écoute. |
| Temple Enfoui | (268, 498) | **Les Abysses du Silence** | Un escalier qui descend sous le Temple Enfoui. Chaque marche étouffe un peu plus les bruits. Au bout, le silence est total. |
| Temple Enfoui | (262, 490) | **Abysses — la salle des échos muets** | Des bouches de pierre ouvertes sur les murs, toutes muettes. Au sol : « Ici, on ne parle pas. On écoute. » |
| Temple Enfoui | (256, 482) | **Abysses — la galerie des noms** | Des centaines de noms gravés, tous effacés au couteau sauf un : celui d'un prêtre d'Aether, Orvann l'Ancien. |
| Temple Enfoui | (250, 474) | **Abysses — la porte des trois voix** | Une porte sans poignée. Trois cavités dans la pierre : un soleil, un croissant de lune, un cercle brisé. |
| Temple Enfoui | (244, 466) | **Abysses — le sanctuaire du silence** | Une salle ronde où même ton souffle ne fait plus de bruit. Au centre, une silhouette de pierre se tourne vers toi. |
| Îles flottantes d'Aether | (124, 378) | **Ruines — le parvis suspendu** | Un parvis de marbre qui tangue doucement. Des statues brisées montrent toutes la même direction : le cœur des ruines. |
| Îles flottantes d'Aether | (130, 384) | **Ruines — la bibliothèque renversée** | Des étagères au plafond, des livres qui flottent. Un seul est ouvert : « La Couronne d'Aube ne fut pas brisée. Elle fut partagée. » |
| Îles flottantes d'Aether | (136, 390) | **Ruines — l'horloge d'Aether** | Une horloge à quatre aiguilles, arrêtée. Sous le cadran : « Remets le temps dans l'ordre de la Création. » |
| Îles flottantes d'Aether | (142, 396) | **Ruines — la salle du trône vide** | Un trône de lumière, vide. Une couronne fendue est posée dessus, translucide. Un gardien d'Aether s'éveille à ton approche. |

## 8. Ordre de déblocage des missions narratives (d'après les prérequis)

| Mission | Débloquée quand |
|---|---|
| Q001 — Le registre d'Édran | `() => hasStyleAny(G.player) && G.quests.main >= 1` |
| Q002 — Les lanternes éteintes | Q001 |
| Q003 — Ce que Torven a vu | Q001 |
| Q004 — La source amère | Q001 |
| Q005 — Le coffre de Bérick | Q001 |
| Q006 — Les noms du cimetière | Q003 |
| Q007 — La page manquante d'Orlan | Q001 |
| Q008 — Le souffle du roi | Q006, Q002, Q004 |
| Q011 — Le message de Selyne | Q008 |
| Q012 — L'écho des cimes | Q011 |
| Q013 — Les noms sur la borne | Q012 |
| Q014 — Ce qui reste de l'Éclipse | Q013 |
| Q015 — Le cœur qui bat trop vite | Q014 |
| Q016 — Le dernier Veilleur | Q015 |
| Q023 — Le journal de la Fortune grise | `() => sideDoneId('q018')` |
| Q024 — Le chant de la conque | Q023 |
| Q031 — La route du sel | `() => sideDoneId('q027') && sideDoneId('q026')` |
| Q032 — Le péage de fer | Q031 |
| Q035 — La clochette du nid | `() => sideDoneId('q033')` |
| Q036 — Celle qui attend | Q035 |
| Q053 — La sève noire | `() => sideDoneId('q051')` |
| Q054 — Le Sans-Nom | Q053, Q016 |
| Q057 — Les rubans du chêne | Q008, Q003, Q004 |
| Q058 — Le médaillon de Bérick | Q005, Q006 |
| Q037 — Les baleines égarées | `() => sideDoneId('q019')` |
| Q038 — Le col des loups | `() => sideDoneId('q009')` |
| Q039 — Le griffon blessé | `() => sideDoneId('q043')` |
| Q040 — Le lien | Q036, Q037, Q038, Q039 |
| Q055 — Les noms grattés | Q054 |
| Q056 — Le dernier sceau | Q055 |
| Q059 — La carte d'Orlan | Q007 |
| Q060 — Les voix de Vélorne | Q001 |
| Q061 — La dernière garde du fossoyeur | Q058 |
| Q062 — Les trois lumières de Selyne | Q016 |
| Q063 — Les dettes de Bérick | Q058 |
| Q064 — Kaël le chasseur | Q008 |
| Q067 — L'épreuve du givre | Q062 |
| Q068 — L'épreuve des sables | Q067 |
| Q069 — L'épreuve des âmes | Q068 |
| Q070 — L'épreuve du volcan | Q069 |
| Q071 — L'épreuve des astres | Q070 |
| Q072 — Le seuil des dragons | Q071 |
| D01 — Les Abysses du Silence | `() => sideDoneId('q048')` |
| D02 — Les Ruines d'Aether | `() => sideDoneId('q044')` |

