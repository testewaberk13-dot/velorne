# P1-13 — Optimisation et performance

Statut : **programmé et mesuré en simulation**. **Aucun test sur appareil réel** : ni PC équipé d'une carte graphique, ni Chromebook, ni téléphone, ni manette ne sont disponibles dans l'environnement de travail.

## Livré
- **3 niveaux de qualité** (`scripts/phase1/p1_quality.gd`), à changer avec **F3** pendant la partie :

| Niveau | Ombres | Brouillard, glow | Rendu 3D | Anticrénelage | Lumières d'effets | Particules |
|---|---|---|---|---|---|---|
| performance (mobile) | non | non | 75 % | non | 2 au plus | × 0,35 |
| standard (défaut PC) | oui, jusqu'à 45 m | oui | 100 % | non | 6 au plus | × 1 |
| qualité | oui, jusqu'à 80 m | oui | 100 % | MSAA × 2 | 12 au plus | × 1 |

- **Mode performance automatique** sur mobile (Android/iOS, natif ou Web).
- **Optimisations** :
  - matériaux mis en cache et partagés ;
  - nombre de lumières dynamiques des effets plafonné ;
  - particules proportionnelles au niveau ;
  - étiquettes des ennemis masquées tant qu'ils ne sont pas touchés ni verrouillés ;
  - seul le soleil projette des ombres.

## Mesures (`mesures_perf.md`, outil `godot/tools/mesure_perf_p1.gd`)
- Rendu OpenGL réel sous Xvfb, mais en **rendu logiciel (llvmpipe)**, donc sans carte graphique : les chiffres absolus sont très inférieurs à ceux d'un vrai appareil. Ils servent seulement à **comparer** scénarios et niveaux.

| Scénario (llvmpipe) | performance | standard | qualité |
|---|---|---|---|
| au sol | 18,3 IPS / 150 appels de dessin | 6,4 / 297 | 4,2 / 338 |
| combat (5 ennemis) | 17,2 / 113 | 6,4 / 303 | 4,7 / 356 |
| 5 sorts simultanés | 14,2 / 206 | 6,4 / 332 | 4,1 / 373 |
| lévitation | 17,7 / 174 | 6,5 / 272 | 4,8 / 313 |

- **Constats** :
  - le mode performance est **environ 2,8 fois plus rapide** que le standard ;
  - les **ombres** sont le poste le plus coûteux : elles doublent les appels de dessin et triplent les primitives ;
  - 5 sorts simultanés coûtent environ 20 % de plus en mode performance ; la scène reste stable, sans erreur.
- Tests : `tests/test_p1_13_qualite.gd` (2 tests : réglages de chaque niveau, plafond des lumières) ; toutes les suites : **195 sur 195**.

## Reste à faire (critère non atteint sans matériel)
- Mesurer les IPS réels sur PC, Chromebook, téléphone, et tester une manette réelle : **à faire par le créateur** (F3 pour comparer les niveaux, compteur d'IPS en haut à droite).
- Pas de mesure de chauffe ni de batterie.
