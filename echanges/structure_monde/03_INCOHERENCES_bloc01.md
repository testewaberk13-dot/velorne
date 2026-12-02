# 03 — Incohérences et trous détectés (bloc 1 contre la source du jeu)

> **Méthode.** Chaque point compare la bible (bloc 1) aux données du jeu (`godot/data/brut/*.json`, extrait dans `02_SOURCE_canon_du_jeu.md`) et au catalogue des PNJ. Les citations du jeu sont recopiées telles quelles. Je ne tranche rien : chaque point renvoie à une question du fichier 06.
>
> Gravité : 🔴 structure (change l'ordre ou le contenu des arcs) · 🟠 personnage ou rôle · 🟡 détail ou formulation.

## A. Ordre de la saga

**🔴 A1 — L'ordre des régions de la bible contredit l'ordre des sceaux du jeu.**
- **Jeu :** `SEAL_KEYS` = désert → marais → neige → volcan, niveaux 6, 10, 14 et 18, puis la Citadelle au niveau 22.
- **Bible :** Arkhan (arc 2) → **Givrenuit (arc 3)** → **Grisebrume (arc 4)** → Cendrefeu (arc 5).
- Le marais et les cimes sont donc inversés. → Q3.

**🔴 A2 — Les quatre boss porteurs de sceau de la trame principale ne sont jamais affrontés dans les arcs 2 à 5.**
- **Jeu :** la trame `main` est « l'éveil, Grakhul, les quatre gardiens et la Citadelle de Malvorak ». Chaque chef de saga envoie tuer son boss :
  - Zahrak au désert ;
  - Mère Grisebrume au marais ;
  - Kragh aux cimes ;
  - Ignaroth au cratère.
- **Bible :**
  - Arc 2 : Zahrak est absent.
  - Arc 3 : Kragh est absent.
  - Arc 4 : Mère Grisebrume est absente ; la bible donne à Mère Odile le « remède inachevé », qui dans le jeu appartient à Grisebrume (« Grisebrume serrait dans sa main un sceau noir et un remède inachevé »).
  - Arc 5 : Ignaroth n'est qu'une rumeur.
- À leur place, la bible invente des « monstres uniques » : Bête des dunes rouges, Brise-crête, Veilleur des vasières, Fendeur de basalte. → Q4.

**🔴 A3 — Même remplacement pour les boss régionaux des arcs 6 à 11.**

| Arc | Boss de la région (jeu) | Bible |
|---|---|---|
| 6 Côte | Capitaine Morne (Q018, Q023) | « Croc-de-marée » ; Morne absent |
| 7 Archipel | Nérissa (Q022, Q024) | créature marine sans nom ; Nérissa absente |
| 8 Plaines | Bralok (Q026) | bête des herbes hautes ; Bralok absent |
| 9 Cristal | Lumenor (Q042) | créature de verre ; Lumenor cité seulement à l'arc 12 comme s'il était connu |
| 10 Jungle | Ssyrath (Q034) | prédateur territorial ; Ssyrath absente |
| 11 Oasis | Azhar (Q028) | monstre des dunes ; Azhar cité seulement à l'arc 16 |

→ Q4.

**🔴 A4 — La quête des Quatre Veilleurs (Q011 à Q016) a disparu.**
- **Jeu :** juste après Q008, Selyne envoie le héros à Ysold (Hurlevents). Viennent ensuite :
  - Orélia, avec le souffle du belvédère ;
  - Morwen, à la borne puis à l'autel où l'Éclipse a commencé ;
  - Iska, au cœur battant puis à la fournaise endormie (« Le dernier Veilleur »).
- **Jeu :** Q062 (les trois lumières) ne s'ouvre qu'après **Q016**.
- **Bible :** aucune de ces quêtes. Ysold et Iska n'apparaissent pas. La bible fait arriver les trois lumières à l'arc 14, après le Pacte.
- Elle déclare aussi inconnu « le rapport entre Gardiens, Veilleurs et souffles », alors que le jeu en donne une partie (voir C1). → Q5.

**🔴 A5 — Le tournoi à l'Arène des Échos (arc 12) tombe avant la chute de Malvorak (arc 13).**
- **Jeu :** Theryn « a bâti l'Arène des Échos **après la chute de Malvorak** : on y affronte le souvenir des grands boss ».
- La bible note elle-même que cette construction « reste à confirmer ». La source la confirme, ce qui crée une contradiction de chronologie. → Q6.

**🔴 A6 — Deux tables des arcs contradictoires dans le même document.**
- La table du début (v0.2) compte **12 arcs** : tournoi = 7, Citadelle = 8, Pacte = 9, épreuves = 10, Dragons = 11, Premier Souffle = 12.
- Le corps en compte **17**.
- L'arc 17 renvoie aux « arcs 8 et 13 » pour Aldaran : le 8 vient de l'ancienne numérotation (Citadelle), le 13 de la nouvelle. → Q2.

**🔴 A8 — L'ordre de difficulté du jeu place Malvorak au milieu, pas à la fin des régions.**
- Points de vie des 21 boss dans les données, du plus faible au plus fort : Grakhul 1 100 → Zahrak 3 200 → Grisebrume 5 200 → Kragh 7 600 → Morne 9 000 → Ignaroth 10 500 → Bralok 11 500 → Lumenor 14 500 → **Malvorak 16 000** → Ssyrath 16 500 → Azhar 17 500 → Gorvak 21 000 → Skald 24 000 → Vaelor 27 000 → Hrafn 30 000 → **Nérissa 33 000** → Séraphel 36 000 → Nyrathos 40 000 → Durgrim 44 000 → Pyrrhos 48 000 → Oracle 52 000.
- La Citadelle (niveau 22 dans `SAGA`) vient donc après Côte, Plaines et Cristal, mais **avant** Jungle, Oasis, Monts, Hurlevents, Ombres, Fjord, Archipel, Aether, Terres Corrompues, Mines, Lave et Temple.
- **Bible :** Malvorak tombe à l'arc 13, après Jungle et Oasis. L'Archipel (avant-dernier palier de la mer) arrive dès l'arc 7. → Q3.

**🟠 A7 — Des régions du jeu n'ont pas d'arc.**
- **Sans arc :** Monts de Fer (Gorvak, Haldor, le Collecteur Q032), Hurlevents (Skald Q010), Fjord (Hrafn Q020, Olyss Q037), Îles d'Aether (Séraphel Q044, D02), Terres Corrompues (Nyrathos Q052, Sans-Nom Q053 à Q056), Mines (Durgrim Q046), Cavernes de Lave (Pyrrhos Q066), Temple Enfoui (Oracle Q048, D01).
- **À peine touchées (arc 14) :** Hurlevents et Vallée des Ombres (Vaelor Q050).
- La bible le reconnaît (« les régions restantes ne doivent pas automatiquement devenir des arcs »), mais les quêtes du jeu de ces régions n'ont aucune place. → Q7.

## B. Personnages

**🟠 B1 — Des rôles donnés par la bible contredisent le catalogue.**

| PNJ | Catalogue (SOURCE) | Bible |
|---|---|---|
| Tavik | colporteur (boutique) | gardien de la cloche |
| Yrsa | dresseuse de lynx (écurie) | gardienne du passage |
| Orélia | veilleuse des cimes, cheffe de saga (Kragh) | pisteuse |
| Brin | alchimiste | réparateur de passerelles |
| Mère Odile | guérisseuse, cheffe de saga (Grisebrume) | cache un remède |
| Kaïra | gardienne de la forge, cheffe de saga (Ignaroth) | responsable sécurité |
| Pyra | marchande | technicienne des conduites |
| Ember | maître runique | apprenti impulsif |
| Corven | marin (boutique) | répare les navires |
| Sira | charpentière (forge) | vigie |
| Aelion | archéologue, chef de refuge | gardien du sentier |
| Rhogar | herboriste | chef des patrouilles |
| Oraz | dresseur de bêtes (bestiaire) | opposant |
| Zaïra | marchande | gère l'eau |
| Theryn | maître de l'Arène (qu'il a bâtie) | détenteur d'une carte falsifiée |
| Iséria | oracle des défis | organisatrice du tournoi (proche) |

Détail dans `04_PNJ_place_dans_l_histoire.md`. → Q8.

**🟠 B2 — Des donneurs de missions du jeu sont absents de la bible.**
- Ysold (Q011), Iska (Q015, Q016), Haldor (Q032), Olyss (Q037), Eirik (Q038), Luthen (Q039), Nyra (Q053), Drazek (Q054, Q056), Orvann (D01), Eshara (D02), Kaël (Q064).
- Ces PNJ aussi : Maelor, Ulrik Braisefer, Délian, Caldris, Freya, Varn, Brann, Sareth, Amon, Veyra, Varkos, Eolan, Althéa.

**🟡 B3 — « Maëlle / Maëlys » n'est pas une ambiguïté.**
- La bible demande d'arbitrer. Le jeu a **deux PNJ distincts** :
  - « Maëlle la marchande » ;
  - « Maëlys l'artisane », donneuse de Q002 (« Maëlys, qui les fabrique »).
- Seul point réel : dans le village Godot, l'habitante « maelys » tient le discours d'une marchande (« Pommes, épices, fil de laine »). → Q9.

**🟡 B4 — « Isolde » est sourcée, mais comme mage.**
- Le catalogue a « Isolde la mage » (Brumeval), et la bible l'emploie correctement.
- Ta consigne interdit « Isolde la tisserande », qui n'existe pas. Je n'emploierai que la mage.

**🟡 B5 — Où est l'âme d'Aldaran : à Brumeval ou à la Citadelle ?**
- Chronique III : Aldaran « mourut en défendant Brumeval. On raconte que son âme garde encore le vieux cimetière ».
- Le PNJ « Esprit d'Aldaran » se trouve à la **Citadelle**, chef de la saga finale (« Les chevaliers démons étaient mes soldats »).
- La bible place Aldaran à la Citadelle (arc 13) sans relever la tension. → Q10.

**🟡 B6 — Maître Odran est bien tardif.**
- Il apparaît quand `sagaDone()`, c'est-à-dire après la trame principale.
- La bible le place correctement à l'arc 15, après Malvorak (arc 13).
- Mais Q062 ne demande que Q016 : dans le jeu, les trois lumières peuvent précéder Malvorak. Seul Odran l'attend.

**🔴 B8 — Kaelor ne peut pas guider le groupe vers la Citadelle avant la chute de Malvorak.**
- **Jeu (fiche Kaelor) :** « Ancien chevalier de Malvorak, **libéré à sa chute**. Il veut affronter les échos de ses anciens maîtres pour se racheter. »
- **Bible, arc 13 :** il guide le joueur jusqu'à la Citadelle, *avant* le combat contre Malvorak.
- Dans le jeu, Kaelor n'existe comme allié qu'**après** Malvorak, comme Varkos (« réveillé par la chute de Malvorak ») et Theryn (Arène bâtie après la chute). → Q6.

**🟡 B9 — Liora : petite-fille et mariage.**
- Miri est la « petite-fille de Liora » (fiche Miri), alors que le mariage de Torven et Liora (Q057) est présenté comme une union longtemps reportée.
- Ce n'est pas impossible (veuvage, remariage tardif), mais ni la bible ni le jeu ne l'expliquent. → Q15.

**🟡 B7 — Les pièces du jeu de l'arc 1 sont incomplètes dans la bible.**
- Q005 (coffre de Bérick) n'est jamais traitée comme mission ; le coffre apparaît seulement au chapitre 6.
- Q007 (page manquante d'Orlan) est absente.
- Q059, Q060, Q063 et Q064 (suites personnelles) ne sont pas placées.

## C. Lore que la bible déclare inconnu alors que le jeu en donne une partie

**🔴 C1 — Veilleurs et souffles.**
- Arc `a2` : « Quatre gardiens veillent sur les marches du monde. Le premier se trouve aux Hurlevents. »
- Q011 : Ysold garde « le premier des quatre lieux où un souffle de Nyx s'est accroché au monde ».
- Q016 : « Le dernier souffle de Nyx dort à la fournaise endormie ».
- Les quatre lieux sont donc dans le jeu : harpe du vent (Hurlevents), belvédère des cimes, autel renversé (Ombres), fournaise endormie (Lave).
- Le cercle de la brume de Brumeval est un cinquième souffle (Q008).
- **Ambiguïté réelle du jeu :** l'arc `a2` dit « quatre gardiens » pour parler des Veilleurs, alors que la trame `main` appelle aussi « quatre gardiens » les porteurs de sceau. → Q5.

**🔴 C2 — Origine des sceaux.**
- Q056 : « Les sceaux noirs sont forgés sur l'Île du Néant. Le forgeron y travaille encore. »
- Le dernier gardien d'Aether « désigne l'île noire au sud-est ». L'Île du Néant est au sud-est des îles d'Aether (182, 424), et le griffon de Q039 en revient blessé.
- La bible ne cite jamais l'Île du Néant et place la note sur l'île noire à la Côte (arc 6). → Q11.

**🟠 C3 — Le sceau est toujours offert.**
- Grakhul : « quelqu'un lui avait donné du courage en bouteille ».
- Zahrak : « depuis qu'un étranger lui a offert un sceau noir » ; dans son turban : « Contre la peur » ; stèle du mirage : « Zahrak n'a pas pris le sceau. On le lui a offert. »
- Kragh : « comme une médaille offerte ».
- Ignaroth : « le jour où il a accepté le sceau ».
- Malvorak : « le premier à dire oui ». Vaelor : « Il m'a promis de me rendre mon nom ».
- La bible traite ces phrases une par une, sans montrer le motif du don qui les relie (voir proposition P3).

**🟠 C4 — Noms grattés.**
- Q055 : « Partout où le Sans-Nom passe, un nom est gratté au couteau. Morwen pense que c'est toujours le même. »
- Le jeu montre aussi : la crypte du dernier bastion (même nom gratté), la galerie des noms des Abysses (tous effacés sauf Orvann l'Ancien) et la tombe sans nom.
- La borne de l'arc 1 porte « Arkhan » gratté au couteau. La bible n'y voit qu'une introduction au désert (voir P4 et Q12).

**🟡 C5 — La Couronne : brisée ou partagée ?**
- Chronique II : l'Éclipse « brisa la couronne » ; ses éclats devinrent les armes de rang S (Chronique VI).
- Bibliothèque d'Aether : « La Couronne d'Aube ne fut pas brisée. Elle fut partagée. »
- C'est une contradiction voulue ou à trancher. La lecture de l'arc 17 (« mémoire et relation entre peuples ») va dans le sens de « partagée ». → Q13.

**🟡 C6 — Le médaillon de Bérick.**
- Q058 : sa famille « gardait une tombe à Brumeval ».
- La bible traite le médaillon comme un objet trouvé dont il ignore l'origine (scène G), ce qui contredit ce lien familial écrit dans le jeu. → Q14.

**🟠 C7 — Un témoin vivant de la Couronne d'Aube est ignoré.**
- Eryndor, « elfe des premiers âges » (Brumeval) : « Il a vu la Couronne d'Aube briller. »
- C'est le seul témoin direct de l'époque de la Couronne dans tout le catalogue. La bible ne le cite jamais, et cherche pourtant pendant 17 arcs ce qu'était la Couronne. → Q16.

**🟡 C8 — Q011 et le niveau des Hurlevents.**
- Q011 (niveau 14) envoie le héros aux Hurlevents.
- Or le boss des Hurlevents (Skald, 24 000 PV) est le 13e boss sur 21 par ordre de difficulté.
- La première étape du fil des Veilleurs se trouve donc dans une région prévue pour beaucoup plus tard. Ce point est interne au jeu, pas à la bible. → Q5.

## D. Statut de l'arc 17

**🔴 D1 — Arc 17 : des propositions dites « validées » que je ne peux pas vérifier.**
- Huit propositions de l'arc 17 sont dites « validées dans cette conversation » : conversation absente de mes fichiers et du projet.
- Le texte précise aussi que l'arc 17 est une reconstruction, l'original des 60 unités n'étant pas disponible.
- Tant que tu ne confirmes pas, je les traite comme PROPOSITIONS. → Q1.

## E. Points sans incohérence, à garder tels quels

- **Lieux de l'arc 1 :** les lieux, leurs coordonnées et leurs textes correspondent exactement au jeu.
- **Citations reprises :** la réplique de Théobald après Q008, Malvorak et Vaelor sont exactes.
- **Glaçâme, Sable Rouge, Forêt Astrale :** ce sont bien des lieux du jeu (Pics de Givrenuit, Désert d'Arkhan, Forêt de Cristal).
- **Épreuves :** Q067 à Q072 suivent l'ordre du jeu.
- **Cinq épreuves :** la bible ne précise pas leurs lieux. Le jeu les place : givre, Sable Rouge, Marais des Âmes, Volcan Endormi (aux Monts de Fer, pas à Cendrefeu), Forêt Astrale.
- **Seuil du Monde des Dragons :** il est aux Hurlevents dans le jeu, et la bible y fait passer l'arc 14.
