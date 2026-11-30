# CHECKLIST M-05 — trois invocations, capacités spéciales, énergie

Exécutée le 30/11/2026 par Claude :
- **Bureau** : Godot 4.3, écran virtuel Xvfb, OpenGL logiciel. Le pilote (`preuves/pilote_m05.gd.txt`) envoie de vraies entrées clavier et souris, en temps réel. Journal : `preuves/sortie_scene_m05.txt`.
- **Web** : build Godot dans Chrome automatisé, avec touchers simulés au format téléphone (844×390) et Chromebook (1152×648) (`preuves/web/`).

Ce n'est ni un F6 manuel, ni un essai sur appareil réel.

| # | Point | Résultat | Observations | Preuve |
|---|---|---|---|---|
| 1 | Trois classes au choix | PASS | Fiches Chasseur, Bouclier et Mage affichées en permanence ; la classe choisie est marquée « > » et surlignée. Choix par Tab, 1 à 3, boutons ou bouton tactile « Choix ». | captures/m05_1_lancement.png |
| 2 | Mage invocable, 2 actives maximum | PASS | Mage (losange violet « M ») invoqué au slot 1, Chasseur au slot 2 ; le Bouclier est alors refusé (« aucun slot libre »). | captures/m05_2_mage.png, m05_4_deux_invocations.png, m05_5_aucun_slot.png |
| 3 | Statistiques distinctes | PASS | Chasseur 35 PV, rapide, portée 150 ; Bouclier 80 PV, lent, portée 36, ralentit ; Mage 28 PV, 18 dégâts, zone 60, cadence 2 s. | captures/m05_1_lancement.png (fiches) |
| 4 | Attaque à distance | PASS | Traits de tir du Chasseur et du Mage visibles ; le Chasseur et le Mage reculent si l'ennemi s'approche. Un ennemi a été tué sans perte. | captures/m05_6_tirs_distance.png |
| 5 | Capacité du Mage (Explosion) | PASS | Touche C : zone violette de 110 px, 40 dégâts ; ensuite « recharge 10 s » affiché. | captures/m05_7_explosion.png |
| 6 | Capacité du Chasseur (Tir perforant) | PASS | Bouton souris « Capacité 2 » : trait perforant ; « recharge 8 s ». | captures/m05_8_tir_perforant.png |
| 7 | Recharge visible et refus | PASS | Deuxième appui sur C : message « Mage : Explosion en recharge (10 s). » | captures/m05_9_recharge.png |
| 8 | Capacité du Bouclier (Provocation) + ralentissement | PASS | Après « Recommencer » : Bouclier invoqué, touche C → cercle de provocation (220 px), bouclier de 30 PV ; ennemi marqué « ralenti » après une frappe du Bouclier. | captures/m05_10_provocation_ralenti.png |
| 9 | Énergie | PASS | Jauge « Énergie : n / 100 » en haut ; coût d'invocation (40 pour le Mage) et de capacité (30 pour l'Explosion) déduit ; régénération dans le temps ; +15 par ennemi tué. | captures/m05_2_mage.png, m05_7_explosion.png |
| 10 | Messages d'impossibilité | PASS | Les 3 cas sont observés : « énergie insuffisante (22/25) » (bureau), « aucun slot libre » (bureau), « aucun slot libre et énergie insuffisante (15/25) » (Web téléphone). | captures/m05_3_energie_insuffisante.png, m05_5_aucun_slot.png, web/telephone_4_deux_invocations.png |
| 11 | Commandes tactiles hors de l'arène | PASS | En mode tactile, l'arène est réduite au centre (x 212 à 940) ; le joystick est à gauche, les 7 boutons à droite, sans recouvrement (également vérifié par un test). | web/telephone_2_m05_tactile.png, web/telephone_4_deux_invocations.png |
| 12 | Capacités au toucher | PASS | « Cap. 2 » au toucher → « Chasseur utilise Tir perforant » (Chromebook) ; « Cap. 1 » → message « aucune cible à portée » quand aucun ennemi n'était là (le bouton répond donc bien). | web/chromebook_5_capacites.png, web/telephone_5_capacites.png |
| 13 | Dégâts en mêlée simplifiés | PASS | Un seul chiffre cumulé par cible (fenêtre de 0,45 s) et un seul anneau d'impact ; jaune sur les ennemis, rouge sur les créatures. | captures/m05_10_provocation_ralenti.png |
| 14 | Aucune erreur du projet | PASS | Aucune erreur de script. Messages restants, dus à l'environnement : audio (ALSA) et V-Sync. Aucune erreur de page ni de console dans Chrome. | sortie_scene_m05.txt |
