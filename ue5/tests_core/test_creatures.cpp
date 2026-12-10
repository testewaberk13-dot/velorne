// Patterns des créatures hors boss : 101 fiches (PDF « Patterns des créatures ») appliquées au cerveau d'ennemi.
#include <cstdio>
#include <set>
#include <map>
#include "VelorneEnemyAI.h"
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)

struct Sim {
	EnemyBrain B; CombatTarget T; int strikes = 0, shots = 0, slams = 0; double slamR = 0, lastDmg = 0;
	Sim(const std::string& forme, const std::string& rank, double range = 20) {
		EnemyStats s; s.Id = "x"; s.Hp = 50; s.Damage = 10; s.Speed = 64; s.AttackRange = range; s.Windup = 0.3; s.AttackCooldown = 1.0;
		CreaturePattern p; p.Forme = forme; p.Rank = rank; p.Attack = "Test";
		B.Setup(s, ApplyPattern(EnemyProfile::ForKind("x", false), p, s), Vec2{0, 0});
		T.Hp = T.MaxHp = 50;
		B.OnStrike = [this](const EnemyStrike& k) { ++strikes; lastDmg = k.Dmg; };
		B.OnShoot = [this](Vec2, Vec2) { ++shots; };
		B.OnSlam = [this](Vec2, double r, double) { ++slams; slamR = r; };
	}
	void Run(double sec, Vec2 hero) { for (int i = 0; i < int(sec * 60); ++i) { Vec2 v = B.Step(1.0 / 60.0, T, hero, true); B.Pos = B.Pos + v * (1.0 / 60.0); } }
	void RunFrozen(double sec, Vec2 hero, Vec2 face) { for (int i = 0; i < int(sec * 60); ++i) { B.Facing = face; B.Step(1.0 / 60.0, T, hero, true); } }
};

int main() {
	Json pats, ennemis;
	CHECK(Json::ParseFile("../Velorne/Content/Data/fiches/patterns_creatures.json", pats), "patterns_creatures.json lisible");
	CHECK(Json::ParseFile("../Velorne/Content/Data/fiches/ennemis.json", ennemis), "ennemis.json lisible");
	std::set<std::string> ids, covered; std::map<std::string, int> formes;
	for (const auto& r : ennemis.Items()) if (!r.Get("is_boss").Truthy()) ids.insert(r.Get("id").Str());
	int elites = 0, monstres = 0, vol = 0, n = 0;
	for (const auto& r : pats.Items()) {
		CreaturePattern p = CreaturePattern::FromRow(r); ++n;
		CHECK(ids.count(p.Id) == 1, "chaque fiche correspond à un ennemi existant (hors boss)");
		CHECK(!p.Attack.empty() && !p.Telegraph.empty() && !p.Forme.empty(), "nom du coup, télégraphie et forme présents");
		covered.insert(p.Id); ++formes[p.Forme]; (p.Rank == "elite" ? elites : monstres)++; vol += p.Flying;
	}
	CHECK(n == 101, "101 fiches");
	CHECK(elites == 25 && monstres == 76, "25 élites + 76 monstres");
	CHECK(covered.size() == ids.size(), "tous les ennemis hors boss du jeu ont un pattern");
	CHECK(formes.size() == 8, "8 familles de formes d'attaque");
	CHECK(vol == 10, "10 créatures volantes");
	{ Sim s("arc_melee", "monstre"); s.B.St = EnemyBrain::S::Chase; s.Run(3, Vec2{1.2, 0}); CHECK(s.strikes >= 1, "arc : touche le héros devant"); CHECK(s.B.Prof.ArcDeg == 100, "arc : 100° proposés"); }
	{ Sim s("arc_melee", "monstre"); s.B.St = EnemyBrain::S::Attack; s.Run(0.15, Vec2{1.2, 0}); CHECK(s.strikes == 0, "arc : rien pendant l'armé"); }
	{ Sim s("arc_melee", "monstre"); s.B.St = EnemyBrain::S::Attack; s.RunFrozen(2, Vec2{1.2, 0}, Vec2{-1, 0}); CHECK(s.strikes == 0, "arc : pas de coup dans le dos"); }
	{ Sim s("sequence", "monstre"); s.B.St = EnemyBrain::S::Chase; s.Run(3, Vec2{1.2, 0}); CHECK(s.strikes >= 2 && s.B.AttacksDone >= 1, "séquence : 2 frappes dans une attaque"); CHECK(s.lastDmg < 10, "séquence : dégâts par frappe réduits"); }
	{ Sim s("sequence", "elite"); CHECK(s.B.Prof.Hits == 3 && s.B.Prof.Color == "rouge", "séquence d'élite : 3 frappes, non gardable"); }
	{ Sim s("zone_centree", "monstre"); s.B.St = EnemyBrain::S::Attack; s.RunFrozen(0.75, Vec2{1.2, 0}, Vec2{-1, 0}); CHECK(s.strikes == 1, "zone centrée : touche tout autour, une seule fois"); }
	{ Sim s("charge", "monstre"); s.B.St = EnemyBrain::S::Chase; s.Run(1.5, Vec2{3.0, 0}); CHECK(s.strikes == 1, "charge : un seul coup par charge"); CHECK(s.B.Prof.Kind == "charge" && s.B.Prof.Width > 0, "charge : couloir"); }
	{ Sim s("projectile", "monstre", 160); s.Run(3, Vec2{4.5, 0}); CHECK(s.shots >= 1, "projectile : tir"); }
	{ Sim s("marquage_sol", "monstre"); s.B.St = EnemyBrain::S::Chase; s.Run(2, Vec2{1.2, 0}); CHECK(s.slams >= 1 && s.slamR == 1.6, "marquage : zone de 1,6 m"); }
	{ Sim s("marquage_sol", "elite"); s.B.St = EnemyBrain::S::Chase; s.Run(2, Vec2{1.2, 0}); CHECK(s.slamR == 2.0, "marquage d'élite : zone de 2 m"); }
	{ Sim a("arc_melee", "monstre", 40), b("secteur", "monstre", 40); CHECK(b.B.Prof.Reach > a.B.Prof.Reach && b.B.Prof.ArcDeg < a.B.Prof.ArcDeg, "secteur : plus long et plus étroit que l'arc"); }
	{ EnemyStats s; s.Boss = true; CreaturePattern p; p.Forme = "arc_melee"; EnemyProfile b = EnemyProfile::ForKind("x", true); EnemyProfile r = ApplyPattern(b, p, s); CHECK(r.Kind == b.Kind && r.Forme.empty(), "boss : pattern non appliqué"); }
	{ EnemyStats s; CreaturePattern p; p.Forme = "inconnue"; EnemyProfile r = ApplyPattern(EnemyProfile::ForKind("x", false), p, s); CHECK(r.Forme.empty(), "forme inconnue : profil historique"); }
	for (const char* f : {"arc_melee", "charge", "projectile", "sequence", "marquage_sol", "secteur", "generique", "zone_centree"}) { Sim s(f, "monstre"); CHECK(s.B.Windup >= 0.35, "armé lisible (≥ 0,35 s)"); }
	std::printf("test_creatures : %d vérifications réussies, %d échecs\n", ok, ko);
	return ko ? 1 : 0;
}
