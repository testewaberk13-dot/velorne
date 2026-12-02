# Arc 16 — Le Monde des Dragons

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc16.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc15_termine"}` — Sortie : `{"flag": "arc16_termine"}`
- Région(s) : dragons

## Quêtes

### `a16_seuil` — Le premier regard

Donneur : odran / Ysgarath, l'Ancien des cimes · niveau conseillé : 90 · source : —

1. Se rendre : Franchir le seuil (portail de Hurlevents) — point (-212, 295)
2. Parler : [Ysgarath, l'Ancien des cimes] Retrouver Ysgarath
3. Parler : [Gardien du territoire] Apprendre les lois du territoire auprès du Gardien

### `dr_tharzul` — Le Briseur des cieux *(secondaire)*

Donneur : Ysgarath, l'Ancien des cimes · niveau conseillé : 90 · source : Décision créateur 02/12 (boss boss_tharzul) ; textes PROPOSITION

Tharz'ul, le Briseur des cieux menace les Îles flottantes d'Aether. Sa défaite débloque les routes aériennes vers les clans. Difficulté ultime.

1. Se rendre : Observer le territoire de Tharz'ul — point (143, 397)
2. Vaincre : Affronter Tharz'ul, le Briseur des cieux — 1 × boss_tharzul (apparition boss_tharzul)
3. Se rendre : Constater ce qui change — point (147, 384)
4. Parler : [Ysgarath, l'Ancien des cimes] Revenir voir Ysgarath

### `a16_clans` — Les trois clans

Donneur : odran / Ysgarath, l'Ancien des cimes · niveau conseillé : 90 · source : —

1. Vaincre : Défendre les nids du clan du silence — 3 × harpie_tempete (apparition harpie_tempete)
2. Parler : [Un dragon du silence] Écouter les dragons du silence
3. Parler : [Un dragon archiviste] Écouter les dragons de mémoire, dans la Salle des chants
4. Parler : [Un dragon de la révélation] Écouter les dragons de la révélation, sur leur aire

### `a16_creature` — La créature du passage ancien

Donneur : odran / Ysgarath, l'Ancien des cimes · niveau conseillé : 90 · source : —

1. Se rendre : Observer la créature du passage ancien — point (-309, 298)

### `a16_memoires` — Mémoires d'Aether, de Nyx et de la Couronne

Donneur : odran / Ysgarath, l'Ancien des cimes · niveau conseillé : 90 · source : —

1. Parler : [Un dragon archiviste] Confronter les archives sur Aether et Nyx
2. Se rendre : Comparer les représentations de la Couronne, près des pierres marquées — point (-236, 281)
3. Parler : [Un dragon du silence] Classer les témoignages des porteurs de sceaux avec le clan du silence

### `a16_lieu` — Le lieu de mémoire

Donneur : odran / Ysgarath, l'Ancien des cimes · niveau conseillé : 90 · source : —

1. Se rendre : Débattre avec les compagnons — point (-254, 326)
2. Se rendre : Entrer dans le lieu de mémoire — point (-298, 329)

## Dialogues

- `a16_regard` [claude] — Bible 16.01-16.04. (unique)
- `a16_silence` [claude] — Bible 16.11-16.15. (unique)
- `a16_memoire` [bible] — Réplique repère du dragon archiviste (bible) et 16.16-16.20. (unique)
- `a16_revelation` [claude] — Bible 16.21-16.25. (unique)
- `a16_aether_nyx` [claude] — Bible 16.31-16.40 ; lampe d'Azhar (jeu3d). (unique)
- `a16_couronne` [claude] — Bible 16.41-16.45. (unique)
- `a16_gardiens` [claude] — Bible 16.46-16.50. (unique)
- `a16_division` [bible] — Réplique repère d'un compagnon (bible) ; 16.51-16.55. (unique)
- `a16_lieu` [claude] — Bible 16.56-16.60. (unique)
- `a16_ysgarath` [claude] — N4 : retour d'Ysgarath dans le Monde des Dragons ; texte claude. (unique)
- `a16_regles` [claude] — Bible 16.06-16.10 (lois du territoire) ; texte claude. (unique)
- `a16_creature_choix` [claude] — Bible 16.26-16.30 ; mêmes trois issues qu'avant (clé a16_creature). (unique)
- `dr_tharzul_offre` [claude] — PROPOSITION — quête obligatoire du dragon Tharz'ul (décision créateur 02/12). (unique)
- `dr_tharzul_obs` [claude] — PROPOSITION — observation avant le combat (règle 6 : maîtrise et observation). (unique)
- `dr_tharzul_fin` [claude] — Créateur 02/12 : vaincu, le frère reprend ses esprits, se retire et remercie ; texte claude. (unique)

Dialogues par origine : bible 2, claude 13
