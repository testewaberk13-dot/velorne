# Arc 5 — Le cœur qui brûle (Cratère de Cendrefeu) — refonte `[PROPOSITION]`
Niveaux 19–22 `[ÉTABLI]`. Entrée `arc04_termine` → sortie `arc05_termine` (carnets de livraison vers la côte).
**Existant `[ÉTABLI]` :** Kaïra (gardienne de la forge), Dorn (contremaître qui a caché un accident), Pyra (technicienne/marchande), Ember (maître runique ; apprenti vengeur selon la bible, CHOIX n° 94), conduite fendue, marteau perdu, traces dans la scorie, Fendeur de basalte (facultatif), noms effacés du registre d'accidents, sabotage d'Ember, atelier clandestin, pièce étrangère réparée, boss Ignaroth (10 500 PV, rumeur jusqu'à la preuve).
**Bestiaire :** salamandre 520, chauve-souris ardente 200, mage de cendre 400, élémentaire de braise 760 (élite), orc de la forge 640, salamandre géante 3 600 (haut niveau), boss Ignaroth.
**Lieux :** conduite (125,100), galerie abandonnée (140,90), enclume brisée (150,95), coulée pétrifiée (176,130), forge, chambre thermique.
**Mécanique transverse `[PROPOSITION]` :** **chaleur** (zones de lave infligent des dégâts continus ; la forge fournit des abris de refroidissement) ; pressions des conduites comme puzzle environnemental.

## M1 — La conduite fendue (`a5_conduite`) — 3 actes
- *I — La fissure (125,100) :* repérer la fissure ; **dérivation** à installer (puzzle environnemental : 2 vannes à ouvrir dans l'ordre).
- *II — Les salamandres :* 4 salamandres (jet de braise) sortent de la conduite fendue ; combat dans un espace étroit (utiliser l'esquive latérale).
- *III — La forge :* retour à Kaïra ; transition.

## M2 — Retrouver le marteau (`a5_marteau`) — 4 actes
- *I — La suie (140,90) :* traces de suie jusqu'à une galerie abandonnée ; chauves-souris ardentes (piqués).
- *II — La galerie :* exploration, 2 orcs de la forge « squatteurs » ; piège de plaque de pression.
- *III — Le marteau :* trouvé près d'un éboulement ; la galerie menace de céder (événement : effondrement, 30 s pour sortir).
- *IV — Le choix `[ÉTABLI]` :* rendre le marteau à la forge ou sécuriser l'abri.

## M3 — Les traces dans la scorie (`a5_scorie`) — 4 actes
- *I — L'enclume brisée (150,95) :* examiner l'enclume ; traces d'un lourd mécanisme.
- *II — La piste :* suivre une trace de basalte brisé.
- *III — Le Fendeur de basalte `[ÉTABLI, forme provisoire]` :* **élite** : élémentaire de braise (760 PV, anneau de braises) renforcé par le rôle ; arène : sol volcanique avec dalles qui se refroidissent.
- *IV — La pièce :* débris étrangers récupérés (pièce métallique non locale `[ÉTABLI]`).

## M4 — Les noms effacés (`a5_noms`) — 3 actes
- *I — La coulée (176,130) :* comparer les noms du registre aux traces.
- *II — La galerie des disparus :* exploration d'une salle commémorative ; salamandres (2) et mage de cendre.
- *III — Dorn :* confrontation ; il avoue avoir caché un accident `[ÉTABLI]` ; choix de ce qu'on en fait (public/privé).

## M5 — Éteindre sans détruire (`a5_sabotage`) — 4 actes
- *I — Ember :* rattraper Ember qui veut saboter ; dialogue `a5_ember` ; il fuit vers la forge.
- *II — Poursuite :* à travers les ponts de lave (parkour simple).
- *III — La surchauffe :* **défense** de la forge : 4 chauves-souris ardentes + 2 mages de cendre pendant que la pression monte ; le joueur doit **fermer 3 vannes** en parallèle de l'attaque.
- *IV — Après :* Ember désarmé, sans mise à mort.

## M6 — Le cœur de la conduite (`a5_coeur`) — 4 actes
- *I — La descente :* chambre thermique ; 3 mages de cendre.
- *II — L'atelier clandestin `[ÉTABLI]` :* salle cachée, plans, pièces étrangères.
- *III — La pièce réparée :* montrer à Pyra la pièce étrangère ; identité inconnue (règle bible).
- *IV — La rumeur d'Ignaroth :* la preuve rend sa recherche possible.

## M7 — Le sceau de Cendrefeu : Ignaroth (`saga_volcan`) — 5 actes
- *I — La route du cratère :* pont de lave et salamandres.
- *II — Les galeries :* groupes d'élémentaires et d'orcs.
- *III — Ignaroth (boss, 10 500 PV `[ÉTABLI]`) :* gardien de braise ; 2 phases `[PROPOSITION]` : phase 1 piliers de lave ; phase 2 coulées ciblées ; **mécanique** : refroidir un pilier avec l'eau d'une conduite ouvre une fenêtre de dégâts.
- *IV — Le sceau :* indice sans révélation (« comme don », cf. motif des arcs 3 et 4).
- *V — Kaïra :* fermeture de l'arc.

## M8 — Vers la Côte des Épaves (`a5_route`) — 1 acte (scène)
- Kaïra remet les carnets de livraison ; transition arc 6.

## Secondaires et vérification
- `a5_scorie` contient déjà le Fendeur (provisoire). **Dépendances :** M1→M2→M3→M4→M5→M6→M7→M8. **Vérification :** Ignaroth atteint seulement après la preuve ✔ ; Ember non tué ✔ ; combats avec environnement (lave, vannes) ✔ ; pas de puzzle de notes ✔.
