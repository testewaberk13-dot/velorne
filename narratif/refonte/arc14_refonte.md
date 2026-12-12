# Arc 14 — Le Pacte des peuples libres (Vallée des Ombres, Hurlevents) — refonte `[PROPOSITION]`
Niveaux 52–55 `[ÉTABLI]`. Entrée `arc13_termine` → sortie `arc14_termine`.
**Existant `[ÉTABLI]` :** conférence organisée par Édran, faction du contrôle, expédition disparue, trahison interne, Morwen et la borne du Voile, Vaelor (« Il m'a promis de me rendre mon nom… »), attaque sur le Pacte, vision des trois lumières de Selyne, Q050, Q010 (Skald), Q062.
**Bestiaire :** ombre errante 1 400, chevalier déchu 1 700, loup des hurlevents 1 300, boss Vaelor (31 050 PV), Skald (27 600 PV).
**Lieux :** convoi (140,318), borne du Voile (120,300), dernières paroles (176,344).
**Mécanique :** **visibilité des ombres** (zones où les ombres renforcent l'ennemi), débats politiques à choix.

## M1 — La convocation (`a14_convocation`) — 3 actes
- *I — Édran :* dialogue `a14_convocation`.
- *II — Le convoi (140,318) :* escorte ; embuscade de 3 ombres errantes.
- *III — L'arrivée :* mise en scène (foule, délégations).

## M2 — Les termes du Pacte (`a14_termes`) — 2 actes
- *I — Discussions :* trois délégations ; jeux de persuasion (choix).
- *II — Clause :* une clause interdit de s'approprier tous les fragments.

## M3 — La mission de sauvetage (`a14_sauvetage`) — 5 actes
- *I — Le choix `[ÉTABLI]` :* suivre la balise ou le porteur du fragment.
- *II — La balise :* terrain d'ombres ; 4 ombres errantes.
- *III — La position :* tenir 90 s pendant l'évacuation.
- *IV — L'évacuation.*
- *V — Le bilan.*

## M4 — La trahison révélée (`a14_trahison`) — 4 actes
- *I — Preuves :* inspect ×3 chez Morwen.
- *II — La filature :* un traître humain (sans nom précis, selon bible).
- *III — Le choix `[ÉTABLI]` :* protéger le suspect pour un procès / refuser une exécution / poursuivre la vengeance.
- *IV — La conséquence.*

## M5 — Vaelor et le nom perdu (`a14_vaelor`) — 6 actes
- *I — Audience :* Morwen.
- *II — La borne du Voile (120,300) :* approche, ombres.
- *III — Les ombres :* chevaliers déchus et ombres ; **mécanique** : briser les lanternes d'ombre.
- *IV — Vaelor (boss, 31 050 PV `[ÉTABLI]`) :* 3 phases : (1) estoc/retrait ; (2) ombres clones ; (3) il se rappelle son nom ; **mécanique** : hold-out de lumière.
- *V — Les dernières paroles (176,344) :* « Il m'a promis de me rendre mon nom… » ; **aucune identité**.
- *VI — Conséquence.*

## M6 — L'attaque sur le Pacte (`a14_attaque`) — 5 actes
- *I — Le ravitaillement :* défense, 4 chevaliers déchus, 2 vagues.
- *II — L'alerte :* l'ennemi cible la signature.
- *III — La clause `[ÉTABLI]` :* signer en témoin ou rester en dehors.
- *IV — Le Pacte tient.*
- *V — Conséquence.*

## M7 — La route des trois lumières (`a14_lumieres`) — 1 acte
- Vision de Selyne (Q062). Transition arc 15.

## Secondaires et vérification
- `q049` (8 ombres), `q010` (Skald, 27 600 PV ; à relier à Hurlevents). **Dépendances :** M1→M2→M3→M4→M5→M6→M7. **Vérification :** Vaelor sans identité ✔ ; actes politiques sans cutscenes lourdes ✔.
