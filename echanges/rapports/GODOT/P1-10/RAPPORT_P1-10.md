# P1-10 — Boss de test

Statut : **programmé et testé** (GUT + captures en rendu réel). **Boss temporaire, sans canon** : nom, forme et attaques sont des paramètres de test.

## Livré (`scripts/phase1/boss_ai.gd`)
- **« Gardien d'essai (test, non canon) »** :
  - 1 200 PV, faiblesse au feu (−20 % de résistance), légère résistance physique (15 %) ;
  - arène marquée au sol (angle sud-est de la zone) ; il s'active à 10 m ou quand on le frappe.
- **3 phases** selon les PV (100–66 %, 66–33 %, 33–0 %) :
  - rugissement d'1 s (toujours vulnérable) et secousse de caméra au changement de phase ;
  - plus rapide et plus agressif à chaque phase.
- **Attaques**, par rotation propre à chaque phase :
  - coup de zone **jaune** (parable, disque de 4,5 m) ;
  - **salve** de 3, 5 puis 7 projectiles **bleus** ;
  - **charge** **bleue** (couloir de 9 m annoncé) ;
  - **zones au sol rouges** (4 à 6 disques qui se remplissent pendant 1,1 s) ;
  - **invocations** de 2 gobelins avec IA.
- **Barre de boss** : nom, phase et faiblesse, visible à moins de 30 m.
- **Règle demandée** : les contrôles (immobilisation, étourdissement) deviennent un **bref ralentissement** de 0,6 s. Les boss ne cumulent pas de déséquilibre ; seule une parade annule l'attaque en cours.
- **Garde-fous** : jamais plus de 6 s dans un même état, jamais invincible.
- **Défaite** : +300 XP (récompense de test) ; ses invocations disparaissent avec lui.

## Preuves
- `tests/test_p1_10_boss.gd` (6 tests) :
  - non canon, faiblesse au feu (100 → 120 dégâts) ;
  - activation et barre de boss ;
  - **les 3 phases et les 5 attaques** utilisées ;
  - contrôles changés en ralentissement ;
  - garde-fou anti-blocage ;
  - parade qui interrompt ; boss battable avec récompense.
- Toutes les suites : **187 sur 187**.
- Captures en rendu réel : phase 1 (salve), phase 2 (zones rouges, invocation), phase 3 (charge), boss vaincu.

## Limites
- Différence avec jeu3d, appliquée sur consigne : là-bas, les boss subissent une immobilisation réduite ; ici, un ralentissement. La règle est appliquée dans la couche 3D (`BossAI`) ; le noyau de G-04 n'est pas modifié.
- Pas de modèle ni d'animation dédiés.
- Exigence et équilibrage non mesurés en jeu réel : à juger par le créateur au test F6.
