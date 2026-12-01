# RAPPORT P2-05 — Quête d'introduction « Éveil à Brumeval »

Statut : **programmé et testé** (GUT sans écran + pilote en rendu réel). Non validé par le créateur.

## Déroulé (repris de jeu3d, js/story.js)
1. Parler à l'Ancien Théobald → « J'y vais » : quête acceptée.
2. Aller au Cercle des Arcanes (étape validée à moins de 7 m du cercle).
3. Parler à Orvael (3 pages) → « Commencer le rituel » : **Magic Spin réel** (`SpinRules.spin`, taux canon 5/25/35/25/10, garantie Épique au 5ᵉ tirage), puis famille tirée uniformément parmi les familles de cette rareté (comme `rollMagicFamily`). Anneau lumineux à la couleur de la famille.
4. Parler à Kaelen → « Commencer l'initiation » : 3 mannequins (données `dummy.tres` de jeu3d, 45 PV) apparaissent au terrain d'entraînement.
5. Détruire les 3 mannequins **avec le style Épée** (un mannequin détruit avec un autre style ne compte pas).
6. Retourner voir Kaelen → texte de fin de jeu3d, quête terminée, **récompense de test +100 XP, +50 or** (paramètres de test).

Objectifs dans le suivi en haut à droite, avec la distance à la cible ; repère doré au-dessus du PNJ visé ; journal complet avec la touche J (☑ / ▶ / ☐).
Garde Aldric : sans formation, le héros est renvoyé dans le village s'il tente d'en sortir, avec la réplique du garde. Après la quête, la sortie est libre et Théobald propose la quête de Grakhul (texte jeu3d).

## Preuves
- `tests/test_p2_05_quete_intro.gd`, 4 tests : déroulé complet (mannequins détruits par de **vraies attaques** du système d'armes), taux du Spin restés canon, garde qui bloque puis laisse passer, mannequin hors style ignoré. 4/4.
- Pilote en rendu réel : « Magic Spin : poison rareté 2 (Inhabituelle) » ; « mannequin détruit, restant 2 / 1 / 0 » ; « quête terminée : true xp 100 or 50 ». Captures `p2_05_*.png`.

## Limites signalées
- Seuls les sorts de **Feu** sont traduits en 3D : si le Spin donne une autre famille (ici Poison), elle est enregistrée et affichée, mais les sorts de Feu restent équipés. Un message de test le dit en jeu.
- La phrase de jeu3d sur la technique d'arme (touche ✦) est omise à la fin de l'initiation : la technique n'existe pas encore en 3D.
- La ligne de synergie style/magie du dialogue de Kaelen n'est pas reprise (synergies hors périmètre de la phase).
- Le compteur de garantie du Spin est enregistré avec la quête (P2-07), pas encore au niveau du compte.
