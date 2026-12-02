# P9 — Armes cachées : rapport

Branche : `godot/p9-armes-cachees`, créée depuis `godot/p8-finitions`. Rien n'a été fusionné dans `main`.

| Élément | Statut |
|---|---|
| 7 armes du prompt (Pioche-Éclat, Lame de Marée Noire, Faux du Marais Oublié, Arc du Vent Mort, Dague des Sceaux Brisés, Égide du Palais Englouti, Lance-Gardienne), avec type, rang et texte | programmé, testé (`data/monde/armes_cachees/`) |
| `HiddenWeaponSource` (squelette du prompt), une source par arme, indices de PNJ existants de jeu3d | programmé, testé |
| Exclues des coffres des 20 régions, des boutiques, des échanges et des objets de jeu3d ; une seule par partie ; état sauvegardé ; emplacement vide visible ; gardien des objets perdus | programmé, testé |
| Accès : marée basse la nuit (Faux), tempête au sommet de Hurlevents (Arc), paroi à briser (Pioche, P10), énigme de leviers (Dague, P10), plongée (Lame, P11-O), énigme de lumière (Égide, P11-O, simplifiée), alpha (Lance, P12) | programmé, testé |

L'intégration dans le monde (`brumeval_world.gd`) est commune avec P10 et se trouve dans le commit P10.

Suite GUT complète réellement exécutée sur l'état P10 : **341/341**.

CHOIX 74 à 76.
