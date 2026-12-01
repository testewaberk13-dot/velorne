# P1-04 — Contrôleur du héros

Statut : **programmé et testé** (GUT + captures en rendu réel). Manette, tactile et souris **non testés sur appareil réel**.

## Livré
- **`PlayerController3D`** :
  - déplacement avec accélération (30 m/s²), décélération (26 m/s²) et rotation douce ; marche 4,5 m/s, sprint 7,5 m/s ;
  - saut sans double saut ;
  - esquive : 11 m/s pendant 0,3 s, **invulnérable 0,35 s**, recharge 0,6 s ;
  - garde : avance au pas (× 0,45) ; **fenêtre de parade de 0,2 s** après l'appui, utilisée en P1-07 ;
  - le héros se tourne vers sa cible ou sa visée, sinon vers son déplacement.
- **`CameraController3D`** : à l'épaule, souris (capturée au clic, Échap la libère) ou stick droit ; ressort anti-murs ; recentrage sur la cible verrouillée.
- **`TargetLockController`** : verrouille l'ennemi le plus proche du centre de l'écran dans 20 m ; un second appui déverrouille ; la barre de vie de la cible reste affichée.
- **Visée** (clic droit / L2 / bouton tactile) :
  - réticule, **trajectoire** affichée, **zoom progressif** (FOV 70 → 52, caméra rapprochée et décalée) ;
  - **ralenti limité** : × 0,6 pendant au plus 1,2 s par visée, puis 4 s de recharge.
- **`InputManager`** : actions clavier/souris et manette, détection du dernier appareil utilisé, fusion avec le joystick tactile.
- **`P1Touch`** : joystick à gauche, zone de caméra à droite, 8 boutons (Attaque, Sort, Esquive, Saut, Cible, Viser, Garde, Vol). Affiché seulement sur un écran tactile.
- **Décisions D-004 respectées** : L2 viser, R3 verrouiller, L3 courir.
- Touches clavier :
  - ZQSD/WASD bouger, Maj courir, Espace sauter, Ctrl/C esquiver, F garder ;
  - clic gauche attaquer, clic droit viser, Tab verrouiller ;
  - 1 à 0 / E lancer un sort, molette choisir le sort, V léviter ;
  - manette : A sauter, B esquiver, X attaquer, LB garder, RT lancer le sort, croix choisir le sort.

## Preuves
- `tests/test_p1_04_controleur.gd` (8 tests) :
  - accélération puis décélération progressive ; sprint ;
  - saut sans double saut ;
  - esquive : invulnérabilité, recharge, distance ;
  - garde et fenêtre de parade ;
  - visée : zoom, trajectoire, ralenti coupé après 1,2 s ;
  - rotation vers la cible ; joystick tactile.
- Phase 1 : 18 tests sur 18.
- Captures en rendu réel : verrouillage, visée avec trajectoire, saut, esquive.

## Limites
- Pas d'animations riggées : le héros est un modèle provisoire ; l'arme pivote pour l'attaque.
- Changement de cible verrouillée sans déverrouiller : non fait (simplifié).
- Encoches : seule la zone sûre de l'écran est lue ; disposition non vérifiée sur un vrai téléphone.
- L'endurance n'est pas encore consommée (P1-05).
