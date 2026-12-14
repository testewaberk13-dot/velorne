#!/bin/sh
# Compile et lance tous les tests d'équivalence des règles (C++ indépendant d'Unreal) contre les références Godot.
# Vaelor (test_boss) : tests de propriétés, sans référence Godot.
# Références : godot/tools/ue5/references_regles.gd, reference_saga.gd, reference_magies.gd, reference_armes.gd.
set -e
cd "$(dirname "$0")"
C=../Velorne/Source/Velorne/Core
F="-std=c++17 -O2 -Wall -Wextra -Wshadow -I$C"
g++ $F -o test_regles test_regles.cpp $C/VelorneSpin.cpp $C/VelorneCombat.cpp $C/VelorneHeroHit.cpp && ./test_regles
g++ $F -o test_narratif test_narratif.cpp $C/VelorneJson.cpp $C/VelorneNarrative.cpp && ./test_narratif
g++ $F -o test_mecaniques test_mecaniques.cpp $C/VelorneJson.cpp $C/VelorneMecaniques.cpp && ./test_mecaniques
g++ $F -o test_refonte test_refonte.cpp $C/VelorneJson.cpp $C/VelorneNarrative.cpp $C/VelorneRegion.cpp $C/VelorneCombat.cpp && ./test_refonte
g++ $F -o test_magies test_magies.cpp $C/VelorneSkills.cpp $C/VelorneTrajectory.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_magies
g++ $F -o test_armes test_armes.cpp $C/VelorneWeapons.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_armes
g++ $F -o test_apparence test_apparence.cpp $C/VelorneAppearance.cpp $C/VelorneJson.cpp && ./test_apparence
g++ $F -o test_boss test_boss.cpp $C/VelorneBoss.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_boss
g++ $F -o test_grakhul test_grakhul.cpp $C/VelorneBoss.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_grakhul
g++ $F -o test_tous_boss test_tous_boss.cpp $C/VelorneBoss.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_tous_boss
g++ $F -o test_heros test_heros.cpp $C/VelorneHero.cpp $C/VelorneProgression.cpp $C/VelorneHeroHit.cpp $C/VelorneJson.cpp && ./test_heros
g++ $F -o test_ennemis test_ennemis.cpp $C/VelorneEnemyAI.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_ennemis
g++ $F -o test_monde test_monde.cpp $C/VelorneRegion.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_monde
g++ $F -o test_routes test_routes.cpp $C/VelorneRoutes.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_routes
g++ $F -o test_pack test_pack.cpp $C/VelornePack.cpp && ./test_pack
g++ $F -o test_routes_nommees test_routes_nommees.cpp $C/VelorneWorldNet.cpp $C/VelorneJson.cpp && ./test_routes_nommees
g++ $F -o test_marais test_marais.cpp $C/VelorneSwamp.cpp $C/VelorneRegion.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_marais
g++ $F -o test_mines test_mines.cpp $C/VelorneMine.cpp $C/VelorneJson.cpp && ./test_mines
g++ $F -o test_ocean test_ocean.cpp $C/VelorneOcean.cpp $C/VelorneJson.cpp && ./test_ocean
g++ $F -o test_dragons test_dragons.cpp $C/VelorneDragonArena.cpp $C/VelorneCombat.cpp && ./test_dragons
g++ $F -o test_quetes_region test_quetes_region.cpp $C/VelorneRegionQuests.cpp $C/VelorneJson.cpp && ./test_quetes_region
g++ $F -o test_intro test_intro.cpp $C/VelorneJson.cpp && ./test_intro
g++ $F -o test_brumeval_vie test_brumeval_vie.cpp $C/VelorneBruLife.cpp $C/VelorneJson.cpp && ./test_brumeval_vie
g++ $F -o test_chargement test_chargement.cpp $C/VelorneRegion.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_chargement
g++ $F -o test_animaux test_animaux.cpp $C/VelorneBruAnimals.cpp $C/VelorneJson.cpp && ./test_animaux
g++ $F -o test_progression test_progression.cpp $C/VelorneProgression.cpp $C/VelorneJson.cpp && ./test_progression
g++ $F -o test_arsenal test_arsenal.cpp $C/VelorneArsenal.cpp $C/VelorneHero.cpp $C/VelorneProgression.cpp $C/VelorneHeroHit.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_arsenal
g++ -std=c++17 -O1 -Wall -Wextra -Wshadow -o test_arsenal_stress test_arsenal_stress.cpp $C/VelorneArsenal.cpp $C/VelorneHero.cpp $C/VelorneProgression.cpp $C/VelorneHeroHit.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_arsenal_stress
g++ $F -o test_nyx test_nyx.cpp $C/VelorneNyx.cpp $C/VelorneJson.cpp && ./test_nyx
g++ $F -o test_aerien test_aerien.cpp $C/VelorneAerial.cpp $C/VelorneHero.cpp $C/VelorneProgression.cpp $C/VelorneHeroHit.cpp $C/VelorneJson.cpp && ./test_aerien
g++ $F -o test_air_combat test_air_combat.cpp $C/VelorneTrajectory.cpp $C/VelorneAirEnemy.cpp $C/VelorneAirBoss.cpp $C/VelorneBoss.cpp $C/VelorneSkills.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_air_combat
g++ $F -o test_objets test_objets.cpp $C/VelorneItems.cpp $C/VelorneJson.cpp && ./test_objets
g++ $F -o test_races test_races.cpp $C/VelorneRace.cpp $C/VelorneJson.cpp && ./test_races
g++ $F -o test_touches test_touches.cpp $C/VelorneBindings.cpp $C/VelorneJson.cpp && ./test_touches
g++ $F -o test_camp test_camp.cpp $C/VelorneCamp.cpp $C/VelorneItems.cpp $C/VelorneJson.cpp && ./test_camp
g++ $F -o test_creatures test_creatures.cpp $C/VelorneEnemyAI.cpp $C/VelorneCombat.cpp $C/VelorneJson.cpp && ./test_creatures
