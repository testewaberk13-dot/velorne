# Arc 3 — Le col des serments (Pics de Givrenuit) — refonte `[PROPOSITION]`
Niveaux 11–14 `[ÉTABLI]`. Entrée `arc02_termine` → sortie `arc03_termine` (descente vers les marais).
**Existant `[ÉTABLI]` :** Orélia (veilleuse), cloche de Tavik, Sœur Brume, col fermé par Yrsa, cordes gelées, cairns déplacés et faux signal (signaux sabotés contre paiement), registre des passages (destination Grisebrume), Brise-crête (facultatif), écho sous la glace, boss Kragh l'Alpha blanc (7 600 PV ; son sceau « comme une médaille offerte »). Rôles de la bible adoptés pour Tavik (gardien de cloche) et Yrsa (gardienne du passage) `[CHOIX n° 94]`.
**Bestiaire :** loup des neiges 340, archer gelé 250, mage du givre 300, ogre des glaces 520, harpie 760, ours des glaces 2 200 (élite de zone), écho du givre 2 600 (élite), boss Kragh.
**Lieux :** relais des cols (210,40), corniche (230,22), cairns (228,30), cavité (250,45), convoi enseveli (220,60), lac gelé Glaçâme (212,50).
**Tonalité :** montagne = confiance. Les sabotages sont humains (argent), la montagne est seulement dure. Mécanique transverse `[PROPOSITION]` : **froid** (la barre d'endurance récupère plus lentement hors abri ; abris = feux).

## M1 — Le relais des cols (`a3_relais`) — 2 actes
- *I — Les volets :* réparer les volets du relais (210,40) ; 2 loups des neiges attirés par la lumière.
- *II — Le jugement d'Orélia :* préparatifs inspectés (inventaire : vêtements, cordes) ; dialogue `a3_orelia`. Aucun boss. Transition : cordes.

## M2 — Les cordes gelées (`a3_cordes`) — 4 actes
- *I — La corniche (230,22) :* grimper pour récupérer les cordes ; segments de glace glissante (esquive limitée).
- *II — Le bruit :* le bruit attire 3 loups des neiges + 1 harpie qui plonge depuis le haut (télégraphie sonore).
- *III — La passerelle qui cède `[ÉTABLI]` :* deux membres du groupe séparés ; **événement dynamique : temps limité (60 s)**.
- *IV — Le choix `[ÉTABLI]` :* secourir le blessé du ravin ou sécuriser le groupe en haut ; l'autre côté est sauvé plus tard avec un malus de confiance (drapeau).
- Boss : aucun. Secrets : cache de rations sous la corniche.

## M3 — Les pierres déplacées et le faux signal (`a3_signaux`) — 4 actes
- *I — Les cairns (228,30) :* comparer deux séries de cairns (inspect) ; indice : pierres déplacées à la main, pas par l'avalanche.
- *II — Tavik :* gardien de cloche ; dialogue ; il nie puis cède.
- *III — Le faux signal :* la cloche sonne à contretemps ; **défense** des vivres contre 3 archers gelés pendant 90 s (zone de défense, 2 chemins d'approche).
- *IV — Le payeur :* trace d'un paiement (sans nom), Tavik jure n'avoir rien reçu directement. Dépendance : alimente a3_convoi.

## M4 — Les vivres disparus (`a3_vivres`) — 3 actes
- *I — La cavité (250,45) :* grotte courte : 2 mages du givre, glace fine (chute possible).
- *II — Sœur Brume :* dialogue ; elle sait qui a entendu la cloche ; aucune révélation du Sans-Nom.
- *III — Le partage `[ÉTABLI]` :* refuge / patrouille / voyageurs bloqués ; chaque choix change qui reste au col pendant a3_convoi.

## M5 — Le convoi enseveli (`a3_convoi`) — 4 actes
- *I — L'avalanche (220,60) :* déblayer (inspect répété) ; ours des glaces élite attiré (2 200 PV, balayage de patte, lent mais lourd) : **combat de zone** avec 2 pylônes d'abri.
- *II — Le convoi :* caisses, registre des passages (destination Grisebrume) `[ÉTABLI]`.
- *III — Le registre :* Orélia et Tavik décident quoi en faire (`a3_registre`).
- *IV — L'écho sous la glace `[ÉTABLI]` :* en sortant, la glace craque ; écho du givre (élite 2 600 PV, cercle de gel) : survivre à 2 cycles de gel puis le briser.

## M6 — Le sceau de Givrenuit : Kragh (`saga_neige`) — 5 actes
- *I — La traque :* piste dans les cimes, harpies et loups ; point de repos.
- *II — La tanière :* terrain à ponts de glace ; piège à lames de glace évitable.
- *III — Kragh (boss, 7 600 PV `[ÉTABLI]`) :* alpha de meute : appelle 2 loups à chaque phase ; charge basse suivie d'un saut ; **mécanique d'environnement** : les cristaux de glace pilier du sol servent de couverture (cassés par ses charges). 2 phases `[PROPOSITION]`.
- *IV — La médaille :* son sceau « comme une médaille offerte » ; rien de plus ; **ne révèle pas** qui l'a offerte `[ÉTABLI]`.
- *V — Retour au col :* Orélia, fin de l'arc.

## Secondaires `[HÉRITÉ]` + dépendances
- `a3_brisecrete` (ogre des glaces provisoire, choix achever/repousser). Dépendances : M1→M2/M3→M4→M5→M6. Transition : descente vers les marais, registre « Grisebrume ».
- **Vérification :** chaînage ✔ ; Kragh a une raison (alpha de meute, sceau offert) ✔ ; pas de puzzle de notes ✔ ; combats variés (loups, harpies, archers, mages, ours, écho, boss) ✔ ; PV Kragh 7 600 inférieur à ce que la progression suggère : voir `00_CONVENTIONS`.
