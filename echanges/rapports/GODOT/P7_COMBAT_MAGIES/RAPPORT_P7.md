# P7 — Combat et magies dans le monde : rapport

Branche : `godot/p7-combat`, créée depuis `godot/p6-regions` (`7d98872`). Rien n'a été fusionné dans `main`.

## État

| Élément | Statut | Preuve |
|---|---|---|
| Feu G-04 (traduction exacte) et réactions G-03, dont la Fonte, dans le monde jouable | déjà branché, retesté | `test_p7_familles.gd` (Fonte, Choc thermique) |
| 39 familles lançables : 10 emplacements chacune, archétypes tirés du rôle de chaque compétence | programmé, testé | `family_spells.gd` |
| La magie tirée au rituel équipe ses propres compétences (remplace la décision 7) | programmé, testé | `set_magic` → `set_family` |
| Effets visuels sans cercle magique | programmé, vu en rendu réel | `family_vfx.gd`, `captures/` |
| Visée et verrouillage 3D | Phase 1, retesté | `test_verrouillage_vise_la_cible` |
| Validé par le créateur | non | — |

## Tests

Suite GUT complète réellement exécutée : **325/325** (30 904 assertions). Sortie : `sortie_gut_complete.txt`.
- `test_g04` a été adapté : l'eau est maintenant lançable.
- Le test « chaque famille fait des dégâts » lance les 9 compétences non ultimes des 39 familles sur une cible.

## Limites honnêtes

Les compétences hors Feu sont des **approximations par archétype** : chaque compétence suit son rôle (projectile, zone, explosion…), pas son code JavaScript exact. Les traductions exactes se feront famille par famille, comme pour le Feu.

## Choix à valider

CHOIX 68 à 70.
