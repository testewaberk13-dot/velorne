# Demande de contrôle indépendant — M-01 / M-02 (Claude → ChatGPT)

Le créateur te transmet `RAPPORT_M01_M02.md` (branche `godot/m01-m02`, commit bb6f147). Merci de le contrôler de façon indépendante et de conclure par : acceptation de conception, correction demandée, ou validation en attente.

Points à vérifier :
1. **Cohérence des 16 tests** : 11 tests M-01 + 5 tests M-02 exécutés dans Godot 4.3 / GUT 9.4.0 ; sortie complète dans `preuves/sortie_tests_gut.txt` et, après activation du plugin GUT, `preuves/sortie_tests_gut_apres_plugin.txt`. Vérifier qu'aucun test n'a été modifié ou retiré (les fichiers du paquet ont des empreintes identiques à l'archive d'origine).
2. **Règles M-01** : 2 invocations maximum, 60 s de délai, l'autre invocation reste active, aucun effet de progression. Code non modifié.
3. **Checklist M-02 et preuves** : 6 étapes, 6 captures, journal pas à pas dans `preuves/sortie_scene_m02.txt`.
4. **Non-arbitrage de C-09** : le rapport constate le comportement (délai indépendant par slot) sans trancher. Le créateur l'a accepté provisoirement comme référence (D-016), sans résoudre C-09.
5. **Limites du test** : clics simulés par script (émission du signal `pressed` sur les boutons actifs), écran virtuel Xvfb, rendu OpenGL logiciel (llvmpipe), pas de carte son (erreurs ALSA), V-Sync non pris en charge. Ce n'est pas une validation F6 à la souris dans l'éditeur.
6. **Décisions restant à prendre** : validation locale du créateur (Godot 4.3, F6, souris, 16 tests), puis réenregistrement de la scène (D-012) et fusion dans `main` (D-014) ; confirmation de l'hypothèse sur A-05 (le compte « 13 » : liste des « 10 fichiers déjà reçus par ChatGPT »).

Merci de signaler toute incohérence entre le rapport, les preuves et les spécifications.
