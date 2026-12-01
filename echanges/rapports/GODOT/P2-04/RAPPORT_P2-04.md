# RAPPORT P2-04 — PNJ d'introduction

Branche `godot/phase2-brumeval`. Statut : **programmé et testé** (tests GUT sans écran + captures en rendu réel). Pas encore validé par le créateur.

## Contenu
- `scripts/phase2/p2_npc.gd` (P2Npc) : 7 PNJ placés aux positions et rôles de jeu3d (`brumeval.json`, 1 tuile = 32 px = 1 m) :
  Ancien Théobald (quest), Orvael Maître Mage (archmage), Kaelen maîtresse d'armes (master), Borin (smith), Maëlle (shop), Isolde (mage), Garde Aldric (guard).
  Silhouette provisoire, nom au-dessus, se tourne vers le héros, repère doré quand il est la cible de la quête.
- `scripts/phase2/p2_dialogue_ui.gd` : fenêtre de dialogue (nom, texte, choix par touches 1–4, clic ou tactile, Échap) ; le héros est immobilisé pendant le dialogue. Balisage HTML de jeu3d converti en BBCode.
- `scripts/phase2/p2_dialogues.gd` : textes **repris mot pour mot** de `js/story.js` (talkElder, talkArchmage, talkMaster, finishTrial) et `js/menus.js` (garde, mage, quête Grakhul).
- `scripts/phase2/p2_intro_quest.gd` : état de la quête d'introduction (accepter, étapes) — complété en P2-05.
- `scripts/phase2/p2_quest_hud.gd` : objectif en cours, invite « [G] Parler à … », bouton tactile « Parler », journal (touche J).
- Interaction : action `p1_interact` = **G** ou **Entrée**, bouton Sélection à la manette (E et F étaient déjà pris par le sort et la garde).

## Preuves
- Tests : `tests/test_p2_04_pnj.gd`, 6 tests — noms/rôles/positions, parler avec la **touche G réelle** (événement d'entrée), lecture du texte exact, acceptation par la touche 1, pages d'Orvael, garde/Kaelen/Isolde avant formation, distance. Phase 2 : **16/16**.
- Captures (rendu OpenGL sous Xvfb, 3 à 5 IPS, non représentatif des performances) : `p2_04_*.png` (invite, dialogue Théobald, quête acceptée, page 2 d'Orvael, Kaelen avant rituel, garde Aldric, journal).
- Journal du pilote : « dialogue ouvert : true — Ancien Théobald » ; « quête acceptée : true étape 1 — Aller voir le Maître Mage Orvael… ».

## Écarts et points signalés
- **Nom** : la directive écrit « Thobald », les données de jeu3d disent « **Ancien Théobald** ». J'ai gardé le nom des données. À arbitrer.
- **Nom du héros** « Voyageur » : PROPOSITION (pas de création de personnage en 3D).
- Borin et Maëlle ouvrent un atelier / une boutique dans jeu3d ; ici une réplique **PROPOSITION** les remplace en attendant ces systèmes.
- La quête Grakhul (Théobald après la formation) est acceptable mais sa suite n'est pas dans cette phase.
- Réglage de test : le ruisseau PROPOSITION est déplacé de z = 44 à z = 41 pour ne pas traverser le terrain d'entraînement de Kaelen (tests P2-02/P2-03 ajustés en conséquence).
- Le test de limite de zone (P2-02) marque la formation comme faite, car le garde bloque désormais la sortie du village sans formation (P2-05).
