#include "VelorneEnemyAI.h"
#include <algorithm>
#include <cmath>

namespace velorne {

EnemyProfile EnemyProfile::ForKind(const std::string& kind, bool boss) {
	EnemyProfile p;
	if (boss) { p.Kind = "slam"; p.Color = "rouge"; p.WindupK = 2.0; p.Detect = 14; return p; }
	if (kind == "slime") { p.Detect = 7; }
	else if (kind == "bee") { p.Kind = "charge"; p.Color = "bleu"; p.Detect = 8; }
	else if (kind == "snake") { p.Detect = 7; }
	else if (kind == "goblin_rogue") { p.Flee = 0.25; }
	else if (kind == "orc_warrior") { p.Kind = "slam"; p.Color = "rouge"; p.WindupK = 2.0; }
	else if (kind == "lizard_spearman") { p.Color = "rouge"; p.WindupK = 1.8; }
	else if (kind == "dark_mage") { p.Kind = "shoot"; p.Color = "bleu"; p.Keep = 4; p.Detect = 11; }
	else if (kind == "eyeball") { p.Detect = 8; }
	return p;
}

EnemyStats EnemyStats::FromRow(const Json& r) {
	EnemyStats s;
	s.Id = r.Get("id").Str(); s.Name = r.Has("display_name") ? r.Get("display_name").Str() : s.Id; s.Ai = r.Get("ai").Str();
	s.Hp = r.GetOr("hp", 30.0).ToFloat(); s.Damage = r.GetOr("damage", 6.0).ToFloat(); s.Speed = r.GetOr("speed", 60.0).ToFloat();
	s.AttackRange = r.GetOr("attack_range", 0.0).ToFloat(); s.AttackCooldown = r.GetOr("attack_cooldown_s", 1.2).ToFloat();
	s.Windup = r.GetOr("windup_s", 0.3).ToFloat(); s.Radius = r.GetOr("radius", 10.0).ToFloat();
	s.Xp = static_cast<int>(r.Get("xp").ToInt()); s.GoldMin = static_cast<int>(r.Get("gold_min").ToInt()); s.GoldMax = static_cast<int>(r.Get("gold_max").ToInt());
	s.Boss = r.Get("is_boss").Truthy(); s.Elite = r.Get("is_elite").Truthy();
	return s;
}

const char* EnemyBrain::Name(S s) {
	static const char* N[] = {"patrouille", "alerte", "poursuite", "attaque", "repli", "fuite", "déséquilibre", "mort"};
	return N[static_cast<int>(s)];
}

void EnemyBrain::Setup(const EnemyStats& st, const EnemyProfile& p, Vec2 home) {
	Stats = st; Prof = p; Home = home; Pos = home;
	RangeM = p.Kind != "shoot" ? std::max(1.0, st.AttackRange / 32.0 + 0.6) : std::max(3.0, st.AttackRange / 32.0);
	Windup = std::max(0.35, st.Windup * p.WindupK);
	Cooldown = std::max(0.8, st.AttackCooldown);
	PatrolPts.clear();
	for (int k = 0; k < 4; ++k) PatrolPts.push_back(home + Vec2{std::cos(k * 1.5707963267948966), std::sin(k * 1.5707963267948966)} * p.Patrol);
}

void EnemyBrain::Set(S s) { if (s != St) { St = s; T = 0; } }

void EnemyBrain::Stagger(double s, bool isBoss) {
	StaggerT = std::max(StaggerT, s * (isBoss ? 0.4 : 1.0));
	if (St == S::Attack) Set(S::Stagger);
}

bool EnemyBrain::OnDamaged(double dmg, double maxHp, bool isBoss) {
	HurtAggro = true;
	PoiseAcc += dmg; PoiseT = 2.0;
	if (PoiseAcc >= maxHp * PoiseRatio && StaggerT <= 0.0 && !isBoss) { PoiseAcc = 0; Stagger(0.6, isBoss); return true; }
	return false;
}

Vec2 EnemyBrain::Step(double dt, const CombatTarget& t, Vec2 hero, bool heroAlive) {
	T += dt; Cd = std::max(0.0, Cd - dt); StaggerT = std::max(0.0, StaggerT - dt);
	PoiseT -= dt; if (PoiseT <= 0.0) PoiseAcc = 0;
	if (t.Dead) { Set(S::Dead); HurtAggro = false; Fled = false; return Vec2{}; }
	if (St == S::Dead) Set(S::Patrol);
	if (StaggerT > 0.0) Set(S::Stagger);
	if (t.Stun > 0.0 || t.RootT > 0.0) { if (St == S::Attack && t.Stun > 0.0) Set(S::Stagger); return Vec2{}; }
	const double spd = Stats.Speed / 32.0 * (t.SlowT > 0.0 ? 0.4 : 1.0);
	const Vec2 to = hero - Pos; const double dist = to.Length();
	const bool safe = SafeZone && SafeZone(hero);
	switch (St) {
	case S::Patrol: {
		if (heroAlive && !safe && (HurtAggro || dist <= Prof.Detect)) { Set(S::Alert); return Vec2{}; }
		if (PatrolWait > 0.0) { PatrolWait -= dt; return Vec2{}; }
		const Vec2 p = PatrolPts[PatrolI] - Pos;
		if (p.Length() < 0.4) { PatrolI = (PatrolI + 1) % static_cast<int>(PatrolPts.size()); PatrolWait = 1.0; return Vec2{}; }
		Face(p); return p.Normalized() * spd * 0.5;
	}
	case S::Alert:
		Face(to); if (T >= 0.35) Set(S::Chase);
		return Vec2{};
	case S::Chase:
		if (!heroAlive || safe || ((hero - Home).Length() > Prof.Leash && !HurtAggro)) { Set(S::Patrol); HurtAggro = false; return Vec2{}; }
		if (Prof.Flee > 0.0 && !Fled && t.Hp < t.MaxHp * Prof.Flee) { Fled = true; Set(S::Flee); return Vec2{}; }
		if (Prof.Keep > 0.0 && dist < Prof.Keep) { Set(S::Retreat); return Vec2{}; }
		Face(to);
		if (dist <= RangeM && Cd <= 0.0) { BeginAttack(to); return Vec2{}; }
		if (dist > RangeM * 0.85) return to.Normalized() * spd;
		return Vec2{};
	case S::Attack: return AttackStep(to, dist);
	case S::Retreat:
		Face(to); if (dist >= Prof.Keep + 1.0 || T > 1.5) Set(S::Chase);
		return to.Normalized() * -spd;
	case S::Flee:
		if (T > 3.0) Set(S::Chase);
		return to.Normalized() * (-spd * 1.2);
	case S::Stagger:
		if (StaggerT <= 0.0 && t.Stun <= 0.0 && T > 0.2) Set(S::Chase);
		return Vec2{};
	default: return Vec2{};
	}
}

void EnemyBrain::BeginAttack(Vec2 to) {
	Set(S::Attack); ChargeHit = false; ChargeDir = to.Normalized();
	if (Prof.Kind == "slam" && OnSlam) OnSlam(Pos + to, 2.0, Windup + 0.15);   // zone au sol sur la position du héros
}

Vec2 EnemyBrain::AttackStep(Vec2 to, double dist) {
	if (T < Windup) { if (Prof.Kind != "charge") Face(to); return Vec2{}; }
	if (Prof.Kind == "melee") {
		if (!ChargeHit) {
			ChargeHit = true; ++AttacksDone;
			if (dist <= RangeM + 0.4 && Facing.Dot(to.Normalized()) > 0.3 && OnStrike) OnStrike(EnemyStrike{Stats.Damage, Prof.Color, "melee"});
		}
	} else if (Prof.Kind == "charge") {
		if (T < Windup + 0.4) {
			if (!ChargeHit && dist < 1.0) { ChargeHit = true; if (OnStrike) OnStrike(EnemyStrike{Stats.Damage, Prof.Color, "charge"}); }
			return ChargeDir * 9.0;
		}
		if (!ChargeHit) { ChargeHit = true; ++AttacksDone; }
	} else if (Prof.Kind == "shoot") {
		if (!ChargeHit) { ChargeHit = true; ++AttacksDone; if (OnShoot) OnShoot(Pos, to.Normalized()); }
	} else if (!ChargeHit) { ChargeHit = true; ++AttacksDone; }
	if (T >= Windup + 0.45) { Cd = Cooldown; Set(S::Chase); }
	return Vec2{};
}

void EnemyHazards::Shoot(Vec2 from, Vec2 dir, double dmg, const std::string& color) {
	EnemyHazard h; h.Kind = EnemyHazard::K::Projectile; h.Pos = from; h.Vel = dir * 9.0; h.R = 0.35; h.Life = 3; h.Dmg = dmg; h.Color = color;
	Items.push_back(h);
}
void EnemyHazards::Area(Vec2 at, double r, double delay, double dmg, const std::string& color) {
	EnemyHazard h; h.Kind = EnemyHazard::K::Area; h.Pos = at; h.R = r; h.Delay = delay; h.Dmg = dmg; h.Color = color;
	Items.push_back(h);
}
void EnemyHazards::Step(double dt, Vec2 hero, double heroR, const std::function<void(const EnemyHazard&)>& hit) {
	for (auto& h : Items) {
		if (h.Done) continue;
		if (h.Kind == EnemyHazard::K::Projectile) {
			h.Pos = h.Pos + h.Vel * dt; h.Life -= dt;
			if (h.Life <= 0.0 || (IsSolid && IsSolid(h.Pos))) { h.Done = true; continue; }
			if ((h.Pos - hero).Length() <= h.R + heroR) { h.Done = true; hit(h); }
		} else {
			h.Delay -= dt;
			if (h.Delay <= 0.0) { h.Done = true; if ((h.Pos - hero).Length() <= h.R + heroR) hit(h); }
		}
	}
	Items.erase(std::remove_if(Items.begin(), Items.end(), [](const EnemyHazard& h) { return h.Done; }), Items.end());
}

} // namespace velorne
