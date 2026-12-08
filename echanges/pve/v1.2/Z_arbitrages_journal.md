# PARTIE IV — RÉCAPITULATIF DES ARBITRAGES ET JOURNAL v1.2

## Z.1 Décisions qui attendent le créateur

### Doublons relevés dans les fiches existantes (le plus important)

| Boss | Problème | Proposition |
|---|---|---|
| 011 Azhar | 8 noms de patterns identiques à ceux de Zahrak | Nouveaux noms et identité « le djinn qui ment » (lot B) |
| 012 Gorvak | P06, P07 et P09 reprennent IGN-05, 07 et 09 | Il est la forge, et le joueur le pousse à surchauffer (lot C) |
| 015 Hrafn | P05 reprend GRK-09, et P03, P04 sont proches de GRK-06, 07 | Le raid et la glace, le pavois planté (lot C) |
| 016 Nérissa | P03 reprend l'ombre de Vaelor et les témoins d'Azhar | Écho sonore sans corps, niches qu'on peut briser (lot C) |
| 020 Pyrrhos | P10 a le même nom que IGN-09 | « La dernière systole » (lot C) |
| DR-02 Néragor | P01 reprend Skald P03 | Pression liée à la profondeur (lot D) |
| DR-03 Tharz'ul | P07 reprend DR-01 P08 | Brèche sur le dernier paratonnerre (lot D) |
| 014 Vaelor | VAE-10 est proche de BRA-08 | Le salut d'honneur contre le mensonge (lot E) |
| 021 Oracle | ORA-11 reprend l'adaptation de Malvorak, ORA-05 l'indice de Zahrak | « Futur borné » qui annonce l'avenir, fil de lumière (lot E) |

### Mécaniques transverses nouvelles (une par boss, toutes PROPOSITION v1.2)

- **Lot A :**
  - Zahrak : écart du Sultan ;
  - Kragh : lecture de fuite ;
  - Grisebrume : geste en trois temps ;
  - Ignaroth : pression de l'atelier.
- **Lot B :**
  - Morne : roulis ;
  - Bralok : la bande ;
  - Lumenor : résonance des cristaux ;
  - Ssyrath : corps posé ;
  - Azhar : mensonge et lampe.
- **Lot C :**
  - Gorvak : chaleur du cœur et armure ;
  - Skald : rose des vents ;
  - Hrafn : glace du fjord ;
  - Nérissa : grammaire du chant et niches d'écho ;
  - Durgrim : réseau de veines ;
  - Pyrrhos : tempo et vannes.
- **Lot D :**
  - Varkharys : soleil captif ;
  - Néragor : trois profondeurs ;
  - Tharz'ul : paratonnerres et charge statique ;
  - folie et lucidité, commune aux trois dragons.
- **Lot E :** les modules `LectureSouverain`, `OmbreRetard`, `Cadran`, `Foyers` et `TroisVoix`.

### Autres points

- Les seuils de phase des dragons : 70/35 dans les fiches v0.2, contre 66/33 dans le document des dragons.
- La graphie « Tharz'ul » ou « Tharzul ».
- L'addendum Malvorak v0.3, présent trois fois dans le dossier v1.1.
- Le boss du prototype vertical : la v1.2 propose Vaelor.
- Le statut `brise_garde` (GRK-04) et la parade des projectiles, qui dépendent du système de garde du joueur dans UE5.

## Z.2 Exclusivités (règle anti-doublon de la v1.2)

| Mécanique | Réservée à |
|---|---|
| Garde frontale persistante avec compteur | Grakhul |
| Leurre de position unique, sans dégâts, indice d'ombre | Zahrak |
| Prédiction de la trajectoire du joueur (dernière seconde) | Kragh |
| Interruption au deuxième temps du geste | Mère Grisebrume |
| Pression de l'arène que le joueur refroidit | Ignaroth |
| Arène qui penche | Morne |
| Puissance qui baisse avec les renforts | Bralok |
| Réaction en chaîne de cristal en cristal | Lumenor |
| Corps qui sert de mur et d'anneau | Ssyrath |
| Télégraphes mensongers et lampe véridique | Azhar |
| Chaleur interne que le joueur fait monter | Gorvak |
| Ombres de vent et déviation des projectiles | Skald |
| Le boss qui tombe à travers la glace | Hrafn |
| Écho sonore réfléchi par des niches | Nérissa |
| Veines de mithral au sol | Durgrim |
| Horloge de toute l'arène et vannes de lave | Pyrrhos |
| Ombres mobiles qui protègent de la lumière | Varkharys |
| Pression liée à la profondeur | Néragor |
| Paratonnerres et charge statique | Tharz'ul |
| Mémoire longue d'habitudes | Malvorak |
| Ombre qui rejoue l'épée après un retard fixe | Vaelor |
| Cadran qui annonce l'étape suivante | Séraphel |
| Foyers qui grandissent et se reproduisent | Nyrathos |
| Positions passées du joueur, et trois voix | Oracle enfoui |

## Z.3 Ce qui est fait, et ce qui ne l'est pas

- **Fait, sur papier :**
  - les 24 boss approfondis, avec dix rubriques par pattern ;
  - pour chacun : introduction, mécanique transverse, phases précisées, combinaisons, interdits, conclusion ;
  - un cadre d'implémentation UE5 commun.
- **Pas fait :**
  - rien n'est programmé ni testé dans Unreal Engine 5 ;
  - aucune valeur chiffrée n'est décidée ;
  - aucun texte de dialogue n'est écrit (remerciements des dragons, répliques) ;
  - l'Arc 17 n'est pas touché.

## Z.4 Journal des versions

- **v1.1, 2 décembre 2026 :** dossier consolidé (parties I à III).
- **v1.2, 8 décembre 2026 :**
  - ajout de la partie IV, lots A à E ;
  - parties I à III conservées à l'identique (vérification automatique : 3 610 paragraphes sur 3 610, dans l'ordre, et les 10 tableaux) ;
  - passage de la technique à Unreal Engine 5 ;
  - deux corrections faites en cours de travail : les « veines » d'abord données à Lumenor, qui appartiennent à Durgrim, et les positions passées d'abord données à Tharz'ul, qui appartiennent à l'Oracle.
