# RAPPORT P2-07 — Sauvegarde et reprise de Brumeval

Statut : **programmé et testé** (GUT sans écran + pilote en rendu réel). Non validé par le créateur.

## Contenu
- Fichier `user://velorne_brumeval_save.json`, séparé de celui de la Phase 1. Clé `vel_td_save_v1`, mêmes noms de champs que le jeu web (x / y en pixels, 32 px = 1 m).
- Champs sauvegardés : position, PV, Mana, Endurance, Ultime, XP / niveau (`lvl`), or, arme (`style`), sorts et sort choisi, **magie innée réelle** (`magic`, `null` avant le rituel comme dans jeu3d, plus `magic_tier`), styles appris (`stylesKnown`), **quêtes au format web** (`quests.intro` 0 / 1 / 2 / 5, `quests.main`), état exact de la quête en Godot (`intro_quest` : étape, initiation en cours, mannequins restants, compteur de garantie du Spin), caméra et réglages (sensibilité, qualité).
- Sauvegarde automatique toutes les 15 s et à la fermeture (Phase 1).
- Menu « Vélorne — Brumeval » : **Continuer / Nouvelle partie** au lancement s'il existe une sauvegarde.
- Une sauvegarde web sans état Godot est relue : l'étape de quête est reconstruite à partir de `quests.intro`.
- Modification de la Phase 1, par **ajout** : `SaveSystem` appelle `world.save_extra()` et `world.load_extra()` s'ils existent, et prend un titre de menu configurable. La Phase 1 ne change pas (tests P1-12 verts).

## Preuves
- `tests/test_p2_07_sauvegarde.gd`, 5 tests : sauver puis reprendre dans une **nouvelle instance** du monde (tous les champs), initiation interrompue reprise avec 2 mannequins, magie nulle avant le rituel, lecture d'une sauvegarde au format web, Nouvelle partie. 5/5.
- Pilote en rendu réel : « sauvegarde : true magie lumiere étape 3 » → « menu Continuer / Nouvelle partie affiché : true ; jeu en pause : true » → « reprise : magie lumiere étape 3 PV 64.6 écart position 0 ». Captures `p2_07_menu_continuer.png` et `p2_07_partie_reprise.png`.

## Limites
- Le compteur de garantie du Spin est enregistré dans la sauvegarde de la partie ; dans jeu3d, il est rangé au niveau du compte (`MAGIC_PITY_KEY`). À aligner plus tard.
- PV légèrement remontés entre la sauvegarde et la capture (régénération naturelle) : comportement normal.
