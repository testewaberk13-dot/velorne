# Arc 14 — Le Pacte des peuples libres

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc14.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc13_termine"}` — Sortie : `{"flag": "arc14_termine"}`
- Région(s) : ombres, hurlevents

## Quêtes

### `a14_convocation` — La convocation

Donneur : edran · niveau conseillé : 52 · source : Bible 14.01-14.05

1. Parler : [edran] Écouter Édran
2. Se rendre : Accompagner le convoi de documents jusqu'à la Vallée des Ombres — point (140, 318)

### `a14_termes` — Les termes du Pacte

Donneur : Morwen, veilleuse du Voile · niveau conseillé : 52 · source : —

1. Parler : [Morwen, veilleuse du Voile] Assister aux premières discussions

### `a14_sauvetage` — La mission de sauvetage

Donneur : Morwen, veilleuse du Voile · niveau conseillé : 53 · source : Bible 14.16-14.20

1. Choisir : [Morwen, veilleuse du Voile] Deux pistes. Laquelle suis-tu ? → Les survivants de la balise / Le porteur du fragment
2. Vaincre : Tenir la position pendant l'évacuation — 4 × ombre_errante (apparition ombre_errante)

### `q049` — Ce qui marche dans l'ombre *(secondaire)*

Donneur : Morwen, veilleuse du Voile · niveau conseillé : — · source : jeu3d SIDEQ.q049

1. Vaincre : Les ombres errantes gagnent du terrain. Dissipe-en <b>8</b>. — 8 × ombre_errante (apparition ombre_errante)

### `a14_trahison` — La trahison révélée

Donneur : Morwen, veilleuse du Voile · niveau conseillé : 53 · source : Bible 14.21-14.30

1. Parler : [Morwen, veilleuse du Voile] Écouter les preuves
2. Choisir : [Morwen, veilleuse du Voile] Un proche d'une victime veut retrouver le traître avant qu'il ne quitte la région. → Protéger le suspect pour un procès / Refuser une exécution sommaire et se retirer / Poursuivre la vengeance

### `a14_vaelor` — Vaelor et le nom perdu

Donneur : Morwen, veilleuse du Voile · niveau conseillé : 54 · source : Bible 14.31-14.40 ; jeu3d Q050

1. Parler : [Morwen, veilleuse du Voile] Demander audience à Morwen
2. Se rendre : Approcher la borne du Voile — point (120, 300)
3. Vaincre : Affronter Vaelor le Déchu — 1 × boss_ombres
4. Se rendre : Recueillir les dernières paroles de Vaelor — point (176, 344)

### `q010` — Le géant qui commande au vent *(secondaire)*

Donneur : Ysold, gardienne du refuge · niveau conseillé : — · source : jeu3d SIDEQ.q010

1. Vaincre : <b>Skald</b>, géant des vents, attise les tempêtes depuis le sud-ouest. Fais-le taire. — 1 × boss_hurlevents

### `a14_attaque` — L'attaque sur le Pacte

Donneur : Morwen, veilleuse du Voile · niveau conseillé : 55 · source : Bible 14.41-14.55

1. Vaincre : Défendre le point de ravitaillement — 4 × chevalier_dechu (apparition chevalier_dechu)
2. Choisir : [Morwen, veilleuse du Voile] Le Pacte peut être signé par les régions qui l'acceptent. Une clause interdit qu'un seul membre s'approprie tous les fragments. → Signer en témoin itinérant / Rester en dehors

### `a14_lumieres` — La route des trois lumières

Donneur : selyne · niveau conseillé : 55 · source : —

1. Parler : [selyne] Écouter la vision de Selyne

## Dialogues

- `a14_convocation` [bible] — Bible 14.01-14.05 et réplique repère d'Édran. (unique)
- `a14_offre` [claude] — 
- `a14_termes` [claude] — Bible 14.06-14.15 ; réplique repère du rival (bible). (unique)
- `a14_morwen` [bible] —  (unique)
- `a14_vaelor` [claude] — Citation source (jeu3d BOSS_LINKS.boss_ombres) ; aucune identité révélée (Bible 14.38). (unique)
- `a14_lumieres` [claude] — Bible 14.56-14.57 ; vision source jeu3d Q062. (unique)

Dialogues par origine : bible 2, claude 4
