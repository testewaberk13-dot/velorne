# P1-05 — Jauges de combat

Statut : **programmé et testé** (GUT + capture en rendu réel). Toutes les valeurs sont des paramètres de test.

## Livré (`scripts/phase1/gauges.gd`, nœuds enfants du héros)
- **HealthComponent** : 100 PV ; dégâts, soin, mort ; régénération de 2 PV/s après 5 s sans coup reçu.
- **ManaComponent** : le mana reste dans `CombatCaster` (source unique du noyau de combat) ; régénération de 4/s ; signale la pénurie (le sort est refusé et rien n'est dépensé).
- **StaminaComponent** : 100 d'Endurance.
  - Coûts : sprint 12/s, saut 10, esquive 20, vol 15/s (branché en P1-06).
  - Régénération : 18/s après 0,8 s sans effort.
  - Pénurie : « épuisé » à 0, plus de sprint ni d'esquive ni de saut jusqu'à remonter à 25 %.
- **StatusEffectComponent** (héros) : brûlure (4 PV/s), ralentissement (× 0,5), étourdissement et immobilisation (× 0).
- **HUD** : PV, Mana, Endurance, Lévitation lus dans les composants. La jauge de Lévitation montre l'Endurance disponible pour voler, à 0 en zone interdite (P1-06).
- **Sauvegarde préparée** : chaque composant fournit `to_dict()` avec des clés proches de `vel_td_save_v1` (`hp`, `maxhp`, `mp`, `maxmp`, `sta`, `maxsta`). Le reste arrive en P1-12.

## Preuves
- `tests/test_p1_05_jauges.gd` (7 tests) :
  - un sort coûte son mana exact, puis le mana remonte ; pénurie de mana ;
  - le sprint consomme, l'épuisement ramène à la marche et bloque l'esquive ;
  - coûts du saut et de l'esquive ;
  - délai puis régénération, sortie de l'épuisement ;
  - PV : dégâts, délai, régénération ; états ;
  - HUD et clés de sauvegarde.
- Toutes les suites : **146 sur 146**.
- Capture en rendu réel `p1_05_jauges_en_usage.png` (après un sort, un coup de 35 et un sprint).
