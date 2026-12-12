# Arc 15 — Les trois lumières et les cinq épreuves — refonte `[PROPOSITION]`
Niveaux **56–90, lissés** (voir « Progression et garde-fous » ci-dessous) `[VALIDÉ 12/12]`. Entrée `arc14_termine` → sortie `arc15_termine`.
**Existant `[ÉTABLI]` :** les trois lumières (Glaçâme, Sable Rouge, Forêt Astrale), Maître Odran, Ysgarath (négociation, décision créateur 02/12), épreuves Q067–Q071, dragons Varkharys et Néragor (obligatoires, texte PROPOSITION), seuil du Monde des Dragons (Q072).
**Bestiaire :** gardiens de Glaçâme 42 000, Sable Rouge 46 000, Âmes 50 000, Volcan 54 000, Astres 58 000 ; dragon du seuil 90 000 ; Varkharys 150 000 ; Néragor 165 000.
**Lieux :** Glaçâme (212,50), Sable Rouge (150,62), Forêt Astrale (278,152), Brumeval (Odran), hauteurs de Hurlevents (18,300), Cendrefeu (150,100), Archipel (45,402), seuil (12,294).
**Mécanique :** épreuves de gardiens = boss à patterns propres ; chaque victoire prouve une **maîtrise** (pas de « pouvoir donné »).

## M1 — Les trois lumières (`q062`) — 4 actes
- *I-III — Les trois lumières :* trois voyages (Glaçâme, Sable Rouge, Forêt Astrale) ; chacun avec une courte rencontre (gardien mineur ou élite, 1 par lieu).
- *IV — Selyne :* dialogue ; elle refuse d'en donner le sens complet `[ÉTABLI]`.

## M2 — L'arrivée de Maître Odran (`a15_odran`) — 2 actes
- *I — Brumeval :* retour dans le village de départ (nostalgie, PNJ de l'arc 1 changés) ; *II — Odran.*

## M3 — La parole d'Ysgarath (`a15_grand_dragon`) — 3 actes
- *I — Odran :* explique.
- *II — Les hauteurs (18,300) :* ascension ; loups des hurlevents ; tempêtes.
- *III — Ysgarath :* **première rencontre = négociation, pas de combat** `[ÉTABLI]` ; mission différée d'arrêter les trois frères.

## M4 — L'épreuve du givre (`q067`) — 4 actes
- *I — Glaçâme :* approche glacée.
- *II — Le gardien (42 000 PV) :* lance de glace, charges ; mécanique : glace brisée.
- *III — La preuve.*
- *IV — Odran.*

## M5 — L'épreuve des sables (`q068`) — 4 actes
- *I — Le Sable Rouge :* tempête.
- *II — Le gardien (46 000 PV) :* faille de sable ; **mécanique** : contourner les failles.
- *III-IV — Preuve et retour.*

## M6 — L'épreuve des âmes (`q069`) — 4 actes
- *I — Le lieu des âmes :* orbes errants.
- *II — Le gardien (50 000 PV) :* orbes à renvoyer.
- *III-IV — Preuve et retour.*

## M7 — Le Dévoreur de soleils (`dr_varkharys`) — 5 actes
- *I — Observation `[ÉTABLI, règle 6]` :* observer le territoire (150,100) sans combattre.
- *II — Le combat :* Varkharys (150 000 PV) ; **combat de dragon** : phases terre/air, souffles ; arène en plusieurs plateformes.
- *III — La défaite `[ÉTABLI]` :* il reprend ses esprits, remercie et se retire (texte proposé).
- *IV — Ce qui change :* le Cratère retrouve son flux.
- *V — Odran.* (Ouvre l'épreuve du volcan.)

## M8 — L'épreuve du volcan (`q070`) — 4 actes
- Gardien du Volcan (54 000 PV) ; piliers de lave ; mécanique : alterner abris refroidis.

## M9 — L'épreuve des astres (`q071`) — 4 actes
- Gardien des Astres (58 000 PV) ; chute astrale ; mécanique : courants gravitationnels ; vol utilisé.

## M10 — Le Fléau des abysses (`dr_neragor`) — 5 actes
- *I — Observation (45,402) :* territoire de Néragor.
- *II — Combat :* Néragor (165 000 PV) ; combat sous/sur la mer ; mécanique : courants.
- *III — La défaite :* même arc que Varkharys `[ÉTABLI]`.
- *IV-V — Conséquences et retour.* (Ouvre la route du seuil.)

## M11 — Le seuil des dragons (`q072`) — 4 actes
- *I — Atteindre (12,294) :* chemin dangereux.
- *II — Le dragon du seuil (90 000 PV) :* « gardien ultime du seuil » ; mécanique : souffle du seuil.
- *III — Odran.*
- *IV — Transition.*

## Dépendances et vérification
- M1→M2→M3→(M4,M5,M6)→M7→M8→M9→M10→M11 ; M7 et M10 « obligatoires » `[ÉTABLI]`.
- **Vérification :** les dragons ne sont pas le mal ; les frères sont influencés ✔ ; niveaux à reconcilier (saut 56→78) ✔.

## Progression et garde-fous (décision du 12/12) `[VALIDÉ]`
Le saut 56 → 78 des données est remplacé par une montée lissée. Les PV des boss ne changent pas ici : ils sont équilibrés boss par boss (conventions §Boss).
| Mission | Niveau (données) | Niveau recommandé (refonte) | Prérequis | Récompense (non chiffrée) |
|---|---|---|---|---|
| `q062` Les trois lumières | 56 | 56 | `arc14_termine` | palier d'équipement 1 |
| `a15_odran` | 78 | **60** | `q062` | accès aux entraînements d'Odran |
| `a15_grand_dragon` | 78 | **62** | `a15_odran` | première alliance draconique |
| `q067` givre | 80 | **66** | `a15_grand_dragon` | palier d'équipement 2 |
| `q068` sables | 82 | **70** | `q067` | palier 3 |
| `q069` âmes | 84 | **74** | `q068` | palier 4 |
| `dr_varkharys` | 86 | **80** | `q069` | déblocage de `q070` |
| `q070` volcan | 86 | **82** | `dr_varkharys` | palier 5 |
| `q071` astres | 88 | **85** | `q070` | palier 6 |
| `dr_neragor` | 89 | **88** | `q071` | déblocage `q072` |
| `q072` seuil | 90 | **90** | `dr_neragor` | accès au Monde des Dragons |
- **Pas de blocage brutal :** aucun verrou dur de niveau. Chaque mission affiche un **conseil de niveau** ; en dessous, un avertissement (« difficulté extrême ») mais l'accès reste libre ; **sauf** les prérequis de chaîne ci-dessus.
- **Entraînements d'Odran** `[PROPOSITION]` : 3 missions optionnelles et rejouables (arène de maîtrise : vagues d'ennemis des régions précédentes mis à l'échelle) pour rattraper un retard de niveau sans refaire tout le monde ; elles donnent de l'expérience et des matériaux, jamais d'objets uniques.
- **Dragons :** `dr_varkharys` (150 000 PV) et `dr_neragor` (165 000 PV) sont déclarés « difficulté ultime » : leurs PV seront **recalculés pour le niveau recommandé** (80 / 88) selon la durée cible (voir conventions), et non conservés aveuglément.
- **Arcs 16–17 :** niveau maximal 90 ; la progression passe par l'équipement et les maîtrises, pas par le niveau.
