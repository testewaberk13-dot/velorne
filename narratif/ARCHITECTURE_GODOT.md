# Architecture du moteur narratif (Godot 4.3) — socle N1

Scripts dans `godot/scripts/narratif/`, données dans `godot/data/narratif/`.

| Classe | Fichier | Rôle | Dépend de la scène ? |
|---|---|---|---|
| `NarrState` | `narr_state.gd` | État d'un joueur : drapeaux, quêtes, choix, relations, scènes vues, journal ; `to_dict` / `from_dict` | Non |
| `NarrLogic` | `narr_logic.gd` | Conditions et effets décrits en JSON ; « faits » et « actions » du monde par Callables | Non |
| `NarrQuests` | `narr_quests.gd` | Quêtes : disponibilité, offres, étapes (talk, go, visit, inspect, kill, collect, choice, flag, wait), compteurs, fin | Non |
| `NarrDialogues` | `narr_dialogues.gd` | Scènes à nœuds et choix, répliques d'état ; sélection par priorité et condition ; scènes uniques | Non |
| `NarrDirector` | `narr_director.gd` | Événements et cinématiques : déclencheurs par zone ou par état, séquences (dialogue, fondu, attente, effets, bulle, message, caméra) | Non |
| `NarrSaga` | `narr_saga.gd` | Pont avec `BrumevalWorld` : faits, actions, prise de parole des PNJ, lieux, ennemis vaincus, PNJ placés par la saga, sauvegarde `flags.saga` | Oui (seul fichier) |

## Branchements dans le jeu existant

- `BrumevalWorld` : `saga` est créée après `P2Narr`, puis sauvegardée et chargée dans `flags.saga`. Le format `vel_td_save_v1` est inchangé : nouvelle clé, rien de supprimé.
- `P2Dialogues.talk` :
  1. la saga parle en premier (étape de quête ou scène unique) ;
  2. puis ses offres et répliques, si l'ancien moteur n'a ni étape ni offre pour ce PNJ ;
  3. sinon, les dialogues existants.
- `P2Narr.narrDone` : une quête terminée dans la saga compte comme terminée pour l'ancien moteur. Ainsi, les conditions de jeu3d (présence de Néria voyageuse, lignes contextuelles) suivent la saga.
- `P2Narr.read_place` : un lieu examiné fait avancer les étapes « inspect » de la saga.
- `P1CombatBridge` : nouveau signal `enemy_killed`, utilisé par les étapes « kill ».
- `P2QuestHud` : le journal affiche l'arc en cours et les quêtes actives de la saga.

## Faire évoluer les arcs sans recoder

Ajouter un arc revient à écrire `quetes/arcNN.json`, `dialogues/arcNN.json` et `evenements/arcNN.json`, puis à vérifier ses conditions dans `saga.json`. Le moteur charge tous les fichiers du dossier.

## Multijoueur (plus tard)

- Tout l'état narratif tient dans un `NarrState` sérialisable, avec un `player_id`.
- Logique, quêtes, dialogues et directeur ne connaissent ni la scène ni le héros : un serveur pourra tenir un état par joueur et rejouer les mêmes données.
- Seul `NarrSaga` est propre au monde solo.

## Migration en cours

- Q001 à Q008 sont encore jouées par `P2Narr` (moteur traduit de jeu3d) et seulement décrites dans `quetes/arc01.json` (`runtime: p2_narr`).
- Leur migration vers la saga est la prochaine étape technique. Il faudra alors déplacer les lieux, les herbes et les apparitions d'ennemis de `P2Narr`.
