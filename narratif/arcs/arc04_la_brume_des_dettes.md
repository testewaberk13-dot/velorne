# Arc 4 — La brume des dettes

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc04.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc03_termine"}` — Sortie : `{"flag": "arc04_termine"}`
- Région(s) : marais

## Quêtes

### `a4_lanternes` — Les lanternes noyées

Donneur : Gobo le passeur · niveau conseillé : 15 · source : Bible A4-01

1. Se rendre : Chercher le premier support — point (36, 100)
2. Se rendre : Chercher le deuxième support — point (60, 110)
3. Vaincre : Écarter les lézards du troisième support — 3 × lezard_marais (apparition lezard_marais)

### `a4_source` — La source trouble

Donneur : Mère Odile, guérisseuse · niveau conseillé : 15 · source : Bible A4-02

1. Se rendre : Premier prélèvement — point (25, 95)
2. Se rendre : Deuxième prélèvement — point (55, 125)
3. Se rendre : Troisième prélèvement — point (75, 105)
4. Parler : [Mère Odile, guérisseuse] Remettre les échantillons à Mère Odile

### `a4_pieux` — Les pieux sous l'eau

Donneur : Brin l'alchimiste · niveau conseillé : 16 · source : Bible A4-03

1. Se rendre : Examiner les pieux à marée basse — point (48, 115)
2. Parler : [Brin l'alchimiste] Montrer les pieux à Brin

### `a4_veilleur` — La chasse au Veilleur des vasières *(secondaire)*

Donneur : Gobo le passeur · niveau conseillé : 16 · source : Bible A4-04 (PROPOSITION de monstre)

1. Parler : [Gobo le passeur] Écouter Gobo
2. Vaincre : Affronter le Veilleur des vasières (forme provisoire : modèle à créer) — 1 × ombre_marais (apparition ombre_marais)
3. Choisir : [Gobo le passeur] La bête défendait une zone de ponte. → La tuer / Détruire ce qui l'attirait et protéger les pêcheurs

### `a4_remedes` — Le registre des remèdes

Donneur : Mère Odile, guérisseuse · niveau conseillé : 17 · source : Bible A4-05 ; lieu jeu3d « la cabane de la guérisseuse »

1. Se rendre : Comparer le registre dans la cabane de la guérisseuse — point (30, 110)
2. Parler : [Mère Odile, guérisseuse] Décider avec Mère Odile

### `a4_digue` — L'attaque sur la digue

Donneur : Brin l'alchimiste · niveau conseillé : 17 · source : Bible 4.28-4.36

1. Vaincre : Défendre la digue — 4 × revenant (apparition revenant)
2. Choisir : [Brin l'alchimiste] Le passeur a transporté les caisses sans connaître leur contenu. Un habitant veut le frapper. → L'en empêcher / Le laisser répondre seul devant le village

### `saga_marais` — Le sceau de Marais de Grisebrume

Donneur : Mère Odile, guérisseuse · niveau conseillé : 18 · source : jeu3d SAGA.marais

1. Vaincre : Vaincre le porteur du sceau : au sud de la forêt, au fond du marais — 1 × boss_marais

### `a4_veille` — Un soir de veille

Donneur : Mère Odile, guérisseuse · niveau conseillé : 18 · source : Bible 4.44, 4.51

1. Se rendre : Rejoindre la veille sur la digue — point (50, 95)

## Dialogues

- `a4_odile_remede` [claude] — Bible 4.11 ; raccord avec le « remède inachevé » de Mère Grisebrume (jeu3d) — PROPOSITION de raccord, à valider. (unique)
- `a4_brin` [bible] —  (unique)
- `a4_gobo` [bible] —  (unique)
- `a4_registre` [bible] — Bible A4-05 et réplique repère de Mère Odile. (unique)
- `a4_veille` [claude] — Bible 4.44-4.51 ; raccord claude avec la chute de Grisebrume. (unique)

Dialogues par origine : bible 3, claude 2
