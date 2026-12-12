# Arc 6 — Les épaves n'ont pas oublié (Côte des Épaves) — refonte `[PROPOSITION]`
Niveaux 23–26 `[ÉTABLI]`. Entrée `arc05_termine` → sortie `arc06_termine` (carte des courants de Sira vers l'Archipel).
**Existant `[ÉTABLI]` :** Nyméa (capitaine du port), Corven, Sira (vigie/charpentière), Néria voyageuse (soupçonnée d'avoir vendu une route : elle a caché un passage pour protéger un témoin, « J'ai caché une route, pas vendu des vies »), manifestes falsifiés, navire aux voiles grises, capitaine capturé, Croc-de-marée (facultatif), note sur Séraphel et l'île noire au sud-est, boss capitaine Morne (10 350 PV), Q017/Q018/Q023 jeu3d.
**Bestiaire :** pirate noyé 300 (archer), crabe des épaves 260, serpent des mers 1 500 (zone d'eau), capitaine Morne.
**Lieux :** bateau sans équipage (22,190), îlot du marin (10,200), Fortune grise (70,200), épave récente (55,205), phare éteint (22,158), baie, port du Fjord des Baleines.
**Mécanique transverse `[PROPOSITION]` :** **embarcation** (barque de port pour le trajet sur l'eau), brouillard de côte.

## M1 — Le signal dans la brume (`a6_signal`) — 4 actes
- *I — Nyméa :* signal reçu ; dialogue.
- *II — Le bateau sans équipage (22,190) :* barque à rames ; abordage ; 3 pirates noyés (archers dans le brouillard).
- *III — Le marin réfugié (10,200) :* sauvetage sur un îlot ; marée montante (temps).
- *IV — Le retour :* le marin parle d'un navire aux voiles grises (indice).

## M2 — Les trois épaves (`a6_epaves`) — 4 actes
- *I — La Fortune grise (70,200) :* plongée courte (apnée limitée) ; inspect.
- *II — L'épave récente (55,205) :* fouille, crabes des épaves (pincement frontal).
- *III — Le journal `[ÉTABLI, Q023]` :* registre du phare éteint (22,158) ; interrogation de Maelor (port).
- *IV — Les manifestes :* comparaison des manifestes falsifiés ; chaîne : *qui a signé ?* (non nommé).

## M3 — Le doute envers Néria (`a6_neria`) — 5 actes
- *I — Interroger sans accuser :* Néria ; choix de ton (affecte `promesse_neria` rappelée).
- *II — Le témoin :* il faut le protéger.
- *III — L'escorte :* escorte jusqu'au phare (22,158), 3 embuscades (pirates noyés).
- *IV — Rallumer le phare :* défense pendant la montée de l'escalier (vague justifiée : la lumière attire).
- *V — Néria :* aveu partiel ; promesse tenue (`[ÉTABLI]` scène H).
- Conséquence : confiance de Néria (drapeau).

## M4 — Le capitaine qui ne meurt pas (`q018`) — 5 actes
- *I — L'épave à l'est du port :* navigation, bancs de récifs.
- *II — Le pont :* abordage, pirates noyés ×6 par vagues (justifiées : il commande les noyés).
- *III — Morne (boss, 10 350 PV `[ÉTABLI]`) :* phases : (1) coups de sabre rouillé + noyés qui se relèvent ; (2) il se « noie » dans la brume, apparitions ; mécanique : couper la **cloche d'épave** pour empêcher les noyés de se relever.
- *IV — Le capitaine capturé `[ÉTABLI]` :* le joueur découvre qu'un capitaine est retenu ; ne parle pas.
- *V — Libération de la baie.*

## M5 — Le cap vers l'archipel (`a6_cap`) — 3 actes
- *I — Corven :* rassembler les indices.
- *II — Sira :* carte des courants.
- *III — La note de Séraphel :* l'île noire au sud-est (jeu3d) ; Séraphel mentionné sans révélation.
- Transition : Archipel.

## Secondaires `[HÉRITÉ]`
- `q017` (6 pirates noyés), `q023` (journal), `a6_croc` (crabe des épaves provisoire).
- **Dépendances :** M1→M2→M3→M4→M5. **Vérification :** Néria cohérente avec Q061 ✔ ; ne pas révéler l'« associé absent » ✔ ; combats : archers, crabes, boss ✔.
