# Inventaire technique du projet Godot (audit de migration UE5)

Généré le 08/12/2026 depuis la branche `godot/n01-socle-narratif` (commit `c92fcec`, sauvegardé dans la branche `sauvegarde/avant-ue5`).

## Scripts GDScript par dossier

| Dossier | Fichiers | Lignes | Classes |
|---|---|---|---|
| `scripts/combat/` | 8 | 853 | CombatCaster, CombatTarget, CombatWorld, FamilySpells, FamilyVfx, FireSkills, SkillCaster, SpellInstance |
| `scripts/data/` | 22 | 553 | BuffEffect, ChainEffect, DashEffect, EffectData, LineEffect, ProjectileEffect, StatusEffect, SummonEffect, TransformEffect, ZoneEffect, EnemyData, FamilyData, ItemData, NpcData, QuestData, QuestStepData, RaceData, SkillData, SpinRules, SynergyData, WeaponStyleData, ZoneData |
| `scripts/demo/` | 1 | 258 | DemoDarkFantasy |
| `scripts/m02/` | 2 | 97 | SlotPresenter, summon_demo |
| `scripts/m03/` | 4 | 454 | M03Arena, M03Creature, M03Enemy, M03Player |
| `scripts/m04/` | 5 | 431 | M04Arena, M04Creature, M04Enemy, M04Fx, M04Player |
| `scripts/m05/` | 4 | 594 | M05Arena, M05Creature, M05Enemy, M05Fx |
| `scripts/monde/` | 25 | 3235 | AlphaManager, BountyHuntSystem, CriminalFactions, DragonAI, DragonDecor, DragonModel, Factions, HiddenWeaponSource, HiddenWeaponSystem, MineLevel, MineManager, MiningNode, NamedRoutes, OceanSurface, OceanSystem, PackAlpha, RegionManager, RegionNode, RegionQuests, RegionStreamer, RelicEffects, RoadNetwork, SwampSystem, TravelHazardManager, WorldMapUI |
| `scripts/narratif/` | 6 | 881 | NarrDialogues, NarrDirector, NarrLogic, NarrQuests, NarrSaga, NarrState |
| `scripts/phase1/` | 22 | 2488 | BossAI, CameraController3D, DamageSystem, EnemyAI, Gauges, HUDPhase1, InputManager, LevitationComponent, P1Arrow, P1CombatBridge, P1Enemy, P1FireVfx, P1Hud, P1Input, P1Mats, P1Quality, P1Touch, Phase1World, PlayerController3D, SaveSystem, TargetLockController, WeaponStyleSystem |
| `scripts/phase2/` | 14 | 3253 | P2BrumevalV4, BrumevalWorld, P2BruLife, P2BruTalk, P2Critter, P2DayNight, P2DialogueUI, P2Dialogues, P2Figure, P2IntroQuest, P2Narr, P2Npc, P2QuestHud, P2Villagers |
| `scripts/summon/` | 1 | 82 | SummonSlotManager |
| `scripts/vitrine/` | 6 | 1219 | CreationPersonnage, HumainReglable, VitrineBrumeval, VitrineHeros, VitrineHud, VitrineLoupGarou |
| `scripts/web/` | 2 | 195 | VelTouchControls, web_menu |

Total : 14593 lignes de GDScript.

## Tests automatiques (GUT)

| Fichier | Tests |
|---|---|
| `test_b01_brumeval_v4.gd` | 8 |
| `test_b02_interieurs_jour_nuit.gd` | 8 |
| `test_b03_habitants.gd` | 7 |
| `test_b04_animaux_secrets.gd` | 10 |
| `test_b05_arc_debuts.gd` | 5 |
| `test_b06_sauvegarde_village.gd` | 3 |
| `test_converted_resources.gd` | 11 |
| `test_data_resources.gd` | 20 |
| `test_g04_feu.gd` | 4 |
| `test_m03_arena.gd` | 13 |
| `test_m04_arena.gd` | 17 |
| `test_m05_arena.gd` | 27 |
| `test_n01_socle_narratif.gd` | 11 |
| `test_n02_arcs_2_a_17.gd` | 5 |
| `test_n03_dragons.gd` | 8 |
| `test_n04_monde_dragons.gd` | 4 |
| `test_p10_mines.gd` | 7 |
| `test_p11m_marais.gd` | 9 |
| `test_p11o_ocean.gd` | 9 |
| `test_p12_alphas.gd` | 9 |
| `test_p1_01_feu_3d.gd` | 6 |
| `test_p1_03_scene.gd` | 4 |
| `test_p1_04_controleur.gd` | 8 |
| `test_p1_05_jauges.gd` | 7 |
| `test_p1_06_levitation.gd` | 6 |
| `test_p1_07_degats.gd` | 10 |
| `test_p1_08_armes.gd` | 10 |
| `test_p1_09_ennemis.gd` | 9 |
| `test_p1_10_boss.gd` | 6 |
| `test_p1_11_hud.gd` | 3 |
| `test_p1_12_sauvegarde.gd` | 3 |
| `test_p1_13_qualite.gd` | 2 |
| `test_p2_02_terrain.gd` | 6 |
| `test_p2_03_village.gd` | 4 |
| `test_p2_04_pnj.gd` | 6 |
| `test_p2_05_quete_intro.gd` | 4 |
| `test_p2_06_ennemis.gd` | 5 |
| `test_p2_07_sauvegarde.gd` | 5 |
| `test_p2a_regions.gd` | 10 |
| `test_p3_routes.gd` | 8 |
| `test_p4_dangers.gd` | 14 |
| `test_p5_corrections.gd` | 2 |
| `test_p5_traques.gd` | 6 |
| `test_p6_regions.gd` | 5 |
| `test_p7_familles.gd` | 6 |
| `test_p8_finitions.gd` | 3 |
| `test_p9_armes_cachees.gd` | 6 |
| `test_raw_export.gd` | 4 |
| `test_slot_presenter.gd` | 5 |
| `test_summon_slot_manager.gd` | 11 |
| `test_v01_vitrine_brumeval.gd` | 4 |
| `test_v02_humain.gd` | 2 |
| `test_web_touch.gd` | 9 |

Total : 394 tests.

## Données de jeu (Resources Godot `.tres`)

| Type | Fichiers |
|---|---|
| competences | 402 |
| ennemis | 125 |
| familles | 39 |
| objets | 156 |
| pnj | 96 |
| quetes | 86 |
| races | 5 |
| regles | 1 |
| styles | 7 |
| synergies | 14 |
| zones | 26 |

## Données JSON et régions

- `godot/data/brumeval` : 1 fichiers
- `godot/data/brumeval_v4` : 7 fichiers
- `godot/data/brut` : 10 fichiers
- `godot/data/catalogue` : 2 fichiers
- `godot/data/mesures` : 1 fichiers
- `godot/data/monde` : 3 fichiers
- `godot/data/narratif` : 52 fichiers
- `godot/data/regions` : 41 fichiers
- `godot/data/res` : 1 fichiers

## Scènes, shaders, ressources graphiques

- Scènes `.tscn` : 9
- Shaders `.gdshader` : 9
- `godot/assets/bibliotheque` : 36310 fichiers
- `godot/assets/externes` : 2099 fichiers
- `godot/assets/humain` : 39 fichiers
- `godot/assets/externes/creatures` : 675 fichiers
- `godot/assets/externes/eau` : 66 fichiers
- `godot/assets/externes/materiaux_pbr` : 460 fichiers
- `godot/assets/externes/nature_realiste` : 128 fichiers
- `godot/assets/externes/objets` : 158 fichiers
- `godot/assets/externes/shaders` : 145 fichiers
- `godot/assets/externes/vfx` : 458 fichiers

## Outils (Python) et documents

- `tools/__pycache__` : 0 fichiers
- `tools/assets` : 1 fichiers
- `tools/doc` : 2 fichiers
- `tools/export_jeu3d` : 5 fichiers
- `tools/humain` : 2 fichiers
- `tools/mesures_jeu3d` : 1 fichiers
- `tools/monde` : 1 fichiers
- `tools/narratif` : 7 fichiers
- `narratif/` : 30 documents
- `echanges/` : 80 documents
- Jeu web gelé : `jeu3d.html` + `js/` + `js3d/` (92 fichiers JS, 15860 lignes) — source de vérité des données (D-018)
