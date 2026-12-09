// Arène des dragons : équité (annonce ≥ 0,9 s, abri atteignable, forces < marche), plongée 30 %, paratonnerres, charge statique.
#include "../Velorne/Source/Velorne/Core/VelorneDragonArena.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	CHECK(DragonArena::KindOf("varkharys.json") == DragonArena::Kind::Varkharys && DragonArena::KindOf("vaelor.json") == DragonArena::Kind::None, "dragon reconnu par son fichier");
	{ DragonArena A; A.K = DragonArena::Kind::Varkharys; Vec2 H{0, 0};
	  A.OnPattern("Dernier zénith", 3, H, {10, 0}, {-1, 0});
	  CHECK(A.Safe.size() == 3 && A.Zones.size() == 1 && A.Zones[0].T >= DragonArena::TelegraphMin, "Zénith : 3 ombres, frappe annoncée");
	  bool reach = true; for (auto& s : A.Safe) reach &= std::hypot(s.At.X, s.At.Y) - s.R < A.Zones[0].T * DragonArena::HeroWalk; CHECK(reach, "chaque ombre atteignable à pied");
	  DragonArena B = A; Vec2 in = B.Safe[0].At; double dmgIn = 0; for (int i = 0; i < 40; ++i) for (auto& h : B.Step(0.1, 3, in).Hits) dmgIn += h.first;
	  double dmgOut = 0; for (int i = 0; i < 40; ++i) for (auto& h : A.Step(0.1, 3, {40, 40}).Hits) dmgOut += h.first;
	  CHECK(dmgIn == 0.0 && dmgOut > 1.0, "à l'ombre : protégé ; dehors : brûlé");
	  DragonArena F; F.K = DragonArena::Kind::Varkharys; F.OnPattern("Rayon du zénith", 2, {0, 0}, {0, 0}, {1, 0}); CHECK(F.Fire.size() == 4, "rayon : sol brûlant en phase 2"); }
	{ DragonArena A; A.K = DragonArena::Kind::Neragor; A.OnPattern("Chasse verticale", 2, {0, 0}, {5, 0}, {-1, 0});
	  CHECK(A.DamageTakenMult() == 0.3, "plongée : 30 % des dégâts, jamais invincible"); A.OnPatternEnd(); CHECK(A.DamageTakenMult() == 1.0, "refait surface");
	  A.OnPattern("Fléau des abysses", 3, {0, 0}, {5, 0}, {-1, 0}); double mx = 0; for (int i = 0; i < 30; ++i) mx = std::max(mx, A.Step(0.1, 3, {0, 0}).Push.Length());
	  CHECK(mx > 0.5 && mx <= DragonArena::MaxPush + 1e-9 && mx < DragonArena::HeroWalk, "tourbillon : force plus faible que la marche"); }
	{ DragonArena A; A.K = DragonArena::Kind::Tharzul; A.OnPattern("Éclair en chaîne", 2, {0, 0}, {10, 0}, {-1, 0}); CHECK(A.Safe.size() == 2, "foudre : paratonnerres en phase 2");
	  DragonArena J; J.K = DragonArena::Kind::Tharzul; J.OnPattern("Cœur d'orage", 2, {0, 0}, {10, 0}, {-1, 0}); CHECK(J.Safe.size() == 1 && J.Zones.size() == 1, "Jugement sans paratonnerre : un est planté près du héros");
	  DragonArena S; S.K = DragonArena::Kind::Tharzul; std::size_t msgs = 0; for (int i = 0; i < 30; ++i) msgs += S.Step(0.1, 2, {3, 3}).Messages.size();
	  CHECK(msgs >= 1 && !S.Zones.empty(), "charge statique si immobile");
	  DragonArena W; W.K = DragonArena::Kind::Tharzul; double mx = 0; for (int i = 0; i < 50; ++i) mx = std::max(mx, W.Step(0.1, 3, {i * 0.5, 0}).Push.Length()); CHECK(mx > 1.0 && mx <= 2.2, "vent tournant en phase 3"); }
	std::printf("dragons : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
