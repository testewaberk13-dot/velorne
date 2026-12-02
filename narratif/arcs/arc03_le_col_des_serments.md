# Arc 3 — Le col des serments

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc03.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc02_termine"}` — Sortie : `{"flag": "arc03_termine"}`
- Région(s) : neige

## Quêtes

### `a3_relais` — Le relais des cols

Donneur : Orélia, veilleuse des cimes · niveau conseillé : 11 · source : —

1. Se rendre : Réparer les volets du relais — point (210, 40)
2. Parler : [Orélia, veilleuse des cimes] Laisser Orélia juger tes préparatifs

### `a3_cordes` — Les cordes gelées

Donneur : Yrsa, dresseuse de lynx · niveau conseillé : 11 · source : Bible A3-01, 3.10-3.12

1. Se rendre : Récupérer les cordes de la corniche — point (230, 22)
2. Vaincre : Repousser les loups attirés par le bruit — 3 × loup_neiges (apparition loup_neiges)
3. Choisir : [Orélia, veilleuse des cimes] Une passerelle cède : deux membres du groupe sont séparés. Quel côté sécuriser d'abord ? → Le blessé au fond du ravin / Le groupe resté en haut

### `a3_signaux` — Les pierres déplacées et le faux signal

Donneur : Tavik le colporteur · niveau conseillé : 12 · source : Bible A3-02, 3.17-3.20

1. Se rendre : Comparer les cairns du col — point (228, 30)
2. Vaincre : Défendre les vivres pendant le faux signal — 3 × squelette_gele (apparition squelette_gele)
3. Parler : [Tavik le colporteur] Parler à Tavik

### `a3_vivres` — Les vivres disparus

Donneur : Sœur Brume · niveau conseillé : 12 · source : Bible A3-03

1. Se rendre : Fouiller la cavité — point (250, 45)
2. Parler : [Sœur Brume] Revenir auprès de Sœur Brume
3. Choisir : [Orélia, veilleuse des cimes] Les vivres retrouvés ne suffisent pas pour tout le monde. → Au refuge / À la patrouille / Aux voyageurs bloqués

### `a3_brisecrete` — La chasse au Brise-crête *(secondaire)*

Donneur : Orélia, veilleuse des cimes · niveau conseillé : 13 · source : Bible A3-04 (PROPOSITION de monstre, représenté par un ennemi existant)

1. Vaincre : Affronter le Brise-crête sur les corniches (forme provisoire : modèle à créer) — 1 × ogre_glace (apparition ogre_glace)
2. Choisir : [Orélia, veilleuse des cimes] Blessée, la bête protège son nid. Que fais-tu ? → L'achever / La repousser loin du col

### `saga_neige` — Le sceau de Pics de Givrenuit

Donneur : Orélia, veilleuse des cimes · niveau conseillé : 14 · source : jeu3d SAGA.neige

1. Vaincre : Vaincre le porteur du sceau : à l'extrémité est du désert, dans les cimes — 1 × boss_neige

### `a3_convoi` — Le convoi enseveli

Donneur : Orélia, veilleuse des cimes · niveau conseillé : 14 · source : Bible A3-06

1. Se rendre : Dégager le convoi enseveli — point (220, 60)
2. Parler : [Orélia, veilleuse des cimes] Décider du registre avec Orélia et Tavik

## Dialogues

- `a3_orelia` [bible] — Bible 3.03 et réplique repère d'Orélia. (unique)
- `a3_tavik` [bible] —  (unique)
- `a3_brume` [bible] —  (unique)
- `a3_registre` [claude] — Bible 3.43-3.46, 3.52. (unique)

Dialogues par origine : bible 3, claude 1
