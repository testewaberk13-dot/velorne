# Arc 4 — La brume des dettes (Marais de Grisebrume) — refonte `[PROPOSITION]`
Niveaux 15–18 `[ÉTABLI]`. Entrée `arc03_termine` → sortie `arc04_termine` (caisses vers Cendrefeu).
**Existant `[ÉTABLI]` :** contamination de l'eau, carnet de Brin, témoin silencieux, barque à cire noire, pieux sous l'eau, Veilleur des vasières (facultatif), registre des remèdes, passeur Gobo (passage secret), digue attaquée, confession de Mère Odile (remède incomplet caché), cire noire, boss Mère Grisebrume (5 200 PV, « remède inachevé »), raccord claude : Odile garde le dernier remède de Grisebrume (À VALIDER).
**Bestiaire :** chasseur des marais 300 (lancer de harpon court), ombre du marais 210, revenant noyé 180 (archer), moustique géant 110, sirène des brumes 280, gelée corrompue 90 (arc 1), boss Grisebrume.
**Lieux :** lanternes (36,100) (60,110), prélèvements (25,95) (55,125) (75,105), pieux (48,115), cabane de la guérisseuse (30,110), digue (50,95).
**Tonalité :** dette et silence ; peu de monstres « méchants », beaucoup de gens qui ont caché quelque chose par peur. Mécanique transverse `[PROPOSITION]` : **marée** (zones submergées selon un cycle ; certains passages ne s'ouvrent qu'à marée basse).

## M1 — Les lanternes noyées (`a4_lanternes`) — 3 actes
- *I — Le support 1 (36,100) :* plateformes sur pilotis ; moustiques géants (nuées, piqué).
- *II — Le support 2 (60,110) :* marée montante ; il faut agir avant la crue (temps, 90 s).
- *III — Le support 3 :* 3 chasseurs des marais (lancer de harpon, couvert dans les roseaux) ; Gobo, passeur, regarde sans intervenir `[ÉTABLI]`.
- Récompense `[HÉRITÉ]`. Transition : Gobo.

## M2 — La source trouble (`a4_source`) — 4 actes
- *I-III — Trois prélèvements :* (25,95) clairière à ombres du marais ; (55,125) étang à sirènes des brumes (leurres sonores) ; (75,105) vase profonde (sable mouvant).
- *IV — Mère Odile :* analyse ; elle détourne la conversation sur les remèdes. Alimente M5.

## M3 — Les pieux sous l'eau (`a4_pieux`) — 3 actes
- *I — La marée basse (48,115) :* attendre ou plonger ; examiner les pieux.
- *II — Les marques :* cire noire sur les pieux `[ÉTABLI]` ; barque abandonnée avec un témoin silencieux (PNJ qui ne parle pas).
- *III — Brin :* confrontation : Brin a vu la barque passer ; carnet ; aucune accusation prouvée.

## M4 — Le registre des remèdes (`a4_remedes`) — 3 actes
- *I — La cabane (30,110) :* comparer le registre aux ventes ; exploration d'une cave (butin).
- *II — La preuve :* le registre montre un remède incomplet retiré.
- *III — Décision avec Odile `[ÉTABLI]` :* elle avoue le remède caché (confession, `a4_odile_remede` `[À VALIDER]`).

## M5 — L'attaque sur la digue (`a4_digue`) — 4 actes
- *I — Préparation :* renforcer la digue (3 postes) ; Brin pose des pièges à sel (`[PROPOSITION]` : ralentit les revenants).
- *II — L'attaque :* **défense** de la digue en 3 vagues justifiées (un faux signal les attire) : 4 revenants noyés (archers) + 2 ombres du marais ; la vague 3 contient un revenant « chef » (élite par rôle, existant).
- *III — Le passeur accusé `[ÉTABLI]` :* Gobo a transporté des caisses sans connaître leur contenu ; un habitant veut le frapper.
- *IV — Le choix `[ÉTABLI]` :* l'en empêcher ou le laisser répondre seul.
- Événement : crue soudaine à la vague 3 (zone dangereuse).

## M6 — Le sceau de Grisebrume : Mère Grisebrume (`saga_marais`) — 5 actes
- *I — Le chemin du sud :* vase, brume réduisant la visibilité ; chasseurs et ombres.
- *II — La clairière aux lanternes :* retrouver les anciennes lanternes de Grisebrume (balises) pour dissiper la brume.
- *III — Grisebrume (boss, 5 200 PV `[ÉTABLI]`) :* ombres invoquées, vagues de brume ; **mécanique** : les lanternes réduisent ses défenses ; elle porte un « remède inachevé » `[ÉTABLI]`.
- *IV — Le remède :* elle tient dans sa main un remède incomplet ; **Odile reconnaît l'écriture** `[PROPOSITION, À VALIDER]`.
- *V — La conséquence :* l'eau s'éclaircit ; la veille (M7).

## M7 — Un soir de veille (`a4_veille`) — 1 acte (scène)
- Veille sur la digue ; dialogues `a4_veille` ; transition : caisses vers Cendrefeu. Choix : aucun.

## Secondaires `[HÉRITÉ]`
- `a4_veilleur` (ombre du marais provisoire, choix tuer/détruire ce qui l'attire).
- **Dépendances :** M1→M2→(M3/M4)→M5→M6→M7. **Vérification :** chaînage ✔ ; Odile/Grisebrume cohérents (À VALIDER) ✔ ; combats : harcèlement, défense, boss ✔ ; incohérence PV : Grisebrume 5 200 < Kragh (voir conventions).
