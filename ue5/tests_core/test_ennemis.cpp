// IA ennemie (EnemyAI Godot) : états, attaques télégraphiées, fuite, repli, zone sûre, équilibre, projectiles et zones.
#include "../Velorne/Source/Velorne/Core/VelorneEnemyAI.h"
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)

struct Sim {
	EnemyBrain B; CombatTarget T; int strikes = 0, shots = 0, slams = 0; std::string lastColor;
	Sim(const std::string& kind, double range = 20, double hp = 50) {
		EnemyStats s; s.Id = kind; s.Hp = hp; s.Damage = 8; s.Speed = 64; s.AttackRange = range; s.Windup = 0.3; s.AttackCooldown = 1.0;
		B.Setup(s, EnemyProfile::ForKind(kind, false), Vec2{0, 0});
		T.Hp = T.MaxHp = hp;
		B.OnStrike = [this](const EnemyStrike& k) { ++strikes; lastColor = k.Color; };
		B.OnShoot = [this](Vec2, Vec2) { ++shots; };
		B.OnSlam = [this](Vec2, double, double) { ++slams; };
	}
	void Run(double s, Vec2 hero, bool alive = true) { for (int i = 0; i < int(s * 60); ++i) { Vec2 v = B.Step(1.0 / 60.0, T, hero, alive); B.Pos = B.Pos + v * (1.0 / 60.0); } }
};

int main() {
	{ Sim s("slime"); s.Run(2, Vec2{30, 0}); CHECK(s.B.St == EnemyBrain::S::Patrol && s.B.Pos.Length() > 0.5, "patrouille autour du point d'apparition");
	  s.Run(0.2, Vec2{5, 0}); CHECK(s.B.St == EnemyBrain::S::Alert || s.B.St == EnemyBrain::S::Chase, "héros détecté à 5 m (7 m pour la gelée)");
	  s.Run(4, Vec2{5, 0}); CHECK(s.strikes >= 1 && s.lastColor == "jaune", "attaque de mêlée parable");
	  CHECK((s.B.Pos - Vec2{5, 0}).Length() < 1.7, "poursuite jusqu'à portée"); }
	{ Sim s("slime"); s.Run(0.1, Vec2{1.0, 0}); const int before = s.strikes; s.Run(0.25, Vec2{1.0, 0}); CHECK(s.strikes == before, "pas de coup pendant l'armé (télégraphe)"); }
	{ Sim s("dark_mage", 160); s.Run(3, Vec2{4.5, 0}); CHECK(s.shots >= 1, "mage : tir à distance");
	  Sim r("dark_mage", 160); r.B.St = EnemyBrain::S::Chase; r.Run(0.5, Vec2{1.5, 0}); CHECK(r.B.Pos.X < 0 || r.B.St == EnemyBrain::S::Retreat, "mage : recule si le héros approche"); }
	{ Sim s("orc_warrior"); s.Run(4, Vec2{1.0, 0}); CHECK(s.slams >= 1, "orc : frappe au sol (zone)"); }
	{ Sim s("bee"); s.B.St = EnemyBrain::S::Chase; s.Run(3, Vec2{0.9, 0}); CHECK(s.strikes >= 1 && s.lastColor == "bleu", "abeille : charge esquivable"); }
	{ Sim s("goblin_rogue"); s.B.St = EnemyBrain::S::Chase; s.T.Hp = 10; s.Run(0.1, Vec2{3, 0}); CHECK(s.B.St == EnemyBrain::S::Flee, "gobelin : fuit sous 25 % de PV"); }
	{ Sim s("slime"); s.B.SafeZone = [](const Vec2& p) { return p.X > 2; }; s.Run(1, Vec2{4, 0}); CHECK(s.B.St == EnemyBrain::S::Patrol, "zone sûre : aucune poursuite"); }
	{ Sim s("slime"); s.Run(1, Vec2{100, 0}, false); CHECK(s.B.St == EnemyBrain::S::Patrol, "héros mort : patrouille"); }
	{ Sim s("slime", 20, 100); CHECK(!s.B.OnDamaged(10, 100, false), "petits dégâts : pas de déséquilibre"); CHECK(s.B.OnDamaged(15, 100, false), "20 % des PV en 2 s : déséquilibré");
	  s.Run(0.1, Vec2{30, 0}); CHECK(s.B.St == EnemyBrain::S::Stagger, "état de déséquilibre"); CHECK(s.B.HurtAggro, "touché : menace"); }
	{ Sim s("slime"); s.T.Dead = true; s.Run(0.1, Vec2{1, 0}); CHECK(s.B.St == EnemyBrain::S::Dead, "mort"); }
	{ EnemyHazards H; int hits = 0; H.Shoot(Vec2{0, 0}, Vec2{1, 0}, 8, "bleu"); H.Area(Vec2{10, 10}, 2, 0.5, 11, "rouge");
	  for (int i = 0; i < 60; ++i) H.Step(1.0 / 60.0, Vec2{5, 0}, 0.4, [&](const EnemyHazard&) { ++hits; });
	  CHECK(hits == 1, "projectile : touche le héros sur sa trajectoire"); CHECK(H.Items.empty(), "zone : se déclenche puis disparaît");
	  EnemyHazards H2; int h2 = 0; H2.Area(Vec2{0, 0}, 2, 0.4, 11, "rouge"); for (int i = 0; i < 30; ++i) H2.Step(1.0 / 60.0, Vec2{1, 0}, 0.4, [&](const EnemyHazard& h) { h2 += h.Dmg > 10; });
	  CHECK(h2 == 1, "zone : touche le héros resté dedans"); }
	std::printf("test_ennemis : %d vérifications réussies, %d échecs\n", ok, ko);
	return ko ? 1 : 0;
}
