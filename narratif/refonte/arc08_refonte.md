# Arc 8 — L'or n'efface pas les dettes (Plaines d'Or) — refonte `[PROPOSITION]`
Niveaux 31–34 `[ÉTABLI]`. Entrée `arc07_termine` → sortie `arc08_termine`.
**Existant `[ÉTABLI]` :** comptes de Samir, familles de Nahlia, relais d'Odo, contrat de Rhovan, tournoi d'Iséria (facultatif), carte falsifiée de Theryn, bête des herbes hautes (facultative), double saisie, boss Bralok (13 225 PV, couronne de paille cachant une mini-couronne de métal fendue), Q025, Q031 (route du sel), Q032 (le Collecteur, 6 200 PV, niveau 38 dans les données).
**Bestiaire :** brigand 380, loup des plaines 420, collecteur 6 200 (élite), boss Bralok. Le terrain est ouvert : combats en groupe, chevaux, relais.
**Lieux :** convoi arrêté (150,175), relais isolé (110,200), écuries (144,152), moulin brûlé (120,160), Arène (146,182), hameau des Blés.
**Mécanique transverse `[PROPOSITION]` :** **monture** (cheval utilisable) ; routes avec points de contrôle ; événements de convoi.

## M1 — Samir et les comptes (`a8_comptes`) — 3 actes
- *I — Le convoi (150,175) :* inspecter le convoi arrêté ; chariots vidés.
- *II — Les comptes :* confronter les reçus de Samir ; discordance (`double saisie`).
- *III — Rapport :* dialogues Samir.

## M2 — Nahlia et les familles (`a8_familles`) — 4 actes
- *I — Le relais isolé (110,200) :* livraison à pied ou à cheval ; piège d'embuscade sur la route.
- *II — Les familles :* choix de distribution.
- *III — La route du retour :* 3 loups des plaines (charge en course) à repousser en protégeant un chariot.
- *IV — Conséquence :* les familles de Nahlia deviennent alliées de la fin d'arc.

## M3 — Odo et le relais fermé (`a8_relais`) — 3 actes
- *I — Les écuries (144,152) :* relever traces ; 2 brigands cachés dans le foin.
- *II — L'employé :* un employé a caché des biens pour éviter une saisie `[ÉTABLI]` ; confrontation.
- *III — Le choix `[ÉTABLI]` :* défendre devant Odo ou laisser trancher.

## M4 — Theryn et la piste falsifiée (`a8_carte`) — 3 actes
- *I — Samir :* comparer la carte aux reçus.
- *II — Les marchands de cartes :* petite enquête dans trois boutiques (inspect).
- *III — Theryn :* il a falsifié sans le savoir ? `[PROPOSITION]` : Theryn a été trompé par un fournisseur anonyme (non nommé).

## M5 — La couronne de paille : Bralok (`q026`) — 5 actes
- *I — La route du sud-est :* 4 brigands ; un point de contrôle ; deux voies (route ouverte / sentier forestier).
- *II — Le camp de Bralok :* camp fortifié léger ; **alerte** si repéré (renforts après 15 s).
- *III — Les captifs :* délivrer des marchands.
- *IV — Bralok (boss, 13 225 PV `[ÉTABLI]`) :* « roi de paille » ; 2 phases : (1) combat de groupe avec 4 brigands ; (2) seul, couronne de paille brûlée, révèle une mini-couronne de métal fendue `[ÉTABLI]` ; **ne dit pas qui la lui a donnée**.
- *V — Retour.*

## M6 — Le choix du registre (`a8_registre`) — 3 actes
- *I — Les preuves :* assembler comptes, reçus, carte.
- *II — Le conseil :* présenter au conseil ; les habitants décident (jamais le héros).
- *III — Transition :* Forêt de Cristal (arc 9).

## Secondaires `[HÉRITÉ]`
- `q025` (8 brigands), `a8_tournoi` (3 manches), `a8_bete` (loup des plaines provisoire), `q031` (route du sel), `q032` (Collecteur : élite 6 200 PV, « marque de prélèvement ») : **niveau 38, disponible après `arc08_termine`** (tranche de l'arc 10, 38–41) ; elle est **retirée de l'arc 12** (46–48) `[VALIDÉ 12/12]`.
- **Dépendances :** M1→(M2/M3)→M4→M5→M6. **Vérification :** les habitants décident ✔ ; combats : brigands, loups, élite, boss ✔.
