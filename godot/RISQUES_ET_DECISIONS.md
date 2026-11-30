# Risques et décisions (M-01 et M-02)

## Décisions confirmées par le créateur
2 invocations simultanées maximum ; slot libéré réutilisable après 60 s ; l'autre invocation reste active ; la progression ne réduit pas ce délai sans nouvelle décision. À ne pas modifier sans autorisation : `MAX_SLOTS = 2`, `RESPAWN_DELAY_SEC = 60.0`.

## Propositions non validées
Classe RefCounted avec temps injecté ; « premier slot libre » ; signaux ; tolérance flottante ; interface par code ; bouton de vitesse x10 ; noms des dix invocations (rôles proposés).

## Questions ouvertes
C-09 (délai attaché au slot libéré) ; doublons d'une même invocation ; sauvegarde, pause, réseau.

## Risques à vérifier dans Godot
R-01 syntaxe `Array[float]` en constante ; R-02 cache des `class_name` (lancer `--import`) ; R-03 version de GUT ; R-04 `.tscn` écrit à la main ; R-05 `config/features="4.3"` hypothèse ; R-06 API GUT (`watch_signals`, `assert_signal_emit_count`) ; R-07 `ceil` et formatage `%d` ; R-08 conflit possible de `project.godot`.
