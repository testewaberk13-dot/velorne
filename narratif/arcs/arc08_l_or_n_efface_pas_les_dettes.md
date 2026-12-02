# Arc 8 — L'or n'efface pas les dettes

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc08.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc07_termine"}` — Sortie : `{"flag": "arc08_termine"}`
- Région(s) : plaines

## Quêtes

### `a8_comptes` — Samir et les comptes

Donneur : Samir, intendant des Blés · niveau conseillé : 31 · source : Bible 8.01-8.10

1. Se rendre : Inspecter le convoi arrêté — point (150, 175)
2. Parler : [Samir, intendant des Blés] Rapporter à Samir

### `a8_familles` — Nahlia et les familles

Donneur : Nahlia la marchande · niveau conseillé : 31 · source : Bible 8.11-8.15

1. Se rendre : Livrer le relais isolé — point (110, 200)
2. Vaincre : Protéger la route du retour — 3 × loup_dore (apparition loup_dore)

### `a8_relais` — Odo et le relais fermé

Donneur : Odo, éleveur des Plaines · niveau conseillé : 32 · source : Bible 8.16-8.20

1. Se rendre : Relever les traces autour des écuries — point (144, 152)
2. Choisir : [Odo, éleveur des Plaines] L'employé a caché des biens pour éviter une saisie. Ce n'est pas un vol pour s'enrichir. → Le défendre devant Odo / Laisser Odo trancher

### `q025` — Routes sûres *(secondaire)*

Donneur : Samir, intendant des Blés · niveau conseillé : — · source : jeu3d SIDEQ.q025

1. Vaincre : Les brigands rançonnent nos convois. Élimines-en <b>8</b>. — 8 × brigand (apparition brigand)

### `a8_tournoi` — Le tournoi d'Iséria *(secondaire)*

Donneur : Iséria, oracle des défis · niveau conseillé : 32 · source : Bible 8.26-8.30

1. Parler : [Iséria, oracle des défis] S'inscrire auprès d'Iséria
2. Vaincre : Remporter les manches (adversaires d'entraînement) — 3 × brigand (apparition brigand)

### `a8_carte` — Theryn et la piste falsifiée

Donneur : Theryn, maître de l'Arène · niveau conseillé : 33 · source : Bible 8.31-8.35

1. Parler : [Samir, intendant des Blés] Comparer la carte aux reçus de Samir
2. Parler : [Theryn, maître de l'Arène] Revenir voir Theryn

### `a8_bete` — La bête des herbes hautes *(secondaire)*

Donneur : Rhovan, marchand des routes · niveau conseillé : 33 · source : Bible 8.36-8.40 (PROPOSITION de monstre)

1. Vaincre : Affronter la bête des herbes hautes (forme provisoire) — 1 × loup_dore (apparition loup_dore)
2. Parler : [Rhovan, marchand des routes] Revenir voir Rhovan

### `q026` — La couronne de paille

Donneur : Samir, intendant des Blés · niveau conseillé : 34 · source : jeu3d SIDEQ.q026

1. Vaincre : <b>Bralok</b>, qui se dit roi des brigands, campe au sud-est des plaines. Mets fin à son règne. — 1 × boss_plaines

### `q031` — La route du sel *(secondaire)*

Donneur : Kharim le caravanier · niveau conseillé : 34 · source : jeu3d MISSIONS.q031

1. Se rendre : Examiner le puits de sel de l'oasis — point (120, 232)
2. Se rendre : Examiner le moulin brûlé des Plaines d'Or — point (120, 160)
3. Parler : [Samir, intendant des Blés] Interroger Samir, au Hameau des Blés

### `a8_registre` — Le choix du registre

Donneur : Samir, intendant des Blés · niveau conseillé : 34 · source : —

1. Parler : [Samir, intendant des Blés] Présenter les preuves au conseil

## Dialogues

- `a8_samir` [bible] —  (unique)
- `a8_iseria` [bible] —  (unique)
- `a8_rhovan` [bible] —  (unique)
- `a8_registre` [claude] — Bible 8.51-8.55 : les habitants décident ; le joueur expose les preuves. (unique)

Dialogues par origine : bible 3, claude 1
