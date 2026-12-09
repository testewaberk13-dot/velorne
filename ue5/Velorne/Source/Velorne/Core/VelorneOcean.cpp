#include "VelorneOcean.h"
#include <algorithm>
#include <cmath>

namespace velorne {

const std::vector<OceanSite>& OceanSites()
{
	static const std::vector<OceanSite> T = {
		{"cimetiere_coques", "cote", "cote", "Le Cimetière des Coques", "courant", "coffre_capitaine", "silhouettes d'épaves visibles depuis la surface", "roi_recifs", 22, 200, 25},
		{"fanal_mort", "cote", "cote", "Le Fanal Mort", "piege_maraudeurs", "indice_qcrim04", "un phare penché sous la surface", "", 14, 188, 20},
		{"la_breche", "cote", "abysses", "La Brèche", "courant_fort", "hid_lame_maree", "bulles qui remontent d'une faille", "reine_courants", 30, 206, 45},
		{"jardins_corail", "archipel", "archipel", "Les Jardins de Corail", "", "perles", "eau turquoise et coraux visibles", "", 50, 380, 12},
		{"foret_algues", "archipel", "archipel", "La Forêt d'Algues", "embuscade", "algue_rare", "algues qui affleurent", "", 70, 395, 18},
		{"palais_englouti", "archipel", "archipel", "Le Palais Englouti", "enigme_lumiere", "hid_egide_palais", "reflets de colonnes sous la surface", "sirene_matrone", 60, 400, 35},
		{"dessous_banquise", "fjord", "fjord", "Le Dessous de la Banquise", "froid", "ecaille_glacee", "trous de glace marqués", "mere_glaces", 220, 300, 15},
		{"cimetiere_baleines", "fjord", "fjord", "Le Cimetière des Baleines", "alpha", "os_baleine", "côtes géantes qui dépassent de l'eau", "", 250, 330, 30},
		{"fosse_fjord", "fjord", "abysses", "La Fosse du Fjord", "obscurite", "perle_noire", "eau noire, lueurs bleues la nuit", "grand_kraken", 262, 345, 60},
	};
	return T;
}

const OceanSite* FindOceanSite(const std::string& Id)
{
	for (const OceanSite& S : OceanSites()) if (S.Id == Id) return &S;
	return nullptr;
}

double OceanSurface::Height(double X, double Z, double T) const
{
	struct W { double Dx, Dz, A, K, V; };
	static const W Waves[3] = {{1.0, 0.3, 0.20, 0.55, 1.1}, {-0.4, 1.0, 0.12, 0.9, 1.7}, {0.7, -0.7, 0.07, 1.6, 2.3}};
	double H = 0.0; const double A = Amplitude();
	for (const W& Wv : Waves)
	{
		const double L = std::sqrt(Wv.Dx * Wv.Dx + Wv.Dz * Wv.Dz), Dx = Wv.Dx / L, Dz = Wv.Dz / L;
		H += Wv.A * A * std::sin((Dx * X + Dz * Z) * Wv.K + T * Wv.V);
	}
	return BaseY + H;
}

bool Ocean::MarineSafe(double X, double Z)
{
	static const double S[3][2] = {{236, 320}, {40, 173}, {40, 389}};   // Port-Baleine, Phare de la Vigie, Atoll des Navigateurs
	for (const auto& P : S) if (std::hypot(X - P[0], Z - P[1]) < SafeR) return true;
	return false;
}

double Ocean::SiteEntryX(const std::string& Id) const { auto It = EntryX.find(Id); if (It != EntryX.end()) return It->second; const OceanSite* S = FindOceanSite(Id); return S ? S->EntryX : 0.0; }
double Ocean::SiteEntryZ(const std::string& Id) const { auto It = EntryZ.find(Id); if (It != EntryZ.end()) return It->second; const OceanSite* S = FindOceanSite(Id); return S ? S->EntryZ : 0.0; }

std::string Ocean::NearestSite(double X, double Z, double R) const
{
	for (const OceanSite& S : OceanSites()) if (std::hypot(X - SiteEntryX(S.Id), Z - SiteEntryZ(S.Id)) < R) return S.Id;
	return "";
}

std::vector<std::vector<double>> Ocean::Pockets(const OceanSite& S)
{
	std::vector<std::vector<double>> P;
	for (int i = 0; i < 3; ++i) P.push_back({0.0, S.Depth * 0.5, 50.0 * i});
	P.push_back({25.0, S.Depth * 0.5, 50.0});
	return P;
}

Ocean::Out Ocean::BoatStep(double Dt, double Thrust, double Rudder, const std::function<bool(double, double)>& Reef)
{
	Out O;
	if (!HasBoat) return O;
	const double Speed = std::hypot(BoatVx, BoatVz);
	Heading += Rudder * 0.9 * Dt * std::clamp(Speed / 3.0, 0.3, 1.0);
	const double Fx = std::sin(Heading), Fz = std::cos(Heading);
	const double Vmax = 4.0 + Surf.Wind * 5.0;
	BoatVx += Fx * Thrust * 3.0 * Dt; BoatVz += Fz * Thrust * 3.0 * Dt;
	const double Along = BoatVx * Fx + BoatVz * Fz, K = std::min(1.0, Dt * 1.5);
	BoatVx += (Fx * Along - BoatVx) * K; BoatVz += (Fz * Along - BoatVz) * K;   // quille : glisse latérale amortie
	BoatVx *= (1.0 - 0.15 * Dt); BoatVz *= (1.0 - 0.15 * Dt);
	const double V = std::hypot(BoatVx, BoatVz);
	if (V > Vmax) { BoatVx *= Vmax / V; BoatVz *= Vmax / V; }
	const double Nx = BoatX + BoatVx * Dt, Nz = BoatZ + BoatVz * Dt;
	if (Reef && Reef(Nx, Nz) && !MarineSafe(Nx, Nz)) { BoatVx *= -0.3; BoatVz *= -0.3; BoatHp = std::max(5.0, BoatHp - 10.0); O.Messages.push_back("Le bateau racle un récif !"); }
	else { BoatX = Nx; BoatZ = Nz; }
	return O;
}

bool Ocean::Dive(const std::string& Id)
{
	if (!FindOceanSite(Id)) return false;
	OnBoat = false; Site = Id; Depth = 2.0; NoAir = 0;
	return true;
}

Ocean::Out Ocean::UnderwaterStep(double Dt, double DepthNow, bool Effort, bool InPocket, bool Scaphandre)
{
	Out O;
	if (Site.empty()) return O;
	Depth = std::max(0.0, DepthNow);
	if (InPocket) Air = std::min(AirMax, Air + Dt * 15.0);
	else Air -= Dt * (AssistBreath ? 0.5 : (Effort ? 1.6 : 1.0));
	if (Depth > PressureDepth && !Scaphandre) O.Damage += 1.0 * Dt;
	if (Air <= 0.0)
	{
		Air = 0.0; O.Damage += 4.0 * Dt; NoAir += Dt;
		if (NoAir > 3.0) { O.Messages.push_back("Plus d'air ! Tu es ramené à la surface."); O.ForcedSurface = true; Surface(); }
	}
	else NoAir = 0.0;
	return O;
}

bool Ocean::UseAirItem(int& Charges)
{
	if (Charges <= 0) return false;
	--Charges; Air = std::min(AirMax, Air + 20.0);
	return true;
}

std::string Ocean::MarineEvent(double Dt, bool Night, unsigned& Seed, std::vector<std::string>& Messages)
{
	EventsT -= Dt;
	if (EventsT > 0.0) return "";
	auto Rnd = [&Seed]() { Seed = Seed * 1664525u + 1013904223u; return (Seed >> 8) / 16777216.0; };
	EventsT = 150.0 + Rnd() * 120.0;
	if (!OnBoat || MarineSafe(BoatX, BoatZ)) return "";
	std::vector<std::string> Opts{"tempete", "monstre"};
	if (Night) Opts.push_back("abordage");
	const std::string E = Opts[static_cast<size_t>(Rnd() * Opts.size()) % Opts.size()];
	if (E == "tempete") { Surf.Storm = true; Messages.push_back("Le ciel se ferme : une tempête se lève, les vagues grossissent."); }
	else if (E == "monstre") { Messages.push_back("Une ombre immense passe sous la coque… des tentacules !"); BoatHp = std::max(5.0, BoatHp - 15.0); }
	else Messages.push_back("Un faux fanal brille… Les Maraudeurs de l'Écume abordent !");
	return E;
}

std::string Ocean::TakeReward(const std::string& Id)
{
	const OceanSite* S = FindOceanSite(Id);
	if (!S || Found.count(Id)) return "";
	Found[Id] = true;
	return S->Reward;
}

Json Ocean::ToJson() const
{
	Json J = Json::MakeObject(), F = Json::MakeObject(), B = Json::MakeArray();
	for (const auto& KV : Found) F.Set(KV.first, KV.second);
	B.Push(HasBoat ? BoatX : 0.0); B.Push(HasBoat ? BoatZ : 0.0); B.Push(Heading); B.Push(BoatHp);
	J.Set("found", F); J.Set("boat", B); J.Set("air", Air);
	return J;
}

void Ocean::FromJson(const Json& J)
{
	Found.clear();
	for (const auto& KV : J.Get("found").Members()) Found[KV.first] = KV.second.Truthy();
	const Json& B = J.Get("boat");
	if (B.IsArray() && (B[0].ToFloat() != 0.0 || B[1].ToFloat() != 0.0)) { SpawnBoat(B[0].ToFloat(), B[1].ToFloat()); Heading = B[2].ToFloat(); BoatHp = B[3].ToFloat(); }
	Air = J.Has("air") ? J.Get("air").ToFloat() : AirBase;
	Site.clear(); OnBoat = false;
}

} // namespace velorne
