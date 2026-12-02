# Arc 15 — Les trois lumières et les cinq épreuves

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc15.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc14_termine"}` — Sortie : `{"flag": "arc15_termine"}`
- Région(s) : neige, desert, cristal, marais, monts, hurlevents

## Quêtes

### `q062` — Les trois lumières

Donneur : selyne · niveau conseillé : 56 · source : jeu3d MISSIONS.q062

1. Se rendre : Glaçâme, le lac gelé des Pics de Givrenuit — point (212, 50)
2. Se rendre : Le Sable Rouge, au sud du désert d'Arkhan — point (150, 62)
3. Se rendre : La Forêt Astrale, au nord-est de la Forêt de Cristal — point (278, 152)
4. Parler : [selyne] Revenir voir Selyne

### `a15_odran` — L'arrivée de Maître Odran

Donneur : odran · niveau conseillé : 78 · source : —

1. Parler : [odran] Rencontrer Maître Odran à Brumeval

### `a15_grand_dragon` — La parole d'Ysgarath

Donneur : odran · niveau conseillé : 78 · source : Décision du créateur 02/12 : première rencontre draconique = négociation (Bible 16.05 adaptée)

1. Parler : [odran] Écouter Maître Odran
2. Se rendre : Rencontrer Ysgarath, le Grand Dragon, sur les hauteurs de Hurlevents — point (18, 300)
3. Parler : [odran] Rapporter la rencontre à Maître Odran

### `q067` — L'épreuve du givre

Donneur : odran · niveau conseillé : 80 · source : jeu3d MISSIONS.q067

1. Vaincre : Vaincre le Gardien de Glaçâme — 1 × gardien_givre (apparition gardien_givre)
2. Parler : [odran] Revenir voir Maître Odran

### `q068` — L'épreuve des sables

Donneur : odran · niveau conseillé : 82 · source : jeu3d MISSIONS.q068

1. Vaincre : Vaincre le Gardien du Sable Rouge — 1 × gardien_sable (apparition gardien_sable)
2. Parler : [odran] Revenir voir Maître Odran

### `q069` — L'épreuve des âmes

Donneur : odran · niveau conseillé : 84 · source : jeu3d MISSIONS.q069

1. Vaincre : Vaincre le Gardien des Âmes — 1 × gardien_ames (apparition gardien_ames)
2. Parler : [odran] Revenir voir Maître Odran

### `dr_varkharys` — Le Dévoreur de soleils *(secondaire)*

Donneur : odran · niveau conseillé : 86 · source : Décision créateur 02/12 (boss boss_varkharys) ; textes PROPOSITION

Varkharys, le Dévoreur de soleils menace le Cratère de Cendrefeu. Sa défaite débloque l'épreuve du volcan. Difficulté ultime.

1. Se rendre : Observer le territoire de Varkharys — point (150, 100)
2. Vaincre : Affronter Varkharys, le Dévoreur de soleils — 1 × boss_varkharys (apparition boss_varkharys)
3. Se rendre : Constater ce qui change — point (160, 95)
4. Parler : [odran] Revenir voir Maître Odran

### `q070` — L'épreuve du volcan

Donneur : odran · niveau conseillé : 86 · source : jeu3d MISSIONS.q070

1. Vaincre : Vaincre le Gardien du Volcan — 1 × gardien_volcan (apparition gardien_volcan)
2. Parler : [odran] Revenir voir Maître Odran

### `q071` — L'épreuve des astres

Donneur : odran · niveau conseillé : 88 · source : jeu3d MISSIONS.q071

1. Vaincre : Vaincre le Gardien des Astres — 1 × gardien_astral (apparition gardien_astral)
2. Parler : [odran] Revenir voir Maître Odran

### `dr_neragor` — Le Fléau des abysses *(secondaire)*

Donneur : odran · niveau conseillé : 89 · source : Décision créateur 02/12 (boss boss_neragor) ; textes PROPOSITION

Néragor, le Fléau des abysses menace l'Archipel des Sirènes. Sa défaite débloque la route du seuil des dragons. Difficulté ultime.

1. Se rendre : Observer le territoire de Néragor — point (45, 402)
2. Vaincre : Affronter Néragor, le Fléau des abysses — 1 × boss_neragor (apparition boss_neragor)
3. Se rendre : Constater ce qui change — point (33, 388)
4. Parler : [odran] Revenir voir Maître Odran

### `q072` — Le seuil des dragons

Donneur : odran · niveau conseillé : 90 · source : jeu3d MISSIONS.q072

1. Se rendre : Atteindre le seuil du Monde des Dragons — point (12, 294)
2. Vaincre : Affronter le gardien ultime du seuil — 1 × dragon_seuil (apparition dragon_seuil)
3. Parler : [odran] Revenir voir Maître Odran

## Dialogues

- `a15_odran` [bible] — Bible 15.21-15.25 et réplique repère d'Odran. (unique)
- `a15_appel` [claude] — Idée du créateur (02/12) ; texte claude. (unique)
- `a15_grand_dragon` [claude] — Idée du créateur (02/12) : négociation, mission différée d'arrêter les trois frères ; texte claude, à relire. (unique)
- `dr_varkharys_offre` [claude] — PROPOSITION — quête obligatoire du dragon Varkharys (décision créateur 02/12). (unique)
- `dr_varkharys_obs` [claude] — PROPOSITION — observation avant le combat (règle 6 : maîtrise et observation). (unique)
- `dr_varkharys_fin` [claude] — Créateur 02/12 : vaincu, le frère reprend ses esprits, se retire et remercie ; texte claude. (unique)
- `dr_neragor_offre` [claude] — PROPOSITION — quête obligatoire du dragon Néragor (décision créateur 02/12). (unique)
- `dr_neragor_obs` [claude] — PROPOSITION — observation avant le combat (règle 6 : maîtrise et observation). (unique)
- `dr_neragor_fin` [claude] — Créateur 02/12 : vaincu, le frère reprend ses esprits, se retire et remercie ; texte claude. (unique)
- `a15_gardien` [bible] —  (unique)

Dialogues par origine : bible 2, claude 8
