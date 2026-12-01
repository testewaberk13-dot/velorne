# P1-07 — Système de dégâts et de combat

Statut : **programmé et testé** (GUT + captures en rendu réel). Toutes les valeurs sont des paramètres de test.

## Livré (`scripts/phase1/damage_system.gd`, avec le héros, les ennemis et le pont de combat)
- **Coups reçus par le héros** (`DamageSystem.hit_hero`), selon le télégraphe :
  - **rouge = non gardable** : ni garde ni parade, seulement l'esquive ;
  - **jaune = parable** : garde (× 0,3 des dégâts) ou parade, qui annule le coup et déséquilibre l'attaquant 1,2 s ;
  - **bleu = esquivable** : se garde mal (× 0,6), pas de parade, il faut l'esquiver.
- **Esquive** : l'invulnérabilité annule tout, même le rouge.
- **Garde** : coûte 0,8 d'endurance par point bloqué. **Brise-garde** si l'endurance manque : 80 % des dégâts, épuisement, étourdissement 0,8 s.
- **Coups donnés** (noyau G-04) : physiques ou magiques, critiques, faiblesses et résistances par élément, recul (réduit pour les boss et les ennemis lourds).
- **Réactions** :
  - chiffres de dégâts flottants, messages « Esquivé ! », « PARADE ! », « Gardé », « Garde brisée ! » ;
  - recul et clignotement du héros, secousse de caméra ;
  - **arrêt sur image de 0,06 s** du héros et de la cible quand un coup d'arme touche ;
  - **déséquilibre** de l'ennemi (20 % de ses PV en 2 s) qui interrompt son action, sauf pour les boss.
- **Composants** :
  - `Hitbox` : zone d'attaque ennemie, qui touche une seule fois ;
  - `Hurtbox` : zone de coup du héros (calque 8) ;
  - `Projectile` : s'arrête aux murs ;
  - `AreaEffect` : zone au sol qui se remplit pendant l'annonce, puis frappe.
- **Mort et réapparition** : ennemis (6 s, 3 s pour les mannequins) ; héros (au point de départ après 3 s, commandes coupées entre-temps). **Récompense de test** : XP et or tirés de la fiche de l'ennemi, compteur de victoires.

## Preuves
- `tests/test_p1_07_degats.gd` (10 tests) : chaque règle ci-dessus (esquive, garde, parade, rouge, bleu, brise-garde, faiblesse, résistance, critique, recul, arrêt sur image, déséquilibre, mort, récompense, réapparition, zone au sol, projectile, Hitbox).
- Toutes les suites : **162 sur 162**.
- Captures en rendu réel : les trois télégraphes, une parade, un coup d'arme avec recul.

## Limites
- Les ennemis n'utilisent pas encore ces attaques : c'est l'objet de P1-09.
- Pas de son.
