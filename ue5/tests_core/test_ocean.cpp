// Océan : houle déterministe, bateau (vitesse limitée, récifs), plongée, air, pression, poches, remontée forcée, récompense, sauvegarde.
#include "../Velorne/Source/Velorne/Core/VelorneOcean.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	CHECK(OceanSites().size() == 9, "9 sites sous-marins");
	OceanSurface S; CHECK(S.Height(10, 20, 3) == S.Height(10, 20, 3), "houle déterministe");
	double mx = 0; for (int i = 0; i < 500; ++i) mx = std::max(mx, std::fabs(S.Height(i * 0.7, i * 1.3, i * 0.1) - OceanSurface::BaseY)); CHECK(mx < 0.4 * S.Amplitude() + 1e-9 && mx > 0.05, "amplitude bornée");
	S.Storm = true; CHECK(S.Amplitude() > 2.0, "tempête : vagues plus grosses");
	Ocean O; O.SpawnBoat(100, 100); O.OnBoat = true;
	for (int i = 0; i < 600; ++i) O.BoatStep(1.0 / 30, 1.0, 0.0, nullptr);
	CHECK(std::hypot(O.BoatVx, O.BoatVz) <= 4.0 + O.Surf.Wind * 5.0 + 1e-6 && O.BoatZ > 150, "le bateau avance, vitesse limitée par le vent");
	double z0 = O.BoatZ; auto r = O.BoatStep(0.1, 1.0, 0.0, [](double, double) { return true; }); CHECK(O.BoatZ == z0 && O.BoatHp < 100 && !r.Messages.empty(), "récif : le bateau rebondit et s'abîme");
	CHECK(Ocean::MarineSafe(236, 320) && !Ocean::MarineSafe(150, 150), "zones sûres marines");
	CHECK(O.NearestSite(22, 201, 8) == "cimetiere_coques", "site le plus proche");
	CHECK(O.Dive("la_breche") && O.Site == "la_breche" && !O.OnBoat, "plongée");
	double a0 = O.Air; O.UnderwaterStep(5, 10, false, false, false); CHECK(std::fabs(O.Air - (a0 - 5)) < 1e-9, "air : 1 s par seconde");
	O.UnderwaterStep(5, 10, true, false, false); CHECK(std::fabs(O.Air - (a0 - 13)) < 1e-9, "air plus vite en effort");
	O.UnderwaterStep(1, 10, false, true, false); CHECK(std::fabs(O.Air - std::min(O.AirMax, a0 - 13 + 15)) < 1e-9, "poche d'air");
	auto p = O.UnderwaterStep(1, 45, false, false, false); CHECK(p.Damage > 0.9, "pression sous 40 m sans scaphandre");
	auto q = O.UnderwaterStep(1, 45, false, false, true); CHECK(q.Damage == 0.0, "scaphandre");
	O.Air = 0.5; bool forced = false; for (int i = 0; i < 10 && !forced; ++i) forced = O.UnderwaterStep(1, 10, false, false, true).ForcedSurface;
	CHECK(forced && O.Site.empty() && O.Air == O.AirMax, "plus d'air : remontée forcée, air rendu");
	CHECK(O.TakeReward("la_breche") == "hid_lame_maree" && O.TakeReward("la_breche").empty(), "récompense une seule fois");
	int ch = 1; CHECK(O.UseAirItem(ch) && ch == 0 && !O.UseAirItem(ch), "Fiole de Poix : charges");
	unsigned seed = 7; std::vector<std::string> m; O.OnBoat = true; O.BoatX = 150; O.BoatZ = 150; O.EventsT = 0;
	std::string e = O.MarineEvent(1, false, seed, m); CHECK((e == "tempete" || e == "monstre") && !m.empty(), "événement en mer (jour)");
	Json j = O.ToJson(); Ocean P; P.FromJson(j); CHECK(P.Found.count("la_breche") && P.HasBoat && std::fabs(P.BoatX - O.BoatX) < 1e-9, "sauvegarde");
	std::printf("ocean : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
