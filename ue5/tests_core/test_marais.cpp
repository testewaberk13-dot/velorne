// Marécages : marée, boue seulement à marée basse, enlisement, bottes, perche, tourbière (équivalences de test_p11m_marais.gd).
#include "../Velorne/Source/Velorne/Core/VelorneSwamp.h"
#include <cmath>
#include <cstdio>
using namespace velorne;
static int ok = 0, ko = 0;
#define CHECK(c, m) do { if (c) ++ok; else { ++ko; std::printf("ÉCHEC : %s\n", m); } } while (0)
int main() {
	Json j; std::string e;
	if (!Json::ParseFile("../../godot/data/regions/marais/region.json", j, &e)) { std::printf("données du marais absentes (%s) : test ignoré\n", e.c_str()); return 0; }
	RegionData R; CHECK(R.Load(j, &e), "marais chargé");
	SwampModel S; S.Setup(R); CHECK(S.Ready(), "grille prête");
	{ double lo = 1, hi = 0; for (int i = 0; i < 48; ++i) { SwampModel::In in; in.Dt = SwampModel::CycleS / 48.0; in.X = -999; S.Step(in); lo = std::fmin(lo, S.Level); hi = std::fmax(hi, S.Level); }
	  CHECK(lo < 0.02 && hi > 0.98, "marée sur un cycle : 0 à 1"); }
	// case d'eau à moins de 1 m de la terre, dans la région
	double px = 0, pz = 0; bool f = false;
	for (int k = 0; k < R.Nx * R.Nz && !f; ++k) if (R.Water[k] == 1) { double x = R.X0 + (k % R.Nx) * R.Step, z = R.Z0 + (k / R.Nx) * R.Step;
		SwampModel T; T.Setup(R); T.T = SwampModel::CycleS * 0.75; SwampModel::In in; in.X = -999; T.Step(in); if (R.Covers(x, z) && T.TerrainAt(x, z) == "boue") { px = x; pz = z; f = true; } }
	CHECK(f, "une case de boue existe à marée basse");
	S.T = SwampModel::CycleS * 0.25; { SwampModel::In in; in.X = -999; S.Step(in); } CHECK(S.TerrainAt(px, pz) == "eau" && !S.MudOpen, "marée haute : eau");
	S.T = SwampModel::CycleS * 0.75; { SwampModel::In in; in.X = -999; auto o = S.Step(in); CHECK(S.TerrainAt(px, pz) == "boue" && S.MudOpen && !o.Messages.empty(), "marée basse : boue, message"); }
	SwampModel::Out o; for (int i = 0; i < 10; ++i) { SwampModel::In in; in.X = px; in.Z = pz; in.Dt = 0.5; o = S.Step(in); }
	CHECK(S.Kind == "boue" && o.Speed < 0.45, "immobile dans la boue : on s'enlise");
	CHECK(S.UsePole() && S.Sink == 0.0, "la perche dégage");
	{ SwampModel::In in; in.X = px; in.Z = pz; in.Dt = 0.1; in.Bottes = true; in.Moving = true; auto b = S.Step(in); CHECK(std::fabs(b.Speed - 0.7) < 0.05, "bottes : 0,7"); }
	{ SwampModel::In in; in.X = SwampModel::Peat()[0].first; in.Z = SwampModel::Peat()[0].second; in.Dt = 0.1; auto g = S.Step(in); bool bulles = false; for (auto& m : g.Messages) bulles |= m.find("bulles vertes") != std::string::npos; CHECK(S.Kind == "tourbiere" && bulles, "tourbière : bulles vertes"); }
	{ SwampModel::In in; in.X = SwampModel::Peat()[0].first; in.Z = SwampModel::Peat()[0].second; in.Dt = 1; double dmg = 0; for (int i = 0; i < 6; ++i) dmg += S.Step(in).Damage; CHECK(dmg > 0, "gaz : dégâts après 3 s"); }
	{ SwampModel S2; S2.Setup(R);
	  CHECK(S2.HasIsland && S2.IsWater(S2.IslandX, S2.IslandZ), "île engloutie au milieu de l'eau");
	  S2.Level = 0.2; CHECK(S2.IslandOpen(23.0) && !S2.IslandOpen(12.0), "île : marée basse, la nuit seulement");
	  CHECK(S2.Docks.size() == 2 && S2.IsWater(S2.Docks[0].WaterX, S2.Docks[0].WaterZ) && !R.IsBlocked(S2.Docks[0].LandX, S2.Docks[0].LandZ), "deux pontons (terre atteignable / eau)");
	  CHECK(S2.HasPlank && S2.StepOnPlank(S2.PlankX, S2.PlankZ) && !S2.StepOnPlank(S2.PlankX, S2.PlankZ), "la planche pourrie cède une fois");
	  CHECK(S2.RepairPlank() && !S2.StepOnPlank(S2.PlankX, S2.PlankZ), "planche réparée : elle tient");
	  CHECK(!S2.RootSpots(4).empty(), "racines de vase sur la boue"); }
	std::printf("marais : %d ok, %d échec\n", ok, ko); return ko ? 1 : 0; }
