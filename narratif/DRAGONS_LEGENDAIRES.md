# Les trois dragons légendaires — boss 022 à 024

**Source :** décision du créateur du 02/12/2026 (ajout majeur). Le registre des boss passe de 21 à 24.
**Statut :** sont **validés** par le créateur :
- l'ajout, la difficulté ultime, l'intégration à l'histoire et les quêtes obligatoires ;
- (02/12, 2ᵉ message) la négociation avec le Grand Dragon, les trois frères devenus fous, leur retrait avec remerciement ;
- la condition « Néragor vaincu » pour le seuil.
Tout le reste est une **PROPOSITION** à relire : lieux exacts, chronologie, textes, attaques, chiffres, conséquences.

## Le Grand Dragon et ses trois frères (décision du créateur, 02/12)
- **La première rencontre avec un dragon est une négociation.** Arc 15, juste après l'arrivée de Maître Odran : quête `a15_grand_dragon`, « La parole d'Ysgarath ».
- **Le déroulé :**
  - Odran prévient : un dragon très ancien attend sur les hauteurs de Hurlevents, devant le seuil encore fermé ;
  - le Grand Dragon ne vient pas se battre : il raconte que trois de ses frères ont perdu la raison ;
  - il demande de les ramener à la raison, pas de les tuer ;
  - ce n'est pas pour tout de suite : Odran reconnaîtra le moment venu.
- **La mission :** elle est consignée (drapeau `freres_mission`). Les trois quêtes des frères s'ouvrent plus tard dans l'histoire, voir le tableau ci-dessous.
- **La fin de chaque combat :** le frère vaincu reprend ses esprits, se retire et remercie. Aucun n'est tué.
- **Nom du Grand Dragon : Ysgarath, l'Ancien des cimes.** Le créateur m'a demandé de l'inventer (02/12). J'ai vérifié qu'il n'existe nulle part ailleurs dans le jeu ni dans la Bible.

## Résumé

| N° | Dragon | Région envisagée | Quête (obligatoire) | Ouverte après | Débloque | Conséquence sur le monde |
|---|---|---|---|---|---|---|
| 022 | Varkharys, le Dévoreur de soleils | Cratère de Cendrefeu (160, 95) | `dr_varkharys` | épreuve des âmes (`q069`) | épreuve du volcan (`q070`) | moins de cendres à Cendrefeu |
| 023 | Néragor, le Fléau des abysses | Archipel des Sirènes (33, 388) | `dr_neragor` | épreuve des astres (`q071`) | seuil des dragons (`q072`) | plus de tempêtes dans l'Archipel |
| 024 | Tharz'ul, le Briseur des cieux | Îles flottantes d'Aether (147, 384) | `dr_tharzul` | premier regard (`a16_seuil`) | les trois clans (`a16_clans`) | le vent d'Aether retombe |

Les trois quêtes sont données par Maître Odran (il connaît les signes des dragons, Bible 16.04).
Chaque quête suit le même schéma : observer le territoire, affronter le dragon, constater le changement, revenir voir Odran.
Les dragons ne remplacent aucun boss : Ignaroth, Nérissa et Séraphel restent les boss de leur région. Les arènes des dragons sont placées à 30-45 m de ces boss.

## Fiches PvE (PROPOSITION)

Règles communes (règle 6 du créateur) :
- **Annonce :** chaque attaque est annoncée au moins 0,9 s à l'avance (cercle ou bande colorée au sol). Rouge : non gardable. Jaune : parable. Bleu : à esquiver.
- **Abri :** les attaques qui couvrent toute l'arène laissent toujours un abri atteignable à pied pendant l'annonce.
- **Forces :** courant et vent restent plus faibles que la marche du héros.
- **Pas d'invincibilité :** même plongé sous l'eau, Néragor encaisse 30 % des dégâts.
- **Pas de blocage :** les contrôles deviennent un bref ralentissement, et un garde-fou empêche le dragon de rester figé.
- **Phases :** trois phases, à 100 %, 66 % et 33 % des PV.

### 022 — Varkharys (soleil, corps à corps)
- **Statistiques :** 150 000 PV, 260 dégâts de base. Faiblesse : glace. Résiste au feu (90 %) et à la lumière (50 %).
- **Phase 1 :**
  - griffes, parables ;
  - rayon solaire en ligne, à esquiver ;
  - pluie de braises sur la position du héros.
- **Phase 2 :**
  - **Zénith** : trois ombres apparaissent près du héros et tout le reste de l'arène brûle ;
  - les rayons laissent le sol brûlant.
- **Phase 3 :** piqué depuis le ciel sur la position annoncée.
- **Ce que le combat demande :** lire le ciel, rejoindre une ombre au bon moment, contourner le sol brûlant.

### 023 — Néragor (abysses, distance moyenne)
- **Statistiques :** 165 000 PV, 250 dégâts. Faiblesse : foudre. Résiste à l'eau (90 %) et à la glace (50 %).
- **Phase 1 :**
  - morsure, parable ;
  - salve de jets d'eau ;
  - coup de queue qui balaie l'arrière et les flancs.
- **Phase 2 :**
  - **Plongée** : il encaisse beaucoup moins, puis surgit sous la position annoncée ;
  - **Marée** : trois vagues en anneau, avec un creux entre chacune.
- **Phase 3 :** **Tourbillon** qui attire le héros vers une zone dangereuse ; il faut marcher à contre-courant.
- **Ce que le combat demande :** attendre qu'il remonte, se placer dans le creux des vagues, garder ses forces pour sortir du tourbillon.

### 024 — Tharz'ul (cieux, garde ses distances)
- **Statistiques :** 175 000 PV, 270 dégâts. Faiblesse : terre. Résiste à la foudre (90 %) et au vent (50 %).
- **Phase 1 :**
  - éclairs en chaîne, qui visent là où le héros va ;
  - souffle de foudre en ligne ;
  - piqué.
- **Phase 2 :**
  - la foudre tombée laisse des **paratonnerres** pendant 14 s ;
  - **Jugement** : seuls les paratonnerres protègent ; si aucun n'est à portée, la foudre en plante un près du héros ;
  - **Charge statique** : rester immobile plus de 2 s attire un éclair annoncé.
- **Phase 3 :** un vent tournant pousse le héros.
- **Ce que le combat demande :** retenir où la foudre est tombée, rester en mouvement, se servir du vent.

## Vérification avec la Bible scénaristique
1. **Bible 16.05 (première rencontre = négociation) : réglé.** La négociation avec le Grand Dragon précède tout combat contre un dragon (vérifié par un test).
2. **Bible 16.02 et 16.08 : réglé.** Les frères ne meurent pas, ils se retirent et remercient.
3. **Bible 15.50 : validé.** Le seuil demande aussi que Néragor ait été vaincu.
4. **Bible 16.24 :** la tempête qui coupe les routes aériennes, c'est Tharz'ul. Cohérent.
5. **Noms :** donnés par le créateur. Le nom « Tharz'ul » prend une apostrophe (choix laissé à Claude). Aucune lignée ni aucun lien avec les clans n'est inventé.
6. **Le « Dragon du seuil »** de jeu3d (`q072`) reste un combat, après la négociation. Décision du créateur (02/12).

## Pas encore fait
- **Modèle 3D :** pas de vrai modèle. Depuis N4, les dragons ont une silhouette de dragon en primitives (`DragonModel`).
- **Arènes :** pas d'arènes dédiées. Les dragons apparaissent sur un terrain existant, vérifié atteignable à pied.
- **Récompenses :** pas de récompense propre pour l'instant, hormis l'XP et l'or des données.
- **Équilibrage :** les chiffres sont à régler en jouant. Rien n'a été essayé en main.
