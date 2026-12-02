# Arc 11 — Les mirages ont une mémoire

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc11.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc10_termine"}` — Sortie : `{"flag": "arc11_termine"}`
- Région(s) : oasis

## Quêtes

### `a11_canal` — Ilyane et la source

Donneur : Ilyane, gardienne de l'oasis · niveau conseillé : 42 · source : Bible 11.06-11.10

1. Se rendre : Dégager la vanne ensablée — point (150, 235)
2. Parler : [Ilyane, gardienne de l'oasis] Rapporter à Ilyane

### `a11_routes` — Kharim et les routes mouvantes

Donneur : Kharim le caravanier · niveau conseillé : 42 · source : Bible 11.11-11.15

1. Se rendre : Retrouver le cairn renversé — point (170, 255)
2. Vaincre : Traverser la tempête de sable — 3 × scorpion_mirage (apparition scorpion_mirage)
3. Parler : [Kharim le caravanier] Revenir voir Kharim

### `q027` — Le sel et le sable *(secondaire)*

Donneur : Ilyane, gardienne de l'oasis · niveau conseillé : — · source : jeu3d SIDEQ.q027

1. Vaincre : Les scorpions des mirages attaquent la route du sel. Élimines-en <b>8</b>. — 8 × scorpion_mirage (apparition scorpion_mirage)

### `a11_jarres` — Les réserves disparues

Donneur : Ilyane, gardienne de l'oasis · niveau conseillé : 43 · source : Bible 11.16-11.20

1. Se rendre : Inspecter le dépôt près du puits de sel — point (120, 232)
2. Choisir : [Ilyane, gardienne de l'oasis] La personne qui a caché les jarres avait peur. Comment l'annoncer ? → En privé / Devant le conseil

### `a11_mirage` — Le mirage au bassin *(secondaire)*

Donneur : Ilyane, gardienne de l'oasis · niveau conseillé : 43 · source : —

1. Se rendre : Observer le bassin au coucher du soleil — point (142, 240)

### `a11_cartes` — La chambre des cartes

Donneur : Kharim le caravanier · niveau conseillé : 44 · source : Bible 11.26-11.30, 11.41-11.45

1. Se rendre : Entrer dans le caravansérail — point (110, 270)
2. Vaincre : Repousser ce qui hante le caravansérail — 3 × momie_ancienne (apparition momie_ancienne)

### `q028` — Le djinn qui ment

Donneur : Ilyane, gardienne de l'oasis · niveau conseillé : 44 · source : jeu3d SIDEQ.q028

1. Vaincre : <b>Azhar</b> fait boire aux voyageurs l'eau de ses mirages. Il se cache au sud-est de l'oasis. — 1 × boss_oasis

### `a11_conseil` — La confrontation du conseil

Donneur : Ilyane, gardienne de l'oasis · niveau conseillé : 45 · source : —

1. Parler : [Ilyane, gardienne de l'oasis] Présenter les preuves au conseil

## Dialogues

- `a11_ilyane` [bible] —  (unique)
- `a11_kharim` [bible] —  (unique)
- `a11_mirage` [claude] — Bible 11.31-11.35 : ne pas confirmer une apparition. (unique)
- `a11_conseil` [claude] — Bible 11.46-11.58 ; réplique repère d'un habitant (bible). (unique)

Dialogues par origine : bible 2, claude 2
