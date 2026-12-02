# Arc 2 — Les sables qui se souviennent

> Généré par `tools/narratif/generer_docs_arcs.py` à partir de `godot/data/narratif/*/arc02.json` (source des données : `tools/narratif/arcs_*.py`).
> Marquage des répliques : **bible** = texte de la Bible scénaristique ; **jeu3d** = repris du jeu ; **claude** = écrit pour relier, **à relire par le créateur**.

- Entrée : `{"flag": "arc01_termine"}` — Sortie : `{"flag": "arc02_termine"}`
- Région(s) : desert

## Quêtes

### `a2_route` — La route d'Arkhan

Donneur : edran · niveau conseillé : 6 · source : —

1. Parler : [edran] Recevoir le paquet d'Édran
2. Se rendre : Rejoindre la caravane de Nadir, au camp d'Arkhan — point (113, 38)

### `a2_outres` — Les outres perdues

Donneur : Nadir, chef caravanier · niveau conseillé : 7 · source : Bible A2-01 (mission) ; récompense : PROPOSITION

1. Vaincre : Chasser les pillards de la caravane ensablée — 3 × pillard (apparition pillard)
2. Se rendre : Récupérer les trois outres dispersées — point (132, 30)
3. Parler : [Zaïra la marchande] Rapporter les outres à Zaïra
4. Choisir : [Zaïra la marchande] Trois outres. À qui vont-elles ? → À la caravane de Nadir / Aux habitants du camp / À Zaïra, pour une distribution contrôlée

### `a2_borne` — La borne renversée

Donneur : Tarek, garde caravanier · niveau conseillé : 7 · source : Bible A2-02

1. Se rendre : Examiner la borne renversée — point (124, 41)
2. Parler : [Hakim le forgeron] Montrer la plaque à Hakim

### `a2_puits` — Le fond du puits et la salle des jarres

Donneur : Nadir, chef caravanier · niveau conseillé : 8 · source : Bible A2-03 et A2-04

1. Se rendre : Descendre au fond du puits asséché — point (142, 50)
2. Vaincre : Traverser la réserve souterraine (salle des jarres) — 4 × serpent_sable (apparition serpent_sable)
3. Choisir : [Nadir, chef caravanier] Dans la réserve, un objet rare porte encore le nom de son propriétaire. Qu'en fais-tu ? → Le garder / Le remettre à la communauté / Le rendre à son propriétaire

### `a2_bete` — La bête des dunes rouges *(secondaire)*

Donneur : Oraz, dresseur de bêtes · niveau conseillé : 9 · source : Bible A2-05 (chasse facultative) ; la créature est une PROPOSITION de la Bible, représentée par un ennemi existant

1. Vaincre : Affronter la bête des dunes rouges (forme provisoire : modèle à créer) — 1 × guerrier_sable (apparition guerrier_sable)
2. Choisir : [Oraz, dresseur de bêtes] La bête est tombée. Les voyageurs veulent ses plaques ; d'autres disent qu'elle gardait son territoire. → Prélever les plaques pour l'équipement / Laisser le corps aux dunes

### `a2_itineraires` — Les trois itinéraires

Donneur : Zaïra la marchande · niveau conseillé : 9 · source : Bible A2-06

1. Se rendre : Première route : la caravane ensablée — point (132, 30)
2. Se rendre : Deuxième route : la piste du nord — point (170, 12)
3. Se rendre : Troisième route : les relevés du sud — point (108, 60)
4. Parler : [Oraz, dresseur de bêtes] Confronter Oraz

### `a2_chambre` — La chambre enfouie

Donneur : Tarek, garde caravanier · niveau conseillé : 10 · source : Bible A2-07 ; l'adversaire masqué reste non identifié (Bible 2.55)

1. Se rendre : Descendre dans la chambre enfouie — point (170, 45)
2. Choisir : [Tarek, garde caravanier] Une silhouette masquée arrache la plaque et s'enfuit par les toits du relais. Que fais-tu ? → Poursuivre / Protéger le témoin / Sécuriser la plaque restante

### `saga_desert` — Le sceau de Désert d'Arkhan

Donneur : Nadir, chef caravanier · niveau conseillé : 10 · source : jeu3d SAGA.desert

1. Vaincre : Vaincre le sultan Zahrak, au palais en ruines — 1 × boss_sultan
2. Parler : [Nadir, chef caravanier] Revenir auprès de Nadir

### `q063` — Les dettes de Bérick *(secondaire)*

Donneur : Bérick, marchand ambulant · niveau conseillé : 12 · source : jeu3d MISSIONS.q063

1. Vaincre : Affronter les pillards près de la caravane ensablée — 3 × pillard (apparition pillard)
2. Choisir : [berick2] Les pillards sont partis, mais leur chef reviendra. Bérick se gratte la tête. « Il reste la dette… Qu'est-ce qu'on fait ? » → Payer la dette à sa place (500 or) / Lui conseiller de vendre le médaillon / Laisser les pillards en paix : ils ont eu leur leçon

### `a2_reserves` — Les réserves communes

Donneur : Zaïra la marchande · niveau conseillé : 10 · source : Bible A2-08

1. Parler : [Zaïra la marchande] Organiser la réserve commune avec Zaïra

## Dialogues

- `a2_paquet` [claude] — Bible 2.03 — Le paquet d'Édran. (unique)
- `a2_nadir` [bible] — Bible 2.07 — Nadir, le guide ; réplique repère (bible). (unique)
- `a2_route_offre` [claude] — 
- `a2_zaira_eau` [bible] — Bible, réplique repère de Zaïra. (unique)
- `a2_hakim` [bible] —  (unique)
- `a2_oraz` [bible] —  (unique)
- `a2_nadir_blesse` [claude] — Bible 2.22 et 2.59 — l'erreur de Nadir, sa blessure. (unique)
- `a2_reserves` [claude] — Bible 2.61 à 2.66 — réserves communes, départ, route vers Givrenuit. (unique)
- `a2_zaira_choix_zaira` [claude] — 
- `a2_nadir_apres` [claude] — 

Dialogues par origine : bible 4, claude 6
