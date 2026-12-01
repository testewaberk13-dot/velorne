# DECISIONS.md — Journal des décisions

Statuts : proposée · approuvée · remplacée · abandonnée. Une décision approuvée ne se modifie pas en silence.
Seules les décisions exprimées par le créateur sont marquées « approuvée ».

| ID | Date | Sujet | Décision | Statut |
|---|---|---|---|---|
| D-001 | 24/11/2026 | Version de référence | Le prototype 3D (`jeu3d.html`) est le vrai jeu ; plus de versions pilote/démo séparées ; l'ancien jeu 2D reste accessible avec ses sauvegardes. | approuvée |
| D-002 | 24/11/2026 | Transformation 3D | Intégrer tout le contenu du cahier des charges V2 et du travail 2D, sans rien perdre ni simplifier. | approuvée |
| D-003 | 24/11/2026 | Hébergement | Rester sur GitHub. | approuvée |
| D-004 | 25/11/2026 | Commandes manette | Caméra épaule façon Fortnite ; L2 viser ; R3 verrouiller ; L3 courir. | approuvée |
| D-005 | 25/11/2026 | Magies épiques/légendaires | Priorité aux attaques destructrices à distance ; peu de renforcements, passifs, pas, esquives. | approuvée |
| D-006 | 26/11/2026 | Manette sur iPhone | Icône d'écran d'accueil ouverte dans Safari (en mode app web, iOS ne transmet pas la manette). Corrigé côté code ; non vérifié sur l'iPhone réel. | approuvée (demande du créateur) |
| D-007 | 27/11/2026 | Protocole de collaboration | Le « Protocole maître ChatGPT / Claude v1.0 » est adopté comme cadre de travail. | approuvée |
| D-008 | 27/11/2026 | Moteur | Préparer Unreal Engine 5 en parallèle, jeu web conservé intact ; grande refonte annoncée, pas encore spécifiée. | approuvée |
| D-009 | 27/11/2026 | Canal ChatGPT ↔ Claude | Dépôt GitHub + dossier `echanges/` + transferts par le créateur. | proposée (mise en place le 27/11, à confirmer à l'usage) |
| D-010 | 27/11/2026 | Visibilité du dépôt | Le dépôt est public ; le protocole recommande un dépôt privé. Aucun changement fait. | proposée — décision du créateur requise |
| D-011 | 30/11/2026 | Emplacement Godot | Projet Godot dans `godot/`, dans le dépôt actuel ; pas de dépôt séparé pour l'instant. | approuvée |
| D-012 | 30/11/2026 | Scène M-02 | Réenregistrer `summon_demo.tscn` avec l'éditeur, seulement après validation F6 du créateur, dans un commit séparé, sans changement fonctionnel. | approuvée (en attente de la validation F6) |
| D-013 | 30/11/2026 | Plugin GUT | Activé dans `godot/project.godot` ; tests et code inchangés. | approuvée, appliquée |
| D-014 | 30/11/2026 | Fusion `godot/m01-m02` | Pas de fusion dans `main` avant validation locale du créateur (Godot 4.3, F6, souris, 16 tests). | approuvée |
| D-015 | 30/11/2026 | D-001 / D-008 | Restent en vigueur : la validation de M-01/M-02 sous Godot ne suffit pas à remplacer le jeu web comme référence ni à abandonner Unreal. | approuvée |
| D-016 | 30/11/2026 | C-09 | Non tranché. Comportement observé (délai indépendant par slot, sans remise à zéro de l'autre) accepté provisoirement comme référence. | approuvée (provisoire) |
| D-017 | 30/11/2026 | A-05 | Clarifier le compte dans le rapport uniquement, sans modifier le paquet. | approuvée, appliquée |
| D-018 | 01/12/2026 | Rôle de `jeu3d.html` | Prototype de logique validé et **gelé** : plus d'optimisation du moteur WebGL. Ses tables (402 compétences, statistiques, PNJ, quêtes, formules de combat) sont la **source de vérité** des données pour le moteur natif. Remplace, pour la suite, le rôle « version officielle en construction » de D-001 (ligne D-001 conservée telle quelle). | approuvée (créateur, 01/12) |
| D-019 | 01/12/2026 | Moteur officiel | **Godot 4, 3D native**, dossier `godot/`. Tout le développement futur (combat, monde, animations) s'y fait. D-008 (Unreal en parallèle) : non abordé dans l'arbitrage, conservé tel quel. | approuvée (créateur, 01/12) |
| D-020 | 01/12/2026 | Direction artistique | **Stylisé 3D HD (option A)** : vrais modèles 3D, cell-shading propre, environnements denses et lisibles (inspirations : Genshin Impact, Zelda TotK, Tales of). Fin du Pixel 3D rétro, des contours crénelés et des sprites 2D de 64 px. | approuvée (créateur, 01/12) |
| D-021 | 01/12/2026 | Dernier commit `jeu3d` | P3 (LOD) et P4 (ombres éco) activés par défaut ; correctif des décors dynamiques (coffres, flammes, cachettes) ; branche `sprint1/v2.1`, commit `08c7b12`. Longs tests non relancés à la demande du créateur. | approuvée, appliquée |
| D-022 | 01/12/2026 | Plan données Godot G-01 à G-06 | Plan validé. Godot **4.3** conservé ; branche `godot/v2-donnees` ; textes du catalogue rattachés aux Resources dès G-03 ; ordre : Feu (G-04), puis Lot 1 Eau, Foudre, Glace, Vent, Terre, Lot 2 Yamata no Orochi, Phénix, Dix Ombres, puis le reste. D-008 (Unreal) gardé en archive : **aucun temps consacré à Unreal**. | approuvée (créateur, 01/12, 11 h 57) |
| D-023 | 01/12/2026 | Anomalies relevées en G-02 | 1) Éléments « son » et « espace » ajoutés officiellement aux éléments de dégâts et de résistances de Godot (13 au total). 2) La cible de l'étape « loups-garous » pointe sur `wolf_brute` ; `werewolf` et `loup_garou` gardés comme alias de compatibilité. 3) Zones : `village` → `village_brumeval` (village officiel) et `village_brumeval_est` (extension est du village, x 65–72, y 46–72). Corrections appliquées à la conversion G-03 (`godot/data/corrections.json`) ; `jeu3d` et les fichiers bruts restent intacts. | approuvée (créateur, 01/12, 12 h 27), appliquée |
| D-024 | 01/12/2026 | Fiches en écart et cadrage de production | 1) Les 49 fiches de conception en écart sont mises à jour d'après les compétences actives du jeu (attaques à distance), marquées [PROPOSITION] ; l'ancien nom et l'ancien texte du document sont conservés en métadonnées (`catalog_name`, `catalog_archive`). 2) Priorité absolue au monde, à l'exploration et au moteur de jeu de base en solo ; multijoueur et PvP plus tard, quand le solo et le monde ouvert seront solides. | approuvée (créateur, 01/12, 13 h 03) ; 1) appliquée en G-04 |
| D-025 | 01/12/2026 | Validation de la Phase 1 et cadrage de la Phase 2 | Phase 1 (noyau jouable Godot) **validée par le créateur** : caméra satisfaisante, animations améliorables plus tard (non bloquantes). Fusion dans `main` autorisée. Phase 2 lancée : Brumeval jouable (terrain, village, PNJ d'introduction, quête d'introduction, ennemis, sauvegarde), dans la limite de 3 h. | approuvée (créateur, transmis le 01/12 à 16 h 31) |
