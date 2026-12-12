# Arc 2 — Les sables qui se souviennent (Désert d'Arkhan) — refonte `[PROPOSITION]`
Niveaux 6–10 `[ÉTABLI]`. Entrée : `arc01_termine`. Sortie : `arc02_termine` (Tarek signale une caravane de matériel vers les cols → arc 3).
**Existant `[ÉTABLI]` :** caravane de Nadir, eau comptée de Zaïra, borne renversée à plaque au cercle brisé, puits, salle des jarres, bête des dunes rouges (facultative), convois de matériel de fouille, chambre enfouie, adversaire masqué non identifié (bible 2.55), réserves communes, boss Sultan Zahrak (3 200 PV ; indices « Contre la peur », « On le lui a offert »), blessure de Nadir en couvrant un civil (2.59). Le Sans-Nom reste non nommé.
**Bestiaire :** pillard 130 PV, guerrier des sables 190, serpent des sables 90, chacal 150, djinn 620 (lame de sable), momie archère 120, momie ancienne 700 ; boss Zahrak.
**Lieux :** camp d'Arkhan (113,38), caravane ensablée (132,30), borne (124,41), puits asséché (142,50), piste nord (170,12), relevés sud (108,60), chambre enfouie (170,45), palais en ruines de Zahrak.
**Tonalité :** l'eau est une monnaie ; la peur sert à contrôler. Les ennemis ont des raisons (soif, dettes, ordres), pas seulement des PV.

## M1 — La route d'Arkhan (`a2_route`) — 2 actes
- *Acte I — Le paquet :* Édran confie un paquet de copies (pas l'original du registre) `[ÉTABLI]`. Départ de Brumeval par la borne de l'est.
- *Acte II — La traversée :* trajet à pied d'environ 4 min (lisière → sable). Premier contact avec la chaleur (endurance qui baisse plus vite hors ombre `[PROPOSITION]`). Rencontre : 2 chacals de poursuite, puis une tempête de sable courte (visibilité réduite, repères = cairns). Arrivée au camp d'Arkhan (113,38). Combat : 2–3 chacals. Pas de boss. Transition : Nadir.
- Dépendances : `arc01_termine`. Secrets : une jarre cachée dans une dune (butin). Dialogue `a2_paquet`, `a2_nadir` `[HÉRITÉ]`.

## M2 — Les outres perdues (`a2_outres`) — 4 actes
- *Raison narrative :* l'eau manque ; des pillards ont dispersé les outres d'une caravane ensablée (132,30).
- *Acte I — La caravane ensablée :* 3 pillards (130 PV) attaquent des caravaniers ; deux fuient dès qu'ils sont blessés (retraite à ~30 % PV, `[PROPOSITION]`). Le joueur protège le chef de convoi 60 s.
- *Acte II — Les outres dispersées :* trois outres, trois dunes : (1) piège de sable mouvant (esquiver), (2) nid de 3 serpents des sables (émergence mordante, télégraphiée), (3) gardée par 1 guerrier des sables. Exploration en cercle autour de (132,30).
- *Acte III — Zaïra :* retour au camp, tension : Zaïra rationne ; un caravanier accuse un autre de vol (scène, sans combat).
- *Acte IV — Le choix `[ÉTABLI]` :* caravane / habitants / Zaïra (distribution contrôlée). Conséquence : réputation avec Zaïra ou Nadir (drapeau, pas de gameplay).
- Boss : aucun. Événement dynamique : à l'acte II, une tempête réduit la visibilité 20 s.

## M3 — La borne renversée (`a2_borne`) — 3 actes
- *Acte I — La borne (124,41) :* examen ; la plaque au cercle brisé `[ÉTABLI]`. Fouille des environs : traces de camion à bêtes, marques de pioche (convois de matériel de fouille).
- *Acte II — La filature :* des traces mènent à un camp déserté ; embuscade de 2 pillards + 1 guerrier des sables « payés pour fermer la bouche » (ils ne savent rien d'important).
- *Acte III — Hakim :* le forgeron analyse la plaque : il reconnaît une soudure d'atelier, jamais une origine. Aucune conclusion (règle : un indice répété ne prouve rien). Tarek en témoin.
- Secrets : un ancien relais d'eau comblé (butin). Dépendance : débloque a2_chambre.

## M4 — Le fond du puits et la salle des jarres (`a2_puits`) — 4 actes
- *Acte I — La descente (142,50) :* descente en corde, séquence verticale (dégâts de chute évités par la corde ; une corde coupée peut forcer un raccourci de plateforme).
- *Acte II — La réserve souterraine :* exploration en salles : jarres vides, jarres cachées (butin), traces humaines récentes.
- *Acte III — Les occupants :* 4 serpents des sables en vagues **justifiées** (ils nichent dans la réserve) ; 1 guerrier des sables embusqué dans un coin sombre.
- *Acte IV — L'objet rare `[ÉTABLI]` :* un objet porte encore le nom de son propriétaire ; choix : le garder / le remettre à la communauté / le rendre. Conséquence : confiance de Nadir.
- Boss : aucun. Événement : éboulement partiel à la sortie (course de 15 s).

## M5 — Les trois itinéraires (`a2_itineraires`) — 3 actes `[PROPOSITION]`
- *Acte I — Les relevés :* trois routes (caravane ensablée (132,30), piste du nord (170,12), relevés du sud (108,60)) ; le joueur choisit l'ordre.
- *Acte II — Une scène par route :* nord = embuscade de pillards sur une corniche ; sud = marais de sel avec 2 djinns (lame de sable) ; caravane = comptage de convois (inspect). Chacune apporte un indice sur *qui commande les convois* (sans nom).
- *Acte III — Oraz :* confrontation avec Oraz (dresseur de bêtes) sur ses relevés falsifiés ; dialogue à choix (accuser / écouter), sans combat obligatoire.

## M6 — La chambre enfouie (`a2_chambre`) — 4 actes
- *Acte I — L'accès (170,45) :* ensablé ; creuser en activant 3 poulies (mini-environnement).
- *Acte II — La chambre :* salles de fouilles illégales, outils, plans ; 4 momies archères (120 PV) comme gardes anciennes (la chambre est ancienne, pas celle des pillards).
- *Acte III — L'adversaire masqué `[ÉTABLI, non identifié]` :* silhouette masquée arrache la plaque et fuit par les toits du relais. **Poursuite sur les toits** (parkour simple, obstacles), 3 pillards en renfort.
- *Acte IV — Le choix `[ÉTABLI]` :* poursuivre / protéger le témoin / sécuriser la plaque restante. Aucune version ne révèle l'identité (bible 2.55). Le masque ne parle pas.
- Événement : effondrement partiel (course).

## M7 — Le sceau d'Arkhan : le Sultan Zahrak (`saga_desert`) — 5 actes
- *Acte I — La route du palais :* convoi vers le palais en ruines ; patrouille de 4 guerriers des sables + 1 djinn.
- *Acte II — Les cours :* palais en ruines ; mécanique « eau » : fontaines à réactiver qui éteignent un brasier de peur (les ennemis sont plus agressifs dans le noir).
- *Acte III — Les cachots :* civils captifs ; **Nadir blessé en couvrant un civil** `[ÉTABLI, 2.59]` pendant l'assaut ; le joueur le protège ou le relève.
- *Acte IV — Zahrak (boss, 3 200 PV `[ÉTABLI]`)* : combat en 2 phases `[PROPOSITION]` : phase 1 contrôle de zone (sable, lames) ; phase 2 « peur » (réduit la visibilité, pattern de ruée). Fenêtres de contre après chaque ruée. Pas de révélation, seulement « Contre la peur » et « On le lui a offert » (rejoignent la plaque sans prouver une main).
- *Acte V — L'après :* Nadir revient ; transition vers a2_reserves.
- Récompense `[HÉRITÉ]`. Note multi : phase 2 réduit la visibilité par joueur.

## M8 — Les réserves communes (`a2_reserves`) — 2 actes
- *I — L'organisation :* répartir les jarres entre camp, caravane et habitants (choix de répartition, aucun combat).
- *II — Le départ :* Tarek signale une caravane de matériel vers les cols. Transition arc 3 (flag `arc02_termine`). Dialogues `a2_reserves` `[HÉRITÉ]`.

## Secondaires `[HÉRITÉ]` (courtes) et dépendances
- `a2_bete` (bête des dunes rouges, guerrier des sables provisoire, choix plaques/corps) ; `q063` (dettes de Bérick, 3 pillards, choix 500 or / médaillon / paix) — **niveau corrigé 12 → 10** (tranche de l'arc 2 : 6–10) `[VALIDÉ 12/12]`.
- Dépendances : M1→M2/M3→M4→M5→M6→M7→M8. M2 et M3 parallèles.
- **Vérification :** chaînage ✔ ; lore ✔ (masqué non identifié, Sans-Nom non nommé) ; combats variés (pillards, serpents, djinns, momies, boss) ✔ ; durée proportionnée ✔.
