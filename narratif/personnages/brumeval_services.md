# Brumeval — gardes, artisans, mages et chasseurs

Fiches courtes des personnages de service de l'arc 1. La règle de la Bible vaut pour tous : chacun a une voix propre et ne sait que ce qu'il a vu.

## Garde Aldric (`aldric`)
- `bible` : la sécurité du village ; pratique, vigilant, il connaît les horaires et les itinéraires.
- **Arc 1 :** scène A (« Halte. Pas parce que tu es suspect… ») ; après Q008, « Je ne dirai pas qu'elle est sûre ».
- **Données :** `a1_scene_a`, répliques `a1_aldric_avant` (`claude`) et `a1_aldric_apres` (`bible`).

## Borin le forgeron (`borin`)
- `bible` : il parle de poids, de chaleur et de réparations, avec un humour sec.
- **Arc 1 :** scène C. Ses textes de service (matériau manquant, fonds insuffisants, réussite, refus) arriveront avec l'atelier de forge.
- **Données :** `a1_scene_c`, répliques `a1_borin_avant` (`claude`) et `a1_borin_apres` (`bible`).

## Maëlle la marchande (`maelle`) et Maëlys l'artisane (`maelys_artisane`)
- `jeu3d` : deux personnes distinctes. Maëlle tient la boutique ; Maëlys fabrique les lanternes et donne Q002.
- **Point technique :** dans Godot, l'habitante du village pilote « Maëlys la marchande » est réunie à Maëlle. Les noms sont à harmoniser (dossier structure, Q9).

## Isolde la mage (`isolde`)
- `bible` : elle explique les phénomènes observables sans connaître leur origine complète.
- **Données :** répliques `a1_isolde_avant` et `a1_isolde_apres` (`claude`), sur le principe de la Bible « décrire un effet avant de lui attribuer une origine ».

## Thalor, maître runique
- `bible` : il examine les lanternes et les marques, sans solution instantanée. À ajouter comme étape de Q002 (reste à faire).

## Orvael (maître mage) · Kaelen et Maître Ren (maîtres d'armes) · Sylwen (chasseuse)
- `bible` :
  - Orvael en sait plus, mais retient par prudence ;
  - Kaelen apprend à lire l'adversaire ;
  - Ren apprend la discipline et le rythme ;
  - Sylwen apprend à lire les traces.
- `jeu3d` : leurs salutations de maîtres d'armes (`MASTERS`).
- Dans Godot, Orvael et Kaelen mènent le tutoriel.

## Kaël, chasseur (`kael`)
- `jeu3d` : « Il a perdu son compagnon de route dans la brume et chasse seul depuis. » Il arrive après Q008.
- **Arc 1 :** Q064 (trois loups) ; il devient un compagnon.
- **Godot :** placé par la saga (`saga.json`, `pnj_a_placer`).

## Maître Odran (`odran`)
- `jeu3d` : « Un vieux maître itinérant que personne n'a vu arriver. » Il garde les cinq épreuves.
- `bible` : il ne doit pas apparaître comme mentor central avant l'arc 15.
- Il est absent de l'arc 1.
