# Arc 12 — Le tournoi des peuples libres

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc12.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc11_termine"}` — Sortie : `{"flag": "arc12_termine"}`
- Région(s) : plaines, cristal, monts

## Quêtes

### `a12_invitation` — Le retour des routes

Donneur : Samir, intendant des Blés · niveau conseillé : 46 · source : Bible 12.01-12.05

1. Parler : [Samir, intendant des Blés] Recevoir l'invitation de Samir
2. Vaincre : Escorter les derniers convois des familles de Nahlia — 4 × brigand (apparition brigand)

### `a12_arene` — L'Arène des Échos

Donneur : Iséria, oracle des défis · niveau conseillé : 46 · source : Bible 12.06-12.20

1. Parler : [Iséria, oracle des défis] Écouter les règles d'Iséria
2. Se rendre : Retrouver le rival dans les coulisses — point (146, 182)
3. Vaincre : Qualifications : cibles mobiles et parcours — 3 × loup_dore (apparition loup_dore)
4. Choisir : [Iséria, oracle des défis] Troisième épreuve : un concurrent blessé, le chrono qui tourne. → Aider le concurrent / Courir au chrono

### `a12_finale` — La finale interrompue

Donneur : Iséria, oracle des défis · niveau conseillé : 47 · source : Bible 12.36-12.50

1. Vaincre : Finale contre le rival (manches d'exhibition) — 2 × brigand (apparition brigand)
2. Parler : [Iséria, oracle des défis] Enquêter dans les coulisses
3. Choisir : [Theryn, maître de l'Arène] Le rival veut régler l'affaire par un duel privé contre celui qui a soupçonné un de ses proches. → Le convaincre de préserver les preuves / L'accompagner pour éviter l'escalade / Le laisser partir

### `a12_cristal` — La route de la Forêt de Cristal

Donneur : Aelion, archéologue · niveau conseillé : 47 · source : Bible 12.51-12.55

1. Parler : [Aelion, archéologue] Montrer les marques à Aelion
2. Se rendre : Écouter les quatre notes du cercle des sylphes — point (270, 205)

### `q029` — Les cols gardés *(secondaire)*

Donneur : Haldor, seigneur de la forteresse · niveau conseillé : — · source : jeu3d SIDEQ.q029

1. Vaincre : Les harpies empêchent les mineurs de passer. Abats-en <b>8</b>. — 8 × harpie (apparition harpie)

### `q032` — Le péage de fer *(secondaire)*

Donneur : Haldor, seigneur de la forteresse · niveau conseillé : 38 · source : jeu3d MISSIONS.q032

1. Se rendre : Trouver la barrière du col du péage — point (236, 262)
2. Vaincre : Vaincre le Collecteur — 1 × collecteur (apparition collecteur)
3. Choisir : [Haldor, seigneur de la forteresse] Haldor regarde les sacs que tu as rapportés. « Que faisons-nous de tout cela ? » → Tout rendre aux caravanes / Garder le fer pour la forteresse / Créer un vrai péage, juste, pour entretenir la route

### `q030` — Le roi de fer

Donneur : Haldor, seigneur de la forteresse · niveau conseillé : 48 · source : jeu3d SIDEQ.q030

1. Vaincre : Vaincre Gorvak, golem-roi des forges — 1 × boss_monts
2. Parler : [Haldor, seigneur de la forteresse] Rapporter à Haldor

### `a12_champion` — Un champion sans couronne

Donneur : Iséria, oracle des défis · niveau conseillé : 48 · source : —

1. Parler : [Iséria, oracle des défis] Revenir aux Plaines d'Or

## Dialogues

- `a12_samir` [bible] —  (unique)
- `a12_iseria` [bible] —  (unique)
- `a12_rival` [bible] — Réplique repère du rival (bible) ; le rival n'a pas de nom dans la Bible. (unique)
- `a12_fragment` [claude] — Bible 12.31-12.45. Theryn est le maître de l'Arène dans le jeu ; la construction de l'Arène est replacée avant la chute de Malvorak (CHOIX n° 96). (unique)
- `a12_champion` [claude] — Bible 12.61-12.65. (unique)

Dialogues par origine : bible 3, claude 2
