# Arc 6 — Les épaves n'ont pas oublié

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc06.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc05_termine"}` — Sortie : `{"flag": "arc06_termine"}`
- Région(s) : cote

## Quêtes

### `a6_signal` — Le signal dans la brume

Donneur : Nyméa, capitaine du port · niveau conseillé : 23 · source : Bible A6-01

1. Parler : [Nyméa, capitaine du port] Écouter Nyméa
2. Se rendre : Rejoindre le bateau sans équipage — point (22, 190)
3. Se rendre : Sauver le marin réfugié sur un îlot — point (10, 200)

### `q017` — Les noyés de la baie *(secondaire)*

Donneur : Nyméa, capitaine du port · niveau conseillé : — · source : jeu3d SIDEQ.q017

1. Vaincre : Les pirates noyés remontent des épaves la nuit. Renvoie-en <b>6</b> au fond. — 6 × pirate_noye (apparition pirate_noye)

### `a6_epaves` — Les trois épaves

Donneur : Corven le marin · niveau conseillé : 23 · source : Bible A6-02

1. Se rendre : Inspecter l'épave de la Fortune grise — point (70, 200)
2. Se rendre : Inspecter l'épave récente — point (55, 205)

### `q018` — Le capitaine qui ne meurt pas

Donneur : Nyméa, capitaine du port · niveau conseillé : 24 · source : jeu3d SIDEQ.q018

1. Vaincre : Le <b>Capitaine Morne</b> commande les noyés depuis l'épave à l'est du port. Libère la baie. — 1 × boss_cote

### `q023` — Le journal de la Fortune grise *(secondaire)*

Donneur : Nyméa, capitaine du port · niveau conseillé : 20 · source : jeu3d MISSIONS.q023

1. Se rendre : Trouver l'épave de la Fortune grise, au sud-est de la côte — point (70, 200)
2. Se rendre : Lire le registre du phare éteint, à l'ouest de la côte — point (22, 158)
3. Parler : [Maelor, maître du port] Interroger Maelor, au port du Fjord des Baleines

### `a6_neria` — Le doute envers Néria

Donneur : Nyméa, capitaine du port · niveau conseillé : 25 · source : Bible A6-04, 6.29-6.31

1. Parler : [Néria, voyageuse] Interroger Néria sans l'accuser
2. Se rendre : Escorter le témoin jusqu'au phare et le rallumer — point (22, 158)
3. Vaincre : Repousser ceux qui veulent capturer le témoin — 3 × pirate_noye (apparition pirate_noye)

### `a6_croc` — La chasse au Croc-de-marée *(secondaire)*

Donneur : Sira la charpentière · niveau conseillé : 25 · source : Bible A6-05 (PROPOSITION de monstre)

1. Vaincre : Affronter le Croc-de-marée entre les rochers (forme provisoire) — 1 × crabe_epave (apparition crabe_epave)

### `a6_cap` — Le cap vers l'archipel

Donneur : Sira la charpentière · niveau conseillé : 26 · source : Bible 6.40-6.52

1. Parler : [Corven le marin] Rassembler les derniers indices avec Corven

## Dialogues

- `a6_nymea` [bible] —  (unique)
- `a6_neria` [bible] —  (unique)
- `a6_neria_promesse` [claude] — 
- `a6_seraphel` [claude] — Bible 6.40-6.47 ; l'île noire et Séraphel restent conformes à l'indice du jeu (« le dernier gardien d'Aether désigne l'île noire au sud-est »). (unique)

Dialogues par origine : bible 2, claude 2
