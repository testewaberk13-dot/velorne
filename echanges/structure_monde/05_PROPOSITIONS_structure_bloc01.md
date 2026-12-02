# 05 — PROPOSITIONS de structure (bloc 1)

> **Tout ce fichier est PROPOSITION.** Rien n'est acquis avant ta validation. Chaque proposition dit sur quelles **SOURCES** elle s'appuie : `[jeu]` pour les données du jeu (fichier 02), `[bible]` pour la bible reçue (fichier 01). Je n'ajoute **aucun personnage, lieu ni événement nommé** : quand une proposition a besoin d'un élément qui n'existe pas, je le signale comme trou au lieu de l'inventer.
>
> Je n'ai pas encore écrit le niveau « épisode par épisode » (rythme, cliffhangers, scènes clés). Le squelette P1 décide de l'ordre de tout le reste ; écrire les épisodes avant ta décision sur Q3 et Q4 reviendrait à bâtir sur un ordre peut-être faux. Dès que tu tranches, je développe arc par arc à ce niveau de détail.

---

## P0 — Principe de construction

- **La colonne vertébrale est le jeu ; la bible fournit la chair.**
- L'ordre des régions, les boss, les quêtes Q001-Q072, D01 et D02 et les indices viennent des données.
- Les arcs de la bible gardent leur matière humaine (enquêtes, communautés, dilemmes), mais ils sont **raccrochés** aux quêtes et aux boss existants au lieu de les remplacer.
- Les « monstres uniques » inventés par la bible (Brise-crête, Veilleur des vasières, etc.) deviennent des **chasses facultatives**. Le climax de chaque arc redevient le boss du jeu.

## P1 — Squelette : trois mouvements calés sur l'ordre de difficulté du jeu

S'appuie sur : points de vie des boss et niveaux `SAGA` `[jeu]`, prérequis des missions `[jeu]`, apparition d'Odran après `sagaDone()` `[jeu]`, Arène bâtie après Malvorak `[jeu]`, Kaelor et Varkos libérés à la chute de Malvorak `[jeu]`.

Cet ordre règle d'un coup A1, A5, A8, B6 et B8 du fichier 03, sans rien supprimer de la bible.

### Mouvement I — « Le Sceau noir » (niveaux 1 à 22)

| # | Région | Boss `[jeu]` | Quêtes `[jeu]` | Matière reprise de la bible | Ce que le joueur découvre |
|---|---|---|---|---|---|
| I.1 | Brumeval / Sylvemousse | Grakhul | Q001-Q008 (Q005 et Q007 comprises), quêtes du bourg de Rowan | Arc 1 entier | La brume est un souffle de Nyx « depuis la mort d'Aldaran », réveillé par les sceaux ; cercle brisé sur la souche, la cire et le bouclier ; couronne fendue sur la tombe ; fiole vide : « quelqu'un lui avait donné du courage » |
| I.2 | Désert d'Arkhan | Zahrak (Nadir) | Pillards, écailles ; Q058 et Q063 (Bérick au camp d'Arkhan) | Arc 2 : caravane, eau, borne déplacée, chambre enfouie | « Un étranger lui a offert un sceau » ; « Contre la peur » ; stèle : « On le lui a offert » |
| I.3 | Marais de Grisebrume | Mère Grisebrume (Mère Odile) | Gelées, cristaux | Arc 4 : contamination, carnet, passeur, sentier de Gobo. Le remède inachevé revient à **Grisebrume**, comme dans le jeu | La guérisseuse devenue boss : cabane, pot « pour moi », offrandes du bosquet des noyés, sceau et remède inachevé dans sa main |
| I.4 | Pics de Givrenuit | Kragh (Orélia) | Loups, archers ; **Q011 et Q012** (premiers Veilleurs) | Arc 3 : col, cloche, signaux sabotés, refuge | Sceau « comme une médaille offerte » ; sentinelle au soleil levant de la Couronne d'Aube ; premier souffle de Nyx hors de Brumeval (belvédère) |
| I.5 | Côte des Épaves | Capitaine Morne (Nyméa) | Q017, Q018, Q023 | Arc 6 : sauvetages, manifestes, capitaine capturé | Caisse vide au cercle brisé ; Morne « refusait de mourir » ; piste vers Maelor (fjord) |
| I.6 | Cratère de Cendrefeu | Ignaroth (Kaïra) | Salamandres, cendres | Arc 5 : conduites, accident caché de Dorn, Ember, pièce étrangère | Enclume brisée « le jour où il a accepté le sceau » ; Terres Brûlées ; les armées de Malvorak perdent leur acier |
| I.7 | Plaines d'Or | Bralok (Samir) | Q025, Q026 | Arc 8 : comptes, familles, relais, double saisie | Mini-couronne de métal fendue cachée sous la couronne de paille |
| I.8 | Forêt de Cristal | Lumenor (Aelion) | Q041, Q042 | Arc 9 : balises, fragments-souvenirs, prismes | Éclat en forme de couronne fendue ; cercle des sylphes (quatre notes) ; « l'onde de la Couronne » a cristallisé la forêt |
| I.9 | **Citadelle de Malvorak** | Malvorak (Esprit d'Aldaran) | Chevaliers déchus | Arc 13 sans Kaelor guide (il n'est libéré qu'à la chute) ; Échos, archives, Esprit d'Aldaran | **« Je n'étais… que le premier… à dire oui… »** : la question qui lance tout le reste |

**Fin du mouvement I (cliffhanger proposé) :** la victoire est réelle (les quatre sceaux sont brisés, la Citadelle tombe), mais la dernière phrase de Malvorak renverse tout : il y en a eu d'autres après lui. Maître Odran arrive à Brumeval (`sagaDone`), et Kaelor, Varkos et l'Arène des Échos deviennent possibles.

### Mouvement II — « Le monde après Malvorak » (niveaux 22 à 60 environ)

| # | Région | Boss `[jeu]` | Quêtes `[jeu]` | Matière reprise de la bible | Ce que le joueur découvre |
|---|---|---|---|---|---|
| II.1 | Plaines d'Or, Arène des Échos | (souvenirs des boss) | Défis de Theryn et d'Iséria | Arc 12 (tournoi, rival, fragment volé), désormais **après** Malvorak, comme le dit le jeu | Les peuples se rassemblent ; le fragment de couronne attire des convoitises |
| II.2 | Jungle Sangvert | Ssyrath (Vaëlys) | Q033-Q036 (panthères), Q034 | Arc 10 : sentiers, cueilleurs, pièges | Clochette bouchée à la cire noire ; « les bêtes perdent la raison » (arc `a5`) |
| II.3 | Oasis des Mirages | Azhar (Ilyane) | Q027, Q028, **Q031** (Kharim) | Arc 11 : canaux, registre, mirage, caravansérail | Lampe : « **prisonnier d'Aether, libéré par Nyx** », premier doute sur la morale des deux puissances |
| II.4 | Monts de Fer | Gorvak (Haldor) | Q029, Q030, **Q032** (Collecteur) | Fin de l'arc 12 (sceau-rivet) | Un sceau peut être un rivet dans un cœur de fer ; faux péage au nom de Haldor |
| II.5 | Hurlevents | Skald (Ysold) | Q009, Q010, Q038 | — (aucune matière de la bible) | Harpe du vent : « la voix du premier des Quatre Veilleurs » ; seuil du Monde des Dragons visible mais fermé |
| II.6 | Vallée des Ombres | Vaelor (Morwen) | Q049, Q050, **Q013, Q014** | Arc 14 : Pacte des peuples libres, trahison, borne du Voile | « Il m'a promis de me rendre mon nom… » ; l'autel où **l'Éclipse a commencé** porte le cercle brisé de la souche de Brumeval |
| II.7 | Fjord des Baleines | Hrafn (Maelor) | Q019, Q020, Q037 | — | Coffret vide au cercle brisé ; Maelor achetait la cargaison de Morne |
| II.8 | Archipel des Sirènes | Nérissa (Vess) | Q021, Q022, Q024 | Arc 7 : chant, courants, filets, conseil des îles | Conque scellée de cire noire ; le chant continue seul |
| II.9 | Îles d'Aether | Séraphel (Eshara) | Q043, Q044, Q039, **D02** | — | « La Couronne d'Aube ne fut pas brisée. Elle fut partagée. » ; le gardien désigne l'île noire au sud-est |
| — | Fil `a5` | — | **Q040 « Le lien »** | — | Panthères, baleines, loups, griffon : comprendre plutôt que tuer |

**Fin du mouvement II (cliffhanger proposé) :** l'île noire désignée par Séraphel est l'Île du Néant, d'où le griffon de Q039 est revenu blessé.

### Mouvement III — « Les origines » (niveaux 60 à 90)

| # | Région | Boss `[jeu]` | Quêtes `[jeu]` | Matière reprise de la bible | Ce que le joueur découvre |
|---|---|---|---|---|---|
| III.1 | Terres Corrompues | Nyrathos (Drazek) | Q051, Q052, **Q053-Q056** | — | Le Sans-Nom : noms grattés, crypte ; **« Les sceaux noirs sont forgés sur l'Île du Néant. Le forgeron y travaille encore. »** |
| III.2 | Mines de Mithral | Durgrim (Brann) | Q045, Q046 | — | Sceau dans un poing de pierre |
| III.3 | Cavernes de Lave | Pyrrhos (Iska) | Q065, Q066, **Q015, Q016** | — | Le dernier Veilleur ; la fournaise endormie porte **la même couronne fendue que la tombe de Brumeval** |
| III.4 | Temple Enfoui | L'Oracle (Orvann) | Q047, Q048, **D01** | — | « Le Sans-Nom m'a demandé l'avenir. Je le lui ai donné. » ; fresque des deux puissances ; galerie des noms (seul reste Orvann l'Ancien) ; porte des trois voix (soleil, croissant, cercle brisé) |
| III.5 | Glaçâme, Sable Rouge, Forêt Astrale | — | **Q062** (après Q016) | Arc 15, première moitié | Les trois lumières |
| III.6 | Cinq épreuves | — | **Q067-Q072** (Odran) : givre, Sable Rouge, Marais des Âmes, Volcan Endormi, Forêt Astrale | Arc 15, seconde moitié | Maîtrise ; seuil des Hurlevents ouvert |
| III.7 | Monde des Dragons | — | `DRAGON_Q` | Arc 16 | Mémoires contradictoires |
| III.8 | Arc final | — | — | Arc 17 (ses « propositions validées » restent à confirmer, Q1) | Le choix du monde ; retour à Brumeval |

**Fils longs qui traversent les trois mouvements `[jeu]` :**
- les Veilleurs, de Q011 (niveau 14) à Q016 (niveau 74) ;
- Bérick : Q005 → Q058 → Q063 ;
- Néria : Q006 → Q061, puis Néria voyageuse ;
- Orlan : Q007 → Q059 ;
- Édran : Q001 → Q060, la chronique des quatre gardiens ;
- Selyne : Q008 → Q062 ;
- Kaël : Q064.

---

## P2 — Le fil des Veilleurs comme fil long

S'appuie sur : Q011 à Q016, harpe du vent, belvédère, autel renversé, fournaise endormie `[jeu]`.

- Les quatre souffles de Nyx accrochés au monde, plus celui de Brumeval, forment le **mystère long**. Le joueur en visite un tous les 15 à 20 niveaux.
- Chaque visite fait monter la même question : *pourquoi Nyx a-t-il laissé des souffles là où l'Éclipse a frappé ?*
- **Écho entre régions :** le souffle de Brumeval est le premier vaincu (Q008) ; celui de la fournaise, le dernier (Q016). La fournaise porte **la même couronne fendue** que la tombe sans nom de Brumeval. Le joueur comprend que le début et la fin du fil se répondent.
- **Trou :** Q011 au niveau 14 aux Hurlevents (C8). Deux lectures possibles, à toi de choisir (Q5) :
  - a. Q011 est un voyage d'appel : le héros rencontre Ysold, apprend l'existence des quatre lieux, mais Skald et la région restent à faire plus tard ;
  - b. le niveau de Q011 est à revoir (c'est une décision de système, donc la tienne).

## P3 — Le motif du don

S'appuie sur : Grakhul, Zahrak, la stèle du mirage, Kragh, Ignaroth, Malvorak, Vaelor `[jeu]`.

- Tous les porteurs de sceau ont **reçu** quelque chose qui répondait à une peur ou à un manque :
  - le courage (Grakhul) ;
  - « Contre la peur » (Zahrak) ;
  - une médaille (Kragh) ;
  - un sceau accepté (Ignaroth) ;
  - un nom rendu (Vaelor) ;
  - un « oui » (Malvorak).
- **Progression de découverte proposée :** le joueur ramasse ces phrases une à une dans les mouvements I et II, sans que personne ne les relie. Édran (Q060, la chronique des quatre gardiens) est le premier à les poser côte à côte, et le joueur voit le motif apparaître de lui-même. La bible le demande d'ailleurs : pas de PNJ omniscient, une révélation préparée par plusieurs indices.
- **Interdit :** dire *qui* offre. L'arc 17 de la bible garde ce point À ARBITRER, et je le garde aussi.

## P4 — Le motif des noms effacés

S'appuie sur : la borne d'Arkhan grattée, Q055, la crypte du dernier bastion, la galerie des noms, la tombe sans nom, Vaelor `[jeu]`.

- **Proposition d'écho :** la borne grattée au couteau, vue dès la première heure de jeu à Brumeval, est relue au mouvement III quand Morwen explique que le Sans-Nom gratte un nom partout où il passe.
- Le joueur se souvient alors d'un détail de l'arc 1 qu'il croyait anodin.
- **Je ne décide pas** si c'est réellement une trace du Sans-Nom (Q12). Q055 dit que Morwen « pense » qu'il s'agit toujours du même nom, alors que sur la borne c'est un nom de lieu qui est gratté.

## P5 — Le motif de la couronne fendue

S'appuie sur : la tombe sans nom, le médaillon (famille gardienne d'une tombe à Brumeval), Bralok, Lumenor, la fournaise endormie, le trône d'Aether, la sentinelle et la bannière au soleil levant, « partagée » contre « brisée » `[jeu]` ; arc 17, « une mémoire, pas un sceptre » `[bible]`.

- **Ordre de découverte proposé :**
  1. la tombe (I.1) ;
  2. le médaillon de Bérick (interlude Brumeval) ;
  3. Bralok (I.7) ;
  4. Lumenor (I.8) ;
  5. Aether, avec « partagée » (II.9) ;
  6. la fournaise, qui renvoie à Brumeval (III.3) ;
  7. le Monde des Dragons (arc 16) ;
  8. l'arc final.
- **Eryndor**, « elfe des premiers âges » qui « a vu la Couronne d'Aube briller », est le témoin naturel à consulter à chaque fragment, puisqu'il vit à Brumeval. Il n'est utilisé ni par le jeu ni par la bible au-delà de sa récompense de collection. Sa *parole* reste à écrire avec toi (Q16).

## P6 — Le motif du cercle brisé

S'appuie sur : la souche, la cire du camp de Grakhul, le bouclier, la caisse de Morne, le coffret de Hrafn, la lampe d'Azhar, l'autel renversé (début de l'Éclipse), la porte des trois voix `[jeu]`.

- La bible a raison de ne pas en faire une signature automatique de faction.
- **Proposition :** sa *dernière* apparition sur la porte des trois voix (soleil, croissant, cercle brisé), dans les Abysses (D01), est le moment où le joueur comprend que le cercle brisé est **une troisième « voix »** à côté de deux autres symboles, ce qui en fait une question et non une marque de bande.
- La signification reste à toi (Q17).

## P7 — Place des PNJ dans le fil central (première passe)

Détail complet des 96 PNJ dans `04_PNJ_place_dans_l_histoire.md` (colonnes SOURCE). Ci-dessous, les fonctions que je propose. Les PNJ non cités gardent leur rôle de service : je ne leur invente pas de place sans ton accord.

**Fil conducteur (présents d'un bout à l'autre)**
- **Édran** : le *témoin de vérité* (Q001 → Q060). Il reçoit les preuves de chaque mouvement et compose la chronique. Moments clés : registre (I.1), chronique des quatre gardiens (fin du mouvement I), dossier comparé (mouvement III).
- **Selyne** : la *boussole* (Q008 → Q011 → Q062). Elle ouvre le fil des Veilleurs puis celui des trois lumières, toujours de façon fragmentaire.
- **Néria** puis **Néria voyageuse** : le *deuil* (Q006 → Q061). Fil personnel sur son père, qui revient à la Côte (I.5) quand elle voyage.
- **Bérick** : la *lignée gardienne* (Q005 → Q058 → Q063). Sa famille gardait une tombe à Brumeval : le lien vivant avec la couronne fendue.
- **Orlan** : la *carte du voyage* (Q007 → Q059). Chaque région découverte s'ajoute à sa carte ; il ferme l'arc 1 (comme le propose la bible) et donne le dernier plan du jeu.
- **Théobald** : la *mémoire civique*. Il donne la mesure humaine au retour à Brumeval entre chaque mouvement.
- **Maître Odran** : l'*épreuve*, à partir de la fin du mouvement I seulement.
- **Eryndor** : le *témoin des premiers âges*, consulté sur la Couronne (P5).

**Voix régionales : une par région, celle qui ouvre l'arc**
- Ce sont les chefs de saga et de refuge du jeu : Nadir, Mère Odile, Orélia, Nyméa, Kaïra, Samir, Aelion, Esprit d'Aldaran, Vaëlys, Ilyane, Haldor, Ysold, Morwen, Maelor, Vess, Eshara, Drazek, Brann, Iska, Orvann, plus Rowan pour le bourg.
- Chacun donne la quête de boss de sa région `[jeu]` et porte la question de son arc : de quoi ce lieu a-t-il eu peur, qu'a-t-on offert à son boss ?

**Gardiens des Veilleurs (fil P2)**
- Ysold (1er lieu), Orélia (2e), Morwen (3e), Iska (4e et dernier).
- Ils ne se connaissent pas, sauf indice dans le jeu. Leur point commun est découvert par le joueur.

**Après Malvorak (ne peuvent apparaître qu'au mouvement II)**
- Kaelor (rachat face aux échos), Theryn (Arène des Échos), Varkos (forge des légendes) `[jeu]`.

**Arc personnel du « lien » avec les bêtes (`a5`)**
- Rhogar (Q035), Vaëlys (Q036, Q040), Olyss (Q037), Eirik (Q038), Luthen (Q039).

**Rôles de la bible à reconsidérer**
- Pour les 16 PNJ du tableau B1 (fichier 03), je propose de **garder la scène écrite par la bible mais de la confier au bon métier**.
- Exemple : à Cendrefeu, l'« apprenti impulsif » ne peut pas être Ember, maître runique. La scène peut rester, mais il faut soit un apprenti sans nom (figurant), soit garder Ember en assumant son changement de rôle.
- Je ne choisis pas : Q8.

## P8 — Chronologie des origines (seulement ce que le jeu permet)

| Époque | Fait `[jeu]` |
|---|---|
| Il y a environ mille ans | Vélorne est un seul royaume sous la Couronne d'Aube (Chronique I) ; la Citadelle est une forteresse de la Couronne (bannière) |
| L'Éclipse des Cent Nuits | Commence à l'autel renversé (Q014) ; la Couronne « brisée » (Chronique II) ou « partagée » (Aether) ; le Sable Rouge boit le sang d'une armée ; les tenants de la stèle de Brumeval tiennent cent nuits |
| Mort d'Aldaran | Le dernier roi meurt en défendant Brumeval (Chronique III) ; un souffle de Nyx reste sous le cimetière (Q008) |
| Ensuite | Malvorak dit « oui » le premier ; les sceaux sont forgés sur l'Île du Néant (Q056) et offerts aux gardiens |
| Arrivée de Grakhul | Les sceaux traversent la forêt et réveillent le souffle ; la brume monte (arc `a1`, Q008) ; « l'an 201 », le mariage de Torven et Liora est reporté (Q057) |
| Début du jeu | Le héros arrive à Brumeval |

**Trous de chronologie :**
- la durée entre l'Éclipse et la mort d'Aldaran ;
- l'origine du calendrier de « l'an 201 » ;
- la date du « oui » de Malvorak ;
- l'âge d'Eryndor (Q18).
