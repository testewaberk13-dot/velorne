# Arc 13 — La Citadelle de Malvorak

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc13.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc12_termine"}` — Sortie : `{"flag": "arc13_termine"}`
- Région(s) : citadelle

## Quêtes

### `a13_depart` — La décision de partir

Donneur : edran · niveau conseillé : 49 · source : Bible 13.01-13.05

1. Parler : [edran] Parler à Édran avant la Citadelle
2. Parler : [Kaelor, chevalier repenti] Retrouver Kaelor aux abords de la Citadelle

### `a13_chevaliers` — Les chevaliers déchus

Donneur : Kaelor, chevalier repenti · niveau conseillé : 49 · source : Bible 13.06-13.20

1. Se rendre : Passer la bannière déchirée — point (215, 100)
2. Choisir : [Kaelor, chevalier repenti] Les chevaliers refusent le passage et somment Kaelor de répondre de son ancienne loyauté. → Laisser Kaelor parler / Intervenir dans le débat
3. Vaincre : Forcer le passage si les négociations échouent — 3 × chevalier_demon (apparition chevalier_demon)

### `chev` — Libérer les chevaliers *(secondaire)*

Donneur : Esprit d'Aldaran · niveau conseillé : — · source : jeu3d SIDEQ.chev

1. Vaincre : Les chevaliers démons étaient mes soldats. Libère-les : détruis-en <b>4</b>. — 4 × chevalier_demon

### `a13_echos` — Les échos du Sceau noir

Donneur : Kaelor, chevalier repenti · niveau conseillé : 50 · source : Bible 13.21-13.25

1. Vaincre : Affronter les quatre Échos : obéissance, peur, ambition, protection devenue contrôle — 4 × garde_ossements (apparition garde_ossements)

### `a13_aldaran` — Les souvenirs d'Aldaran

Donneur : Esprit d'Aldaran · niveau conseillé : 50 · source : Bible 13.26-13.40

1. Parler : [Esprit d'Aldaran] Écouter l'Esprit d'Aldaran
2. Se rendre : Classer les archives scellées — point (240, 100)

### `a13_malvorak` — La chambre de Malvorak

Donneur : Kaelor, chevalier repenti · niveau conseillé : 51 · source : Bible 13.41-13.50

1. Vaincre : Affronter Malvorak — 1 × boss_malvorak
2. Se rendre : Écouter les dernières paroles de Malvorak — point (246, 108)

### `a13_rapport` — Le rapport d'Édran

Donneur : edran · niveau conseillé : 51 · source : —

1. Parler : [edran] Remettre le rapport à Édran

## Dialogues

- `a13_edran` [claude] — Bible 13.02. (unique)
- `a13_kaelor` [bible] — Bible 13.03 et réplique repère. Dans le jeu, Kaelor est « libéré à sa chute » : sa fiche suit désormais la Bible (CHOIX n° 96). (unique)
- `a13_offre` [claude] — 
- `a13_aldaran` [bible] — Réplique repère d'Aldaran (bible) et 13.26-13.30 : souvenirs limités. (unique)
- `a13_oui` [claude] — Citation source (jeu3d BOSS_LINKS.boss_malvorak, reprise par la Bible) ; l'auteur de la proposition reste non nommé (Bible 13.47). (unique)
- `a13_rapport` [claude] — Bible 13.51-13.55. (unique)

Dialogues par origine : bible 2, claude 4
