# CHECKLIST M-04 — combat lisible

Exécutée le 30/11/2026 par Claude, dans Godot 4.3, avec un écran virtuel Xvfb et un rendu OpenGL logiciel. Le pilote (`preuves/pilote_m04.gd.txt`) envoie de vraies entrées à Godot (clics de souris aux coordonnées des boutons, touches clavier) et laisse le temps s'écouler en temps réel. Ce n'est pas un F6 manuel. Journal complet : `preuves/sortie_scene_m04.txt`.

| # | Point demandé | Résultat | Observations | Preuve |
|---|---|---|---|---|
| 1 | Barre de vie sur chaque créature et chaque ennemi | PASS | Barre bordée avec chiffres (ex. « 28/70 », « 8/120 ») au-dessus de chaque unité. | captures/m04_3_impacts_degats.png |
| 2 | Chasseur et Bouclier distincts | PASS | Chasseur : triangle bleu, icône « C » ; Bouclier : écu vert, icône « B » ; Lame : losange violet, icône « L ». L'ennemi est un carré rouge à cornes. | captures/m04_2_formes_distinctes.png |
| 3 | Effet d'attaque | PASS | Élan vers la cible, flash blanc de l'unité touchée, anneau d'impact, dégâts flottants (« -10 », « -9 »…), cercle de frappe du joueur. | captures/m04_3_impacts_degats.png, captures/m04_4_mort_ennemi_fondu.png |
| 4 | Effet de mort | PASS | Fondu et rétrécissement de la forme, plus 12 particules projetées (0,7 s). Visible pour l'ennemi et pour la créature. | captures/m04_4_mort_ennemi_fondu.png, captures/m04_5_mort_creature_fondu.png |
| 5 | Pas de superposition totale | PASS | Séparation simple entre joueur, créatures et ennemis. Écart minimal mesuré entre les bords des unités pendant la partie : +4,8 px (aucun chevauchement). | captures/m04_6_indicateurs_separation.png, sortie_scene_m04.txt |
| 6 | Indicateur par slot | PASS | « Slot N - LIBRE » (vert), « OCCUPÉ : nom PV » (bleu), « INDISPONIBLE : n s » (rouge), plus la barre de délai. | captures/m04_5_mort_creature_fondu.png, captures/m04_7_slot_pret.png |
| 7 | Message « Slot N prêt » | PASS | En x10, grande bannière verte « Slot 2 prêt » pendant 2 s, plus une ligne dans le journal. | captures/m04_7_slot_pret.png |
| 8 | Compteurs | PASS | « Ennemis tués : 1 · Invocations perdues : 2 » à la fin de la partie, à jour après chaque événement. | captures/m04_7_slot_pret.png |
| 9 | Bouton « Recommencer » | PASS | Clic souris : slots libres, compteurs à 0, vitesse x1, aucune créature, un seul ennemi, joueur à sa position de départ. Touche R équivalente. | captures/m04_8_recommencer.png |
| 10 | Aucune erreur provenant du projet | PASS | Aucune erreur de script ni d'analyse. Messages restants, dus à l'environnement : carte son absente (ALSA), V-Sync non pris en charge. | sortie_scene_m04.txt |
