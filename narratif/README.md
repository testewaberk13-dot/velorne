# Narratif de Vélorne

Dossier de construction narrative, lancé le 02/12/2026 par l'ordre de mission « Démarrage immédiat de la construction narrative et du jeu ».

## Hiérarchie des références (décision du créateur, 02/12/2026)

1. **La Bible scénaristique** (arcs 1 à 17) est la référence principale. Copie : `echanges/structure_monde/sources/`.
2. **Les 17 arcs** forment la colonne vertébrale de l'histoire.
3. Les anciens documents et les données de jeu3d sont **adaptés** quand ils contredisent la Bible. Quand ils ne la contredisent pas, ils sont **préservés et intégrés**.
4. Le jeu Godot évolue pour raconter cette histoire.
5. Ce que la Bible laisse **ouvert** reste ouvert : le Sans-Nom, le Premier Souffle, Aether et Nyx, les Sceaux noirs, le premier « oui ».

## Marquage des contenus

| Marque | Origine | Statut |
|---|---|---|
| `bible` | Texte de la Bible scénaristique | Référence ; repris mot pour mot |
| `jeu3d` | Données du jeu gelé (`godot/data/brut/`) | Préservé quand la Bible ne le contredit pas |
| `claude` | Ajout de Claude pour combler une scène ou une réplique | **À relire** par le créateur ; jamais une révélation de mystère |

## Contenu

| Fichier | Contenu |
|---|---|
| `STRUCTURE_SAGA.md` | Les 17 arcs : fonction, régions, entrée et sortie, boss du jeu intégrés, révélations autorisées, mystères protégés, transitions |
| `arcs/arc01_les_jours_de_brumeval.md` | Arc 1 développé : chapitres, scènes, quêtes, états, conséquences, transition vers l'arc 2 |
| `personnages/*.md` | Fiches des personnages de l'arc 1 : identité, personnalité, motivations, relations, évolution, dialogues, réactions |
| `ARCHITECTURE_GODOT.md` | Moteur narratif Godot : état, conditions, quêtes, dialogues, événements, sauvegarde |

## Données de jeu correspondantes (Godot)

- `godot/data/narratif/saga.json` : les 17 arcs, leurs conditions d'entrée et de sortie, les PNJ que la saga place elle-même.
- `godot/data/narratif/quetes/arcNN.json` : les quêtes d'un arc.
- `godot/data/narratif/dialogues/arcNN.json` : les scènes et répliques d'un arc.
- `godot/data/narratif/evenements/arcNN.json` : les cinématiques et déclencheurs d'un arc.

Ajouter un arc revient à ajouter ces trois fichiers : le moteur n'a pas besoin d'être recodé.
