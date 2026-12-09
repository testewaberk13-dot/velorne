// Tests de propriétés du combat aérien V1.0, deuxième partie (proposition) : trajectoires d'énergie, six familles
// d'ennemis volants, phases aériennes des boss. Données : trajectoires.json, aerien_ennemis.json, boss_aerien.json.
#include "../Velorne/Source/Velorne/Core/VelorneTrajectory.h"
#include "../Velorne/Source/Velorne/Core/VelorneAirEnemy.h"
#include "../Velorne/Source/Velorne/Core/VelorneAirBoss.h"
#include "../Velorne/Source/Velorne/Core/VelorneSkills.h"
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s (l.%d)\n", m, __LINE__); } } while (0)
static const char* Fiches = "../Velorne/Content/Data/fiches/";
static double Flat2(const Vec3& A, const Vec3& B) { return (A.XY() - B.XY()).Length(); }
static Json Load(const char* F) { Json J; std::string E; Json::ParseFile(std::string(Fiches) + F, J, &E); return J; }

struct TestRandom : IRandom { double V = 0.3; double Next01() override { return V; } };

// --------------------------------------------------------------- trajectoires
static void TestTrajectories() {
	TrajectoryRules R; std::string Err;
	CHECK(R.LoadJson(Load("trajectoires.json"), &Err), "chargement de trajectoires.json");
	CHECK(R.Specs.size() == 5, "cinq trajectoires (directe, courbe, multiple, embranchements, poursuite)");
	CHECK(R.For("proj", "projectile de givre") && R.For("proj", "projectile de givre")->Kind == TrajKind::Pursuit, "projectile : poursuite limitée");
	CHECK(R.For("proj", "orbe de lumière")->Kind == TrajKind::Curve, "orbe : courbe (mot prioritaire)");
	CHECK(R.For("chain", "arc électrique")->Kind == TrajKind::Branch, "chaîne : embranchements");
	CHECK(R.For("rain", "pluie")->Kind == TrajKind::Multiple, "pluie : multiple");
	CHECK(R.For("nova", "explosion") == nullptr, "nova : pas de trajectoire (forme d'avant)");
	CHECK(R.For("zone", "zone") == nullptr && R.For("buff", "soin") == nullptr, "zones et soins : pas de trajectoire");
	for (const auto& KV : R.Specs) CHECK(KV.second.Life <= 6.0 && KV.second.Life > 0.0, "durée de vie bornée (aucune poursuite sans fin)");

	// directe : ligne droite
	{
		const TrajSpec& S = R.Specs.at("directe");
		auto Sh = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, -1, nullptr);
		CHECK(Sh.size() == 1, "directe : un projectile");
		for (int i = 0; i < 30; ++i) TrajectoryMotion::Advance(Sh[0], S, 1.0 / 60.0, nullptr);
		CHECK(std::fabs(Sh[0].Pos.Y) < 1e-9 && std::fabs(Sh[0].Pos.Z - 5) < 1e-9 && Sh[0].Pos.X > 9.9, "directe : reste sur sa ligne");
	}
	// courbe : s'écarte de la ligne puis atteint une cible immobile
	{
		const TrajSpec& S = R.Specs.at("courbe");
		const Vec3 Tg{10, 0, 5};
		auto Sh = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, 0, &Tg, 1.0);
		double MaxLat = 0, MinD = 1e9;
		for (int i = 0; i < 200 && !Sh[0].Done; ++i) {
			TrajectoryMotion::Advance(Sh[0], S, 1.0 / 60.0, &Tg);
			MaxLat = std::max(MaxLat, std::fabs(Sh[0].Pos.Y)); MinD = std::min(MinD, Sh[0].Pos.DistanceTo(Tg));
		}
		CHECK(MaxLat > 1.5, "courbe : trajectoire incurvée (écart latéral visible)");
		CHECK(MinD < S.Radius, "courbe : atteint une cible immobile");
	}
	// courbe : suivi limité — une cible qui fuit vite n'est pas rattrapée
	{
		const TrajSpec& S = R.Specs.at("courbe");
		Vec3 Tg{10, 0, 5};
		auto Sh = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, 0, &Tg, 1.0);
		double MinD = 1e9;
		for (int i = 0; i < 200 && !Sh[0].Done; ++i) { Tg.Y += 8.0 / 60.0; TrajectoryMotion::Advance(Sh[0], S, 1.0 / 60.0, &Tg); MinD = std::min(MinD, Sh[0].Pos.DistanceTo(Tg)); }
		CHECK(MinD > S.Radius + 0.4, "courbe : une cible qui se déplace vite échappe (suivi plafonné)");
	}
	// poursuite : corrige vers une cible lente, perd une cible qui esquive derrière elle
	{
		const TrajSpec& S = R.Specs.at("poursuite");
		Vec3 Tg{12, 3, 5};
		auto Sh = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, 0, nullptr);   // lancé tout droit, sans viser
		Sh[0].Target = 0; Sh[0].Locked = true;
		double MinD = 1e9;
		for (int i = 0; i < 120 && !Sh[0].Done; ++i) { TrajectoryMotion::Advance(Sh[0], S, 1.0 / 60.0, &Tg); MinD = std::min(MinD, Sh[0].Pos.DistanceTo(Tg)); }
		CHECK(MinD < 1.0, "poursuite : corrige sa trajectoire vers une cible proche de sa ligne");
		auto Sh2 = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, 0, nullptr);
		Sh2[0].Target = 0; Sh2[0].Locked = true;
		Vec3 Behind{-5, 0, 5};
		for (int i = 0; i < 5; ++i) TrajectoryMotion::Advance(Sh2[0], S, 1.0 / 60.0, &Behind);
		CHECK(!Sh2[0].Locked, "poursuite : une cible sortie du cône est perdue (esquive)");
		const double Y0 = Sh2[0].Pos.Y;
		for (int i = 0; i < 20; ++i) TrajectoryMotion::Advance(Sh2[0], S, 1.0 / 60.0, &Behind);
		CHECK(std::fabs(Sh2[0].Pos.Y - Y0) < 1e-9, "poursuite : après la perte, continue tout droit");
		// virage plafonné : sur un pas, l'angle tourné ne dépasse pas TurnRate × dt
		auto Sh3 = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, 0, nullptr);
		Sh3[0].Target = 0; Sh3[0].Locked = true;
		Vec3 Side{5, 5, 5};
		const Vec3 V0 = Sh3[0].Vel.Normalized();
		TrajectoryMotion::Advance(Sh3[0], S, 0.1, &Side);
		const double A = std::acos(std::min(1.0, V0.Dot(Sh3[0].Vel.Normalized())));
		CHECK(A <= S.TurnRate * 0.1 + 1e-6, "poursuite : virage plafonné");
		int Steps = 0; auto Sh4 = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, -1, nullptr);
		while (!Sh4[0].Done && Steps < 100000) { TrajectoryMotion::Advance(Sh4[0], S, 1.0 / 60.0, nullptr); ++Steps; }
		CHECK(Sh4[0].Done && Steps <= static_cast<int>(S.Life * 60) + 2, "poursuite : disparaît à la fin de sa durée de vie");
	}
	// multiple : plusieurs projectiles dans des directions différentes
	{
		const TrajSpec& S = R.Specs.at("multiple");
		auto Sh = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, -1, nullptr);
		CHECK(static_cast<int>(Sh.size()) == S.Count, "multiple : nombre de projectiles");
		bool Distinct = true;
		for (size_t i = 1; i < Sh.size(); ++i) if (Sh[i].Vel.Normalized().Dot(Sh[i - 1].Vel.Normalized()) > 0.9999) Distinct = false;
		CHECK(Distinct, "multiple : directions différentes (éventail)");
		const Vec3 Tg{10, 0, 5};
		auto Sc = TrajectoryMotion::Launch(S, {0, 0, 5}, {1, 0, 0}, 0, &Tg);
		int Reach = 0;
		for (auto& X : Sc) { double MinD = 1e9; for (int i = 0; i < 200 && !X.Done; ++i) { TrajectoryMotion::Advance(X, S, 1.0 / 60.0, &Tg); MinD = std::min(MinD, X.Pos.DistanceTo(Tg)); } if (MinD < S.Radius + 0.5) ++Reach; }
		CHECK(Reach == S.Count, "multiple avec cible : les arcs convergent vers elle");
	}
	// sort complet dans le monde de combat : embranchements vers les adversaires proches
	{
		CombatWorld W; TestRandom Rg; W.Rng = &Rg; W.Trajectories = &R;
		for (int i = 0; i < 4; ++i) { CombatTarget T; T.Pos = {10.0 + i * 2.0, 0}; T.Z = 6; T.Alt = 5; T.Hp = T.MaxHp = 1000; W.AddTarget(T); }
		int Hits = 0;
		CastTrajectory(W, R.Specs.at("embranchements"), "test", {0, 0, 6}, {1, 0, 0}, 0, 0.0, [&](CombatWorld&, CombatTarget& E, double M) { ++Hits; E.Hp -= 100 * M; });
		for (int i = 0; i < 240; ++i) W.Step(1.0 / 60.0);
		CHECK(Hits == 4, "embranchements : la cible et trois adversaires proches touchés");
		CHECK(W.Targets[0].Hp < W.Targets[1].Hp, "embranchements : les branches font moins de dégâts que le trait principal");
		CHECK(W.Spells.empty(), "embranchements : sort terminé");
	}
	// sorts de la bibliothèque : en vol, un projectile devient une trajectoire ; au sol contre une cible au sol, rien ne change
	{
		SkillLibrary Lib; Lib.LoadJson(Load("competences.json"), Load("familles.json"));
		const SkillDef* Proj = nullptr;
		for (const auto& KV : Lib.Skills)
			if (KV.second.Family != "feu" && !KV.second.IsUltimate && FamilySpells::Archetype(KV.second) == "proj") { Proj = &KV.second; break; }
		CHECK(Proj != nullptr, "bibliothèque : un sort de projectile");
		if (Proj) {
			CombatWorld W; TestRandom Rg; W.Rng = &Rg; W.Trajectories = &R;
			CombatTarget T; T.Pos = {6, 0}; T.Z = 1; T.Hp = T.MaxHp = 1e6; W.AddTarget(T);
			CastContext C; C.Target = 0; C.A = 0;
			W.Caster.Pos = {0, 0}; W.Caster.Z = 1;
			FamilySpells::Cast(W, Lib, *Proj, C);
			CHECK(!W.Spells.back()->IsTrajectory(), "au sol, cible au sol : sort d'avant");
			W.Spells.clear();
			W.Caster.Airborne = true; W.Caster.Z = 6; W.Caster.FloorZ = 0;
			FamilySpells::Cast(W, Lib, *Proj, C);
			CHECK(W.Spells.back()->IsTrajectory(), "en vol : trajectoire aérienne");
			for (int i = 0; i < 180; ++i) W.Step(1.0 / 60.0);
			CHECK(W.Targets[0].Hp < 1e6, "en vol : la trajectoire atteint la cible au sol");
			W.Caster.Airborne = false; W.Trajectories = nullptr; W.Spells.clear();
			FamilySpells::Cast(W, Lib, *Proj, C);
			CHECK(!W.Spells.back()->IsTrajectory(), "sans trajectoires.json : sort d'avant");
		}
		// effet posé au sol : n'atteint pas une cible volant haut
		const SkillDef* Zone = nullptr;
		for (const auto& KV : Lib.Skills)
			if (KV.second.Family != "feu" && !KV.second.IsUltimate && FamilySpells::Archetype(KV.second) == "zone") { Zone = &KV.second; break; }
		if (Zone) {
			CombatWorld W; TestRandom Rg; W.Rng = &Rg; W.Trajectories = &R;
			CombatTarget High; High.Pos = {5, 0}; High.Z = 8; High.Alt = 7; High.Hp = High.MaxHp = 1e6; W.AddTarget(High);
			CombatTarget Low; Low.Pos = {5, 0.5}; Low.Z = 1; Low.Alt = 0; Low.Hp = Low.MaxHp = 1e6; W.AddTarget(Low);
			CastContext C; C.HasTx = true; C.Tx = {5, 0};
			FamilySpells::Cast(W, Lib, *Zone, C);
			for (int i = 0; i < 120; ++i) W.Step(1.0 / 60.0);
			CHECK(W.Targets[0].Hp == 1e6 && W.Targets[1].Hp < 1e6, "zone au sol : touche la cible au sol, pas la cible en vol");
		}
	}
}

// --------------------------------------------------------------- ennemis volants
struct AirSim {
	AirBrain B; AirShots Shots; int Strikes = 0, ShotsHit = 0; double Ground = 0;
	AirSim(const AirEnemyProfile& P, Vec3 Home, AirCoordinator* C = nullptr, int Id = 0, int Slot = 0, int Count = 1) {
		B.Id = Id; B.Slot = Slot; B.SlotCount = Count; B.Coord = C;
		B.Setup(P, Home, 10, 100, false);
		B.OnStrike = [this](const AirStrike&) { ++Strikes; };
		B.OnShoot = [this](Vec3 F, Vec3 D, double S) { Shots.Shoot(F, D, S, 10, "bleu"); };
	}
	void Run(double S, Vec3 Hero, Vec3 HeroVel = {}, bool Moving = false) {
		for (int i = 0; i < static_cast<int>(S * 60); ++i) {
			B.Pos = B.Step(1.0 / 60.0, Hero, HeroVel, true, Ground, 0, false);
			Shots.Step(1.0 / 60.0, Hero, 0.4, 0.9, [this](const AirShot&) { ++ShotsHit; });
			if (Moving) Hero = Hero + HeroVel * (1.0 / 60.0);
		}
	}
};

static void TestAirEnemies() {
	AirEnemyRules R; std::string Err;
	CHECK(R.LoadJson(Load("aerien_ennemis.json"), &Err), "chargement d'aerien_ennemis.json");
	CHECK(R.Roles.size() == 6, "six familles de comportements");
	CHECK(R.IsFlyer("bat", "flyer") && R.IsFlyer("inconnu", "swooper") && !R.IsFlyer("loup", "melee"), "volants : fiches flyer et swooper");
	CHECK(R.For("sylphe_celeste", "flyer").Role == AirRole::Shooter, "sylphe : tireur");
	CHECK(R.For("inconnu", "flyer").Role == AirRole::Predator, "rôle par défaut : prédateur");
	for (const auto& KV : R.Roles) CHECK(KV.second.Windup >= 0.3, "chaque attaque s'annonce (armé ≥ 0,3 s)");

	// patrouille en vol à l'altitude de croisière, pas d'attaque si le héros est loin
	{
		AirSim S(R.Roles.at("predateur"), {0, 0, 3.5});
		S.Run(5, {40, 0, 1});
		CHECK(S.B.St == AirBrain::S::Hover && S.Strikes == 0, "prédateur : vole en attendant, sans attaquer un héros lointain");
		CHECK(std::fabs(S.B.Pos.Z - 3.5) < 1.0, "prédateur : altitude de croisière");
	}
	// prédateur : approche, attaque, puis retrait
	{
		AirSim S(R.Roles.at("predateur"), {0, 0, 3.5});
		bool Retreat = false, Windup = false;
		for (int i = 0; i < 60 * 12; ++i) { S.Run(1.0 / 60.0, {5, 0, 1}); Retreat |= S.B.St == AirBrain::S::Retreat; Windup |= S.B.St == AirBrain::S::Windup; }
		CHECK(Windup, "prédateur : annonce son attaque");
		CHECK(S.Strikes >= 2, "prédateur : touche un héros immobile");
		CHECK(Retreat, "prédateur : se retire après l'attaque");
	}
	// tireur : garde ses distances et tire
	{
		AirSim S(R.Roles.at("tireur"), {0, 0, 5});
		double MinD = 1e9;
		for (int i = 0; i < 60 * 10; ++i) { S.Run(1.0 / 60.0, {6, 0, 1}); if (i > 120) MinD = std::min(MinD, S.B.Pos.DistanceTo({6, 0, 1})); }
		CHECK(S.B.Volleys >= 2, "tireur : tire plusieurs salves");
		CHECK(S.ShotsHit >= 1, "tireur : ses tirs atteignent un héros immobile");
		CHECK(MinD > 4.0, "tireur : garde ses distances");
		CHECK(S.Strikes == 0, "tireur : pas de corps à corps");
	}
	// intercepteur : touche un héros en mouvement (anticipation)
	{
		AirSim S(R.Roles.at("intercepteur"), {0, 0, 3});
		S.Run(12, {4, -6, 1}, {0, 2.0, 0}, true);
		CHECK(S.Strikes >= 1, "intercepteur : coupe la trajectoire d'un héros en mouvement");
	}
	// lourd : lent, ne se retire pas, difficile à déséquilibrer
	{
		AirSim S(R.Roles.at("lourd"), {0, 0, 2.5});
		S.Run(2, {3, 0, 1});
		CHECK(S.B.Vel.Length() <= R.Roles.at("lourd").StrikeSpeed + 1e-6, "lourd : vitesse bornée");
		bool Retreat = false;
		for (int i = 0; i < 60 * 10; ++i) { S.Run(1.0 / 60.0, {3, 0, 1}); Retreat |= S.B.St == AirBrain::S::Retreat; }
		CHECK(!Retreat, "lourd : ne se retire pas");
		AirBrain L; L.Setup(R.Roles.at("lourd"), {0, 0, 2.5}, 10, 100, false);
		AirBrain P; P.Setup(R.Roles.at("predateur"), {0, 0, 3.5}, 10, 100, false);
		CHECK(!L.OnDamaged(20) && P.OnDamaged(20), "lourd : 20 % des PV ne le déséquilibrent pas (le prédateur, si)");
	}
	// essaim : angles différents, assauts simultanés limités
	{
		AirCoordinator Co; Co.MaxAttackers = R.MaxAttackers;
		std::vector<AirSim*> Sw;
		for (int i = 0; i < 5; ++i) Sw.push_back(new AirSim(R.Roles.at("essaim"), {std::cos(i * 1.2) * 2.0, std::sin(i * 1.2) * 2.0, 2.5}, &Co, i, i, 5));
		int MaxSim = 0, Total = 0;
		for (int k = 0; k < 60 * 12; ++k) {
			int Now = 0;
			for (AirSim* S : Sw) { S->Run(1.0 / 60.0, {0, 0, 1}); if (S->B.St == AirBrain::S::Windup || S->B.St == AirBrain::S::Strike) ++Now; }
			MaxSim = std::max(MaxSim, Now);
		}
		for (AirSim* S : Sw) Total += S->Strikes;
		CHECK(MaxSim <= R.MaxAttackers, "essaim : jamais plus d'assauts simultanés que la limite");
		CHECK(Total >= 4, "essaim : attaque à tour de rôle");
		double MinSep = 1e9;
		for (size_t i = 0; i < Sw.size(); ++i) for (size_t j = i + 1; j < Sw.size(); ++j)
			if (Sw[i]->B.St == AirBrain::S::Approach && Sw[j]->B.St == AirBrain::S::Approach) MinSep = std::min(MinSep, Sw[i]->B.Pos.DistanceTo(Sw[j]->B.Pos));
		CHECK(MinSep > 0.5, "essaim : positions réparties autour du héros");
		for (AirSim* S : Sw) delete S;
	}
	// gardien : n'attaque que dans sa zone, change d'altitude
	{
		AirEnemyProfile G = R.Roles.at("gardien");
		AirSim S(G, {0, 0, 5});
		S.Run(10, {G.GuardRadius + 6, 0, 1});
		CHECK(S.Strikes == 0, "gardien : ignore un héros hors de sa zone");
		double Zmin = 1e9, Zmax = -1e9;
		for (int i = 0; i < 60 * 12; ++i) { S.Run(1.0 / 60.0, {G.GuardRadius + 6, 0, 1}); Zmin = std::min(Zmin, S.B.Pos.Z); Zmax = std::max(Zmax, S.B.Pos.Z); }
		CHECK(Zmax - Zmin > 2.5, "gardien : alterne haute et basse altitude");
		AirSim S2(G, {0, 0, 5});
		S2.Run(10, {3, 0, 1});
		CHECK(S2.Strikes >= 1, "gardien : attaque un héros entré dans sa zone");
		AirSim S3(G, {0, 0, 5});
		S3.Run(4, {3, 0, 1});
		S3.Run(8, {G.GuardRadius + 10, 0, 1});
		CHECK(Flat2(S3.B.Pos, {0, 0, 0}) < G.GuardRadius, "gardien : revient dans sa zone quand le héros la quitte");
	}
	// déséquilibre : perd de l'altitude ; mort : tombe au sol
	{
		AirSim S(R.Roles.at("predateur"), {0, 0, 5});
		S.Run(1, {20, 0, 1});
		const double Z0 = S.B.Pos.Z;
		S.B.Stagger(1.2);
		S.Run(1.0, {20, 0, 1});
		CHECK(S.B.Pos.Z < Z0 - 1.0, "déséquilibre : l'ennemi perd de l'altitude (ouverture)");
		for (int i = 0; i < 60 * 3; ++i) S.B.Pos = S.B.Step(1.0 / 60.0, {20, 0, 1}, {}, true, 0, 0, true);
		CHECK(S.B.St == AirBrain::S::Dead && S.B.Pos.Z < 0.5, "mort : tombe au sol");
	}
	// héros mort : plus d'attaque
	{
		AirSim S(R.Roles.at("predateur"), {0, 0, 3.5});
		for (int i = 0; i < 60 * 6; ++i) S.B.Pos = S.B.Step(1.0 / 60.0, {3, 0, 1}, {}, false, 0, 0, false);
		CHECK(S.Strikes == 0, "héros mort : aucune attaque");
	}
	// tirs 3D : un héros nettement plus haut ou plus bas que le tir n'est pas touché
	{
		AirShots Sh; int H = 0;
		Sh.Shoot({0, 0, 1}, {1, 0, 0}, 10, 5, "bleu");
		for (int i = 0; i < 60; ++i) Sh.Step(1.0 / 60.0, {5, 0, 8}, 0.4, 0.9, [&](const AirShot&) { ++H; });
		CHECK(H == 0, "tir 3D : passe sous un héros en vol");
	}
}

// --------------------------------------------------------------- boss aériens
static void TestAirBoss() {
	AirBossRules R; std::string Err;
	CHECK(R.LoadJson(Load("boss_aerien.json"), &Err), "chargement de boss_aerien.json");
	const AirBossDef* V = R.Find("varkharys.json");
	CHECK(V && V->AirPhase(2) && !V->AirPhase(1), "Varkharys : phase 2 en vol");
	CHECK(R.Find("neragor") && R.Find("neragor")->AirPhases.empty(), "Néragor : aucune phase aérienne");
	CHECK(R.Find("vaelor") == nullptr, "boss sans entrée : aucune couche aérienne");
	for (const auto& KV : R.Bosses) CHECK(KV.second.DiveWindup >= 0.9 && KV.second.AntiAirWindup >= 0.9, "annonces d'au moins 0,9 s");

	AirBossLayer L; L.Setup(*V);
	auto Run = [&](double S, int Phase, boss::Etat E, Vec2 Hero, double HeroAlt, int& Hits) {
		for (int i = 0; i < static_cast<int>(S * 60); ++i) { auto O = L.Step(1.0 / 60.0, Phase, E, {0, 0}, Hero, HeroAlt); Hits += static_cast<int>(O.Hits.size()); }
	};
	int Hits = 0;
	Run(3, 1, boss::Etat::Respiration, {4, 0}, 0, Hits);
	CHECK(!L.Airborne(), "phase 1 : au sol");
	Run(4, 2, boss::Etat::Actif, {4, 0}, 0, Hits);
	CHECK(L.Airborne() && L.Alt > V->Altitude - 0.5, "phase 2 : s'envole à son altitude");
	Run(1, 2, boss::Etat::Recuperation, {4, 0}, 0, Hits);
	CHECK(L.Alt < V->Altitude - 3.0, "récupération : redescend (fenêtre d'attaque)");
	// plongée : annoncée, touche un héros immobile au point visé, puis reste à portée
	AirBossLayer D; D.Setup(*V); D.DiveCd = 0;
	int DHits = 0; bool Tele = false, Low = false; double TeleT = 0;
	for (int i = 0; i < 60 * 8; ++i) {
		auto O = D.Step(1.0 / 60.0, 2, boss::Etat::Respiration, {0, 0}, {6, 0}, 0);
		DHits += static_cast<int>(O.Hits.size());
		if (O.Telegraph && D.M == AirBossLayer::Mode::DiveWindup) { Tele = true; TeleT += 1.0 / 60.0; }
		Low |= D.M == AirBossLayer::Mode::Low;
	}
	CHECK(Tele && TeleT >= 0.9 - 1e-6, "plongée : annoncée au moins 0,9 s");
	CHECK(DHits >= 1 && D.Dives >= 1, "plongée : touche un héros resté au point visé");
	CHECK(Low, "plongée : le boss reste à portée ensuite (fenêtre)");
	// esquive : le héros quitte le point visé après qu'il s'est figé
	AirBossLayer E; E.Setup(*V); E.DiveCd = 0;
	int EHits = 0; Vec2 Hero{6, 0};
	for (int i = 0; i < 60 * 4; ++i) {
		if (E.M == AirBossLayer::Mode::DiveWindup && E.T > V->DiveWindup - 0.25) Hero = {6, 6};
		auto O = E.Step(1.0 / 60.0, 2, boss::Etat::Respiration, {0, 0}, Hero, 0); EHits += static_cast<int>(O.Hits.size());
	}
	CHECK(EHits == 0 && E.Dives >= 1, "plongée : esquivable en quittant le point visé");
	// contre : parade pendant la plongée → cloué au sol
	AirBossLayer C; C.Setup(*V); C.DiveCd = 0;
	bool Countered = false;
	for (int i = 0; i < 60 * 4 && !Countered; ++i) { C.Step(1.0 / 60.0, 2, boss::Etat::Respiration, {0, 0}, {6, 0}, 0); if (C.M == AirBossLayer::Mode::Diving) Countered = C.OnParry(); }
	CHECK(Countered && C.M == AirBossLayer::Mode::Grounded && C.Vulnerable(), "contre : la plongée parée cloue le boss au sol");
	AirBossLayer C2; C2.Setup(*V);
	CHECK(!C2.OnParry(), "parade hors plongée : pas de contre");
	// riposte anti-aérienne contre un héros qui reste hors d'atteinte au-dessus d'un boss au sol
	AirBossLayer A; A.Setup(*V);
	int AHits = 0;
	for (int i = 0; i < 60 * 6; ++i) { auto O = A.Step(1.0 / 60.0, 1, boss::Etat::Respiration, {0, 0}, {3, 0}, 6.0); AHits += static_cast<int>(O.Hits.size()); }
	CHECK(AHits >= 1 && A.AntiAirs >= 1, "riposte : le héros immobile en hauteur est touché");
	AirBossLayer A2; A2.Setup(*V);
	int A2Hits = 0;
	for (int i = 0; i < 60 * 6; ++i) { const Vec2 H{3.0 + i * 0.08, 0}; auto O = A2.Step(1.0 / 60.0, 1, boss::Etat::Respiration, {0, 0}, H, 6.0); A2Hits += static_cast<int>(O.Hits.size()); }
	CHECK(A2Hits == 0, "riposte : esquivable en se déplaçant");
	// portées verticales
	AirBossLayer G; G.Setup(*V);
	CHECK(G.VolumesReach(1.0) && !G.VolumesReach(6.0), "boss au sol : ses volumes n'atteignent pas un héros haut");
	CHECK(G.MeleeReach(0.0) && !G.MeleeReach(8.0), "mêlée : le héros au sol atteint le boss au sol, pas depuis 8 m");
	// mort : redescend, plus d'attaque
	AirBossLayer M; M.Setup(*V); M.DiveCd = 0;
	int MHits = 0;
	for (int i = 0; i < 60 * 6; ++i) { auto O = M.Step(1.0 / 60.0, 2, boss::Etat::Mort, {0, 0}, {3, 0}, 6.0); MHits += static_cast<int>(O.Hits.size()); }
	CHECK(MHits == 0 && !M.Airborne(), "boss mort : au sol, aucune attaque");
}

int main() {
	TestTrajectories();
	TestAirEnemies();
	TestAirBoss();
	std::printf("Combat aérien (trajectoires, volants, boss) : %d vérifications réussies, %d échecs\n", ok, ko);
	return ko == 0 ? 0 : 1;
}
