# Structure de la saga — les 17 arcs

> **Référence :** la Bible scénaristique. Cette structure la suit dans son ordre (décision du créateur du 02/12/2026).
>
> **Intégration du jeu :** les éléments de jeu3d qui ne contredisent pas la Bible sont gardés. C'est le cas des boss régionaux, des quêtes Q001 à Q072, D01 et D02, des indices et des lieux. Choix noté dans `CHOIX_A_VALIDER.md` n° 93.
>
> **Marques :** `bible` = Bible ; `jeu3d` = données du jeu ; `claude` = proposition de raccord, à relire.

## Fil central (une phrase par arc)

| Arc | Titre | Région | Ce que le joueur gagne | Question qu'il emporte |
|---|---|---|---|---|
| 1 | Les jours de Brumeval | Forêt de Sylvemousse | Une place dans une communauté ; le souffle de Nyx est apaisé | Qui a donné du courage en bouteille à Grakhul ? |
| 2 | Les sables qui se souviennent | Désert d'Arkhan | Enquêter, négocier, voyager | Qui récupère les relevés de fouille ? |
| 3 | Le col des serments | Pics de Givrenuit | Coordonner et protéger un groupe | Qui paie pour retarder les cols ? |
| 4 | La brume des dettes | Marais de Grisebrume | Établir une chaîne de preuves sans briser une communauté | Où vont les caisses ? |
| 5 | Le cœur qui brûle | Cratère de Cendrefeu | Distinguer justice, vengeance et réparation | D'où vient la pièce réparée ? |
| 6 | Les épaves n'ont pas oublié | Côte des Épaves | Une confiance qui se vérifie ; l'île noire au sud-est | Qui est l'associé absent ? |
| 7 | Les voix sous les vagues | Archipel des Sirènes | Secours et route cartographiée | D'où vient le chant ? |
| 8 | L'or n'efface pas les dettes | Plaines d'Or | Des comptes justes, un registre commun | Qui a falsifié la carte ? |
| 9 | Le reflet qui se brise | Forêt de Cristal | Les limites de l'interprétation ; le panneau des deux puissances | Que montre la partie brisée du panneau ? |
| 10 | La jungle ne pardonne pas l'orgueil | Jungle Sangvert | Écouter ceux qui vivent quelque part | Quelle « veille », quel « passage » ? |
| 11 | Les mirages ont une mémoire | Oasis des Mirages | Des archives ouvertes à tous | Quelle route a été effacée des cartes ? |
| 12 | Le tournoi des peuples libres | Plaines d'Or, Cristal, Monts de Fer | Un rival, un fragment de couronne, un sceau-rivet | Qui a volé le fragment ? |
| 13 | La Citadelle de Malvorak | Citadelle | La chute de Malvorak | « Je n'étais… que le premier… à dire oui… » |
| 14 | Le Pacte des peuples libres | Vallée des Ombres, Hurlevents | Une alliance fragile mais réelle | « Il m'a promis de me rendre mon nom… » |
| 15 | Les trois lumières et les cinq épreuves | Glaçâme, Sable Rouge, Forêt Astrale ; lieux des épreuves | La maîtrise ; le seuil s'ouvre | Que trouvera-t-on au-delà ? |
| 16 | Le Monde des Dragons | Monde des Dragons | Des mémoires contradictoires réunies | La vérité est proche, mais pas encore dite |
| 17 | Le Premier Souffle | Tout Vélorne, retour à Brumeval | Le choix du monde | — (conclusion définitive, aucun arc 18) |

## Les trois dragons légendaires (décision du créateur, 02/12)
- Boss 022 Varkharys (arc 15, débloque l'épreuve du volcan), 023 Néragor (arc 15, débloque le seuil) et 024 Tharz'ul (arc 16, débloque les trois clans). Quêtes secondaires obligatoires données par Maître Odran. Détail et points à trancher : `DRAGONS_LEGENDAIRES.md` (PROPOSITION).
- La région du Monde des Dragons (arc 16) est construite : `MONDE_DES_DRAGONS.md`.

## Les arcs en détail

Pour chaque arc :
- **Entrée** et **sortie** : les drapeaux de `godot/data/narratif/saga.json` (`arcNN_termine`).
- **Boss du jeu** : intégré au fil de l'arc, en plus de la chasse proposée par la Bible.
- **Révélations** : seulement ce que la Bible autorise à ce moment.

### Arc 1 — Les jours de Brumeval — **construit (N1)**

- **Détail :** `arcs/arc01_les_jours_de_brumeval.md`.
- **Entrée :** début du jeu, après le tutoriel du village. **Sortie :** quête « La route d'Arkhan » (A1-FIN) → `arc01_termine`.
- **Boss :** Grakhul `jeu3d`. Le souffle du cercle de la brume (Q008) est une manifestation locale, pas le grand antagoniste `bible`.
- **Révélé :** après Q008 seulement, la brume est un souffle de Nyx resté depuis la mort d'Aldaran `jeu3d` + `bible`.
- **Gardé :** l'identité de celui qui a donné le courage à Grakhul ; le sens de la couronne fendue.

### Arc 2 — Les sables qui se souviennent — **construit (N2, données)**
- **Détail :** `arcs/arc02_les_sables_qui_se_souviennent.md`.
- **Entrée :** `arc01_termine` ; la borne de l'est, Orlan et la carte `bible`.
- **Cœur `bible` :**
  - la caravane de Nadir ;
  - l'eau comptée de Zaïra ;
  - la borne renversée avec une plaque au cercle brisé (A2-02) ;
  - le puits ;
  - la salle des jarres ;
  - la bête des dunes rouges (chasse facultative) ;
  - les convois de matériel de fouille ;
  - la chambre enfouie ;
  - l'adversaire masqué ;
  - les réserves communes.
- **Boss du jeu intégré :** le sultan Zahrak (chef de saga : Nadir) `jeu3d`.
- **Raccord `claude` :** la blessure de Nadir (2.59) survient en couvrant un civil pendant l'assaut du palais. Les indices de Zahrak (« Contre la peur », « On le lui a offert ») rejoignent la plaque de la borne sans prouver une même main.
- **Personnel `jeu3d` :** Bérick (Q058, Q063 au camp d'Arkhan).
- **Sortie :** Tarek signale une caravane de matériel vers les cols → Givrenuit.
- **Gardé :** le Sans-Nom, qui reste non nommé `bible`.

### Arc 3 — Le col des serments — **construit (N2, données)**
- **Détail :** `arcs/arc03_le_col_des_serments.md`.
- **Cœur `bible` :**
  - Orélia ;
  - la cloche ;
  - Sœur Brume ;
  - le col fermé ;
  - les cordes gelées ;
  - les cairns déplacés ;
  - les signaux sabotés contre paiement ;
  - le Brise-crête (chasse facultative) ;
  - le registre des passages, avec Grisebrume comme destination ;
  - l'écho sous la glace.
- **Boss du jeu intégré :** Kragh, l'Alpha blanc (Orélia) `jeu3d`. Son sceau « comme une médaille offerte » répond au motif du don.
- **Rôles à arbitrer :** Tavik (colporteur dans le jeu, gardien de cloche dans la Bible) et Yrsa (dresseuse de lynx / gardienne du passage). Le nouveau document prime, donc les rôles de la Bible sont adoptés pour l'arc ; les services du jeu (boutique, écurie) restent attachés au personnage (`CHOIX_A_VALIDER` n° 94).
- **Sortie :** descente vers les marais.

### Arc 4 — La brume des dettes — **construit (N2, données)**
- **Détail :** `arcs/arc04_la_brume_des_dettes.md`.
- **Cœur `bible` :**
  - les lanternes noyées ;
  - la source trouble ;
  - le carnet de Brin ;
  - le témoin silencieux ;
  - la barque à cire noire ;
  - les pieux ;
  - le Veilleur des vasières (chasse facultative) ;
  - le registre des remèdes ;
  - le passeur ;
  - la digue ;
  - la confession de Mère Odile.
- **Boss du jeu intégré :** Mère Grisebrume `jeu3d`.
- **Raccord `claude` :** la Bible donne à Mère Odile un remède incomplet caché ; le jeu met dans la main de Grisebrume « un remède inachevé ». Les deux coexistent : Odile a gardé le dernier remède de son ancienne maîtresse, ce qui explique son silence. À valider.
- **Sortie :** caisses vers Cendrefeu.

### Arc 5 — Le cœur qui brûle — **construit (N2, données)**
- **Détail :** `arcs/arc05_le_cur_qui_brule.md`.
- **Cœur `bible` :**
  - la conduite fendue ;
  - le marteau ;
  - les traces dans la scorie ;
  - le Fendeur de basalte (chasse facultative) ;
  - les noms effacés du registre d'accidents ;
  - le secret de Dorn ;
  - le sabotage d'Ember ;
  - l'atelier clandestin ;
  - la pièce réparée.
- **Boss du jeu intégré :** Ignaroth (Kaïra) `jeu3d`. La Bible garde Ignaroth en rumeur jusqu'au moment où la preuve permet de le chercher ; le combat ferme l'arc.
- **Sortie :** carnets de livraison vers la côte.

### Arc 6 — Les épaves n'ont pas oublié — **construit (N2, données)**
- **Détail :** `arcs/arc06_les_epaves_n_ont_pas_oublie.md`.
- **Cœur `bible` :**
  - le signal dans la brume ;
  - les trois épaves ;
  - Néria voyageuse ;
  - le navire aux voiles grises ;
  - le capitaine capturé ;
  - le témoin à protéger et le phare ;
  - le Croc-de-marée (chasse facultative) ;
  - la note sur Séraphel et l'île noire.
- **Boss du jeu intégré :** le capitaine Morne (Nyméa ; Q017, Q018, Q023) `jeu3d`.
- **Néria voyageuse :** elle est là parce qu'elle a quitté Brumeval après Q061 (« Moi, je verrai la mer ») `jeu3d`. C'est la continuité exigée par la Bible.
- **Sortie :** carte des courants de Sira vers l'Archipel.

### Arc 7 — Les voix sous les vagues — **construit (N2, données)**
- **Détail :** `arcs/arc07_les_voix_sous_les_vagues.md`.
- **Cœur `bible` :**
  - le chant dans le brouillard ;
  - les conditions de Vess ;
  - les règles de mer de Neroth ;
  - le bateau immobilisé ;
  - la grotte des marées ;
  - la dispute des filets ;
  - la créature territoriale ;
  - le manifeste incomplet ;
  - le conseil des îles.
- **Boss du jeu intégré :** Nérissa, reine des sirènes (Q021, Q022, Q024) `jeu3d`. Le chant de la Bible est la conque de Nérissa, scellée de cire noire.
- **À arbitrer :** l'Archipel est l'une des régions les plus difficiles du jeu (niveau de boss). Il faudra ajuster les niveaux pour suivre l'ordre de la Bible (décision de système, n° 95).

### Arc 8 — L'or n'efface pas les dettes — **construit (N2, données)**
- **Détail :** `arcs/arc08_l_or_n_efface_pas_les_dettes.md`.
- **Cœur `bible` :**
  - les comptes de Samir ;
  - les familles de Nahlia ;
  - le relais d'Odo ;
  - le contrat de Rhovan ;
  - le tournoi d'Iséria ;
  - la carte falsifiée ;
  - la bête des herbes hautes ;
  - la double saisie ;
  - le registre commun.
- **Boss du jeu intégré :** Bralok, avec sa couronne de paille cachant une mini-couronne de métal fendue (Q025, Q026) `jeu3d`.
- **Fil commercial :** Q031 (route du sel) et Q032 (le Collecteur) `jeu3d`.

### Arc 9 — Le reflet qui se brise — **construit (N2, données)**
- **Détail :** `arcs/arc09_le_reflet_qui_se_brise.md`.
- **Cœur `bible` :**
  - les balises d'Aelion ;
  - les fragments-souvenirs de Miriel ;
  - la résonance d'Elyndra ;
  - les récolteurs clandestins ;
  - les prismes ;
  - la créature de verre ;
  - le panneau des deux puissances ;
  - la fracture entre chercheuses.
- **Boss du jeu intégré :** Lumenor (Q041, Q042) et son éclat en forme de couronne fendue `jeu3d`.
- **Lieu :** le cercle des sylphes aux quatre notes `jeu3d`, repris à l'arc 12 par la Bible.

### Arc 10 — La jungle ne pardonne pas l'orgueil — **construit (N2, données)**
- **Détail :** `arcs/arc10_la_jungle_ne_pardonne_pas_l_orgueil.md`.
- **Cœur `bible` :**
  - les sentiers fermés ;
  - les cueilleurs ;
  - les patrouilles ;
  - les plantes de Thalwen ;
  - le camp des chasseurs ;
  - la crue ;
  - les ruines ;
  - le prédateur territorial ;
  - les pièges ;
  - le conseil vert.
- **Boss du jeu intégré :** Ssyrath ; panthères et clochette (Q033 à Q036, Q040 « Le lien ») `jeu3d`. La Bible (écouter la jungle) et Q036 (rendre leur calme aux panthères sans combat) se rejoignent.

### Arc 11 — Les mirages ont une mémoire — **construit (N2, données)**
- **Détail :** `arcs/arc11_les_mirages_ont_une_memoire.md`.
- **Cœur `bible` :**
  - le canal d'Ilyane ;
  - les routes de Kharim ;
  - les jarres cachées ;
  - le registre réécrit ;
  - le caravansérail ;
  - le mirage du disparu ;
  - le monstre des dunes ;
  - la chambre des cartes ;
  - le conseil.
- **Boss du jeu intégré :** Azhar, avec sa lampe « prisonnier d'Aether, libéré par Nyx » (Q027, Q028) `jeu3d`. C'est le premier doute sur la morale des deux puissances ; la Bible en reparle à l'arc 16.

### Arc 12 — Le tournoi des peuples libres — **construit (N2, données)**
- **Détail :** `arcs/arc12_le_tournoi_des_peuples_libres.md`.
- **Cœur `bible` :**
  - le retour aux Plaines ;
  - l'Arène des Échos ;
  - le rival récurrent ;
  - les qualifications ;
  - le fragment de couronne ;
  - la finale interrompue ;
  - les coulisses ;
  - la piste du Cristal (quatre notes) ;
  - Gorvak et le sceau-rivet ;
  - « un champion sans couronne ».
- **Boss du jeu intégré :** Gorvak (Monts de Fer ; Q029, Q030) `jeu3d`.
- **Contradiction tranchée par la règle « le nouveau prime » :** le jeu dit que Theryn bâtit l'Arène « après la chute de Malvorak ». La Bible place le tournoi avant. On suit la Bible : la fiche de Theryn sera réécrite à l'arc 12 (n° 96).

### Arc 13 — La Citadelle de Malvorak — **construit (N2, données)**
- **Détail :** `arcs/arc13_la_citadelle_de_malvorak.md`.
- **Cœur `bible` :**
  - Kaelor guide ;
  - les chevaliers déchus ;
  - les quatre Échos (obéissance, peur, ambition, protection devenue contrôle) ;
  - l'Esprit d'Aldaran ;
  - les archives ;
  - Malvorak ;
  - le premier oui ;
  - le rapport d'Édran.
- **Contradiction tranchée :** dans le jeu, Kaelor est « libéré à sa chute ». La Bible le fait guider avant. On suit la Bible (n° 96).
- **Citation à préserver :** « Je n'étais… que le premier… à dire oui… » `jeu3d` + `bible`.

### Arc 14 — Le Pacte des peuples libres — **construit (N2, données)**
- **Détail :** `arcs/arc14_le_pacte_des_peuples_libres.md`.
- **Cœur `bible` :**
  - la convocation d'Édran ;
  - les termes du Pacte ;
  - la faction du contrôle ;
  - le sauvetage ;
  - la trahison ;
  - la revanche refusée ;
  - la Vallée des Ombres et Morwen ;
  - Vaelor (« Il m'a promis de me rendre mon nom… ») ;
  - l'attaque ;
  - le Pacte sous conditions ;
  - la vision des trois lumières.
- **Boss du jeu intégré :** Vaelor le Déchu (Q049, Q050), Skald aux Hurlevents (Q009, Q010) `jeu3d`.
- **Fils du jeu à intégrer `claude` :**
  - les Quatre Veilleurs (Q011 à Q016), que la Bible n'utilise pas : les points de passage aux Hurlevents, aux cimes, aux Ombres et aux Cavernes de Lave peuvent devenir les lieux où le Pacte envoie ses observateurs ;
  - le Sans-Nom (Q053 à Q056, Terres Corrompues).
  - À arbitrer avant la construction de l'arc (n° 97).

### Arc 15 — Les trois lumières et les cinq épreuves — **construit (N2, données)**
- **Détail :** `arcs/arc15_les_trois_lumieres_et_les_cinq_epreuves.md`.
- **Cœur `bible` :**
  - Selyne et les trois lumières (Glaçâme, Sable Rouge, Forêt Astrale) ;
  - l'arrivée de Maître Odran ;
  - les cinq épreuves (Q067 à Q071) ;
  - les alliés et leurs limites ;
  - le seuil.
- **Lieux des épreuves `jeu3d` :** givre, Sable Rouge, Marais des Âmes, Volcan Endormi (Monts de Fer), Forêt Astrale ; le seuil est aux Hurlevents (Q072).
- **Condition du jeu à adapter :** Odran n'apparaît qu'après la fin de la trame du Sceau noir, ce qui reste compatible avec la Bible. Q062 demande Q016 : la condition sera ramenée à la fin de l'arc 14.

### Arc 16 — Le Monde des Dragons — **construit (N2, données)**
- **Détail :** `arcs/arc16_le_monde_des_dragons.md`.
- **Cœur `bible` :**
  - le premier regard ;
  - les lois du territoire ;
  - les clans du silence, de la mémoire et de la révélation ;
  - la créature du passage ;
  - les mémoires d'Aether et de Nyx ;
  - la Couronne d'Aube ;
  - Gardiens et Veilleurs ;
  - la division du groupe ;
  - le lieu de mémoire.
- **Indices du jeu à confronter :**
  - la lampe d'Azhar ;
  - la fresque du Temple Enfoui ;
  - « La Couronne d'Aube ne fut pas brisée. Elle fut partagée. » (Aether) ;
  - l'Île du Néant, où « les sceaux noirs sont forgés » (Q056) ;
  - l'Oracle (Q048, D01).

### Arc 17 — Le Premier Souffle — **construit (N2, données)**
- **Détail :** `arcs/arc17_le_premier_souffle.md`.
- **Cœur `bible` :** 12 chapitres et 60 unités :
  - le seuil de la vérité ;
  - la mémoire du Premier Souffle ;
  - Aether et Nyx ;
  - la Couronne d'Aube ;
  - les Sceaux noirs ;
  - le premier oui ;
  - Aldaran ;
  - le Sans-Nom ;
  - la dernière menace ;
  - le dernier combat ;
  - le choix du monde (trois voies) ;
  - le dernier souffle, avec le retour à Brumeval.
- **Restent ouverts `bible` :**
  - l'intermédiaire de Malvorak ;
  - l'identité du Sans-Nom ;
  - la nature d'Aether et de Nyx ;
  - la fonction technique de la Couronne ;
  - la fonction première des Sceaux ;
  - la chaîne causale d'Aldaran.
- **Conclusion définitive :** aucun arc 18.

## Échos entre régions (fils longs)

| Fil | Apparitions | Révélation autorisée |
|---|---|---|
| Cercle brisé | Souche, cire et bouclier de Grakhul (1) ; plaque de la borne (2) ; cire de la barque (4) ; poinçon (5) ; goudron, caisse de Morne (6) ; carte de l'oasis (11) ; porte des trois voix (Abysses) | Jamais la preuve automatique d'une faction `bible` |
| Couronne fendue | Tombe sans nom, médaillon de Bérick (1) ; Bralok (8) ; Lumenor (9) ; fragment du tournoi (12) ; inventaire de la Citadelle (13) ; sanctuaire (16) | Arc 17 : une mémoire, pas un sceptre ; la fonction technique reste ouverte |
| Le don (sceau offert) | Fiole de Grakhul (1) ; « Contre la peur » (2) ; médaille de Kragh (3) ; remède de Grisebrume (4) ; enclume d'Ignaroth (5) ; « premier à dire oui » (13) ; nom promis de Vaelor (14) ; chronique d'Édran Q060 | Arc 17 : un intermédiaire ancien ; son identité reste ouverte |
| Noms effacés | Borne d'Arkhan grattée (1) ; noms grattés du Sans-Nom (Q055) ; nom perdu de Vaelor (14) | Arc 17 : le Sans-Nom comme « premier refus » (hypothèse) ; identité ouverte |
| Souffles de Nyx | Cercle de la brume (1) ; quatre lieux des Veilleurs `jeu3d` | Arc 17 : Nyx est ce qui transforme ; ni bien ni mal |

## Mystères protégés (aucune révélation avant l'arc indiqué)

Les règles valent pour le jeu comme pour les dialogues : aucune réplique, aucun texte de quête ni aucune cinématique ne doit les trancher.

| Mystère | Premier indice | Ne pas révéler avant |
|---|---|---|
| Nyx (le nom) | Arc 1 | Q008 |
| Nature d'Aether et de Nyx | Arc 9 (panneau) | Arc 17 (ambiguïté conservée) |
| Couronne d'Aube | Arc 1 | Arc 17 (fonction technique ouverte) |
| Sceaux noirs | Arc 1 | Arc 17 (fonction première ouverte) |
| Le premier « oui » | Arc 13 | Arc 17 (intermédiaire ouvert) |
| Sans-Nom | Arc 1 (indirect) | Arc 17 (identité ouverte) |
| Père de Néria | Arc 1 | Ouvert ; Q061 montre une silhouette, la Bible interdit de confirmer davantage |
