# Les trois dragons légendaires — boss 022 à 024

**Source :** décision du créateur du 02/12/2026 (ajout majeur). Le registre des boss passe de 21 à 24.
**Statut :** l'ajout, la difficulté ultime, l'intégration à l'histoire et les quêtes obligatoires sont **validés** par le créateur.
Tout le reste est une **PROPOSITION** à relire : lieux exacts, chronologie, textes, attaques, chiffres, conséquences.

## Résumé

| N° | Dragon | Région envisagée | Quête (obligatoire) | Ouverte après | Débloque | Conséquence sur le monde |
|---|---|---|---|---|---|---|
| 022 | Varkharys, le Dévoreur de soleils | Cratère de Cendrefeu (160, 95) | `dr_varkharys` | épreuve des âmes (`q069`) | épreuve du volcan (`q070`) | moins de cendres à Cendrefeu |
| 023 | Néragor, le Fléau des abysses | Archipel des Sirènes (33, 388) | `dr_neragor` | épreuve des astres (`q071`) | seuil des dragons (`q072`) | plus de tempêtes dans l'Archipel |
| 024 | Tharz ul, le Briseur des cieux | Îles flottantes d'Aether (147, 384) | `dr_tharzul` | premier regard (`a16_seuil`) | les trois clans (`a16_clans`) | le vent d'Aether retombe |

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

### 024 — Tharz ul (cieux, garde ses distances)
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

## Vérification avec la Bible scénaristique — points à trancher
1. **Bible 16.05.** La première rencontre avec un dragon se termine par une *négociation* et non par un combat obligatoire. Avec cet ajout, la première rencontre devient Varkharys, un combat obligatoire dès l'arc 15. Le jeu avait déjà le « Dragon du seuil » (jeu3d) avant l'arc 16. **Contradiction signalée : à trancher.**
2. **Bible 16.02 et 16.08.** Les dragons ne sont pas des « ennemis interchangeables » et ils jugent la façon dont le groupe a traité les créatures. J'ai écrit la défaite comme un **retrait** : le dragon se retire, il n'est pas tué. **À valider.**
3. **Bible 15.50.** Le seuil s'ouvre quand les cinq épreuves sont validées. J'ajoute une condition : Néragor vaincu, car la route du seuil longe l'Archipel. **À valider.**
4. **Bible 16.24.** Une tempête perturbe les routes aériennes. C'est ce qui relie Tharz ul au blocage de « Les trois clans » : cohérent.
5. **Bible arc 16 :** « les noms et lignées de dragons ne sont pas fixés sans source ». Les trois noms viennent maintenant du créateur : compatible. Aucune lignée ni aucun lien avec les clans n'a été inventé.
6. **Mystères (Aether, Nyx…) :** rien n'est révélé. « Aether » n'apparaît que comme nom de région.

## Pas encore fait
- **Modèle 3D :** les dragons utilisent le corps provisoire des ennemis (capsule).
- **Arènes :** pas d'arènes dédiées. Les dragons apparaissent sur un terrain existant, vérifié atteignable à pied.
- **Récompenses :** pas de récompense propre pour l'instant, hormis l'XP et l'or des données.
- **Équilibrage :** les chiffres sont à régler en jouant. Rien n'a été essayé en main.
