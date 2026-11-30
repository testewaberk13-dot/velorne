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
