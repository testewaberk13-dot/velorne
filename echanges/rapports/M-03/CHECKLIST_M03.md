# CHECKLIST M-03 — arène jouable

Exécutée le 30/11/2026 par Claude, dans Godot 4.3, avec un écran virtuel Xvfb et un rendu OpenGL logiciel. Le pilote (`preuves/pilote_m03.gd.txt`) envoie de vraies entrées à Godot (clics de souris aux coordonnées des boutons, touches clavier) et laisse le temps s'écouler en temps réel. Ce n'est pas un lancement F6 manuel. Journal complet : `preuves/sortie_scene_m03.txt`.

| # | Étape | Résultat | Observations | Preuve |
|---|---|---|---|---|
| 1 | Lancement de la scène | PASS | L'arène s'affiche : joueur, 1 ennemi (120 PV), deux slots « libre », bouton « Invoquer » actif. | captures/m03_1_lancement.png |
| 2 | Invocation des deux créatures | PASS | Clic souris sur « Invoquer » → Chasseur dans le slot 1 ; Tab (choix suivant) puis F → Bouclier dans le slot 2. « Invoquer » est alors désactivé. | captures/m03_2_deux_invocations.png |
| 3 | Attaque et mort d'un ennemi | PASS | Le joueur avance (D maintenu) et frappe (Espace) ; les créatures attaquent seules. PV de l'ennemi : 120 → 110 → 91 → … → 0. L'ennemi disparaît (« Ennemi vaincu (total : 1) »), puis un nouvel ennemi apparaît 4 s plus tard. | captures/m03_3a_combat.png, captures/m03_3_ennemi_vaincu.png |
| 4 | Mort d'une créature | PASS | Le Chasseur (slot 1) est tué par l'ennemi pendant le combat de l'étape 3 : « Chasseur (slot 1) est mort : slot indisponible 60 s ». Le Bouclier (slot 2) reste actif. | captures/m03_3_ennemi_vaincu.png, captures/m03_4_mort_creature.png |
| 5 | Délai de 60 s visible | PASS | « Slot 1 : indisponible (60 s) » juste après la mort, puis 59 s, puis 57 s ; la barre du slot 1 se vide progressivement. | captures/m03_4_mort_creature.png, captures/m03_5_delai_60s.png |
| 6 | Vitesse x10 et retour à l'état libre | PASS | Clic souris sur « Vitesse » (x10) : le slot 1, à 57 s restantes, redevient libre après 5,61 s réelles (attendu ≈ 5,7 s). Pendant ce temps, le Bouclier meurt à son tour (slot 2 indisponible). Clic sur « Invoquer » : un Bouclier est invoqué dans le slot 1 alors que le slot 2 est encore en délai (11 s). | captures/m03_6_x10_slot_libre.png, captures/m03_7_reinvocation.png |
| 7 | Aucune erreur provenant du projet | PASS | Aucune erreur de script ni d'analyse. Messages restants, dus à l'environnement : pas de carte son (ALSA, bascule sur le pilote audio factice) et V-Sync non pris en charge par le pilote logiciel. | preuves/sortie_scene_m03.txt |

Délais indépendants (rappel, C-09 non tranché) : à l'étape 6, le slot 1 est redevenu libre pendant que le slot 2 restait en délai, et le slot libre a pu être réutilisé. C'est le comportement de M-01, repris tel quel.
