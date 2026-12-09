#include "VelorneMine.h"
#include <algorithm>
#include <cmath>

namespace velorne {

const std::vector<MineDef>& MineDefs()
{
	static const std::vector<MineDef> T = {
		{"mines", "Mines de Mithral", "Bourg des mineurs", "cristaux_relais", "Chef Taupe-Fer", "hid_pioche_eclat", "golem_mithral", "resonance", {"mithril", "gemme"}},
		{"monts", "Mine des Monts de Fer", "Bastion de Fer", "rails", "Garrik Bras-d'Enclume", "", "orc_forge", "barils", {"fer", "acier"}},
		{"lave", "Cavernes de Lave", "Forge d'Ulrik", "refroidir_lave", "", "hid_dague_sceaux", "salamandre", "chaleur", {"obsidienne", "minerai_feu"}},
	};
	return T;
}

const MineDef* FindMine(const std::string& Id)
{
	for (const MineDef& M : MineDefs()) if (M.Id == Id) return &M;
	return nullptr;
}

void MineLevel::Link(int A, int B, const std::string& Kind)
{
	Links.push_back({A, B, Kind}); Rooms[static_cast<size_t>(A)].Links.push_back(B);
	if (Kind != "raccourci") Rooms[static_cast<size_t>(B)].Links.push_back(A);
}

bool MineLevel::HasLink(int A, int B) const
{
	const auto& L = Rooms[static_cast<size_t>(A)].Links;
	return std::find(L.begin(), L.end(), B) != L.end();
}

void MineLevel::Build(const std::string& MineId, double SurfaceX, double SurfaceZ)
{
	Id = MineId; Origin = {SurfaceX, Depth, SurfaceZ};
	Rooms.clear(); Links.clear(); Nodes.clear(); Cracked.clear(); Props.clear(); Lamps.clear();
	for (int L = 0; L < Levels; ++L) for (int R = 0; R < Rows; ++R) for (int C = 0; C < Cols; ++C) { MineRoom Rm; Rm.C = C; Rm.R = R; Rm.L = L; Rm.Center = RoomCenter(C, R, L); Rooms.push_back(Rm); }
	// couloirs : grille complète sur chaque niveau
	for (int L = 0; L < Levels; ++L) for (int R = 0; R < Rows; ++R) for (int C = 0; C < Cols; ++C)
	{
		if (C + 1 < Cols) Link(Index(C, R, L), Index(C + 1, R, L), "couloir");
		if (R + 1 < Rows) Link(Index(C, R, L), Index(C, R + 1, L), "couloir");
	}
	// changements de niveau et raccourci du fond vers l'entrée
	Link(Index(3, 0, 0), Index(3, 0, 1), "ascenseur"); Link(Index(0, 2, 0), Index(0, 2, 1), "echelle");
	Link(Index(3, 2, 1), Index(3, 2, 2), "puits"); Link(Index(0, 0, 1), Index(0, 0, 2), "echelle");
	Link(Index(3, 2, 2), Index(0, 0, 0), "raccourci");
	// gabarits
	static const char* Pool[8] = {"galerie", "carrefour", "minage", "mecanisme", "inondee", "galerie", "carrefour", "minage"};
	int I = 0;
	for (MineRoom& Rm : Rooms) { Rm.Tpl = Pool[(I + Rm.L * 3) % 8]; ++I; }
	Rooms[static_cast<size_t>(Index(0, 0, 0))].Tpl = "refuge";
	Rooms[static_cast<size_t>(Index(3, 2, 2))].Tpl = "alpha";
	Rooms[static_cast<size_t>(Index(1, 2, 1))].Tpl = "secrete";
	const int Shafts[7] = {Index(3, 0, 0), Index(3, 0, 1), Index(0, 2, 0), Index(0, 2, 1), Index(3, 2, 1), Index(0, 0, 1), Index(0, 0, 2)};
	for (int K : Shafts) { std::string& T = Rooms[static_cast<size_t>(K)].Tpl; if (T != "refuge" && T != "alpha" && T != "secrete") T = "puits"; }
	for (size_t A = 0; A < Rooms.size(); ++A)
		for (int B : Rooms[A].Links)
		{
			const std::string& Tb = Rooms[static_cast<size_t>(B)].Tpl;
			if (Tb == Rooms[A].Tpl && Tb != "refuge" && Tb != "alpha" && Tb != "secrete" && Tb != "puits")
				Rooms[static_cast<size_t>(B)].Tpl = Rooms[A].Tpl != "galerie" ? "galerie" : "carrefour";
		}
	// obscurité par gabarit
	for (MineRoom& Rm : Rooms)
	{
		const std::string& T = Rm.Tpl;
		Rm.Dark = T == "refuge" ? 0 : (T == "galerie" || T == "carrefour") ? 1 : (T == "inondee" || T == "secrete") ? 3 : 2;
	}
	// systèmes
	const MineDef* M = FindMine(MineId);
	for (size_t K = 0; K < Rooms.size(); ++K)
	{
		const MineRoom& Rm = Rooms[K];
		if (Rm.Tpl == "carrefour" || Rm.Tpl == "refuge" || Rm.Tpl == "galerie")
			Lamps.push_back({"Lampe_" + std::to_string(Rm.C) + "_" + std::to_string(Rm.R) + "_" + std::to_string(Rm.L), {Rm.Center.X + 3.5, Rm.Center.Y + 2.5, Rm.Center.Z + 3.5}, Rm.Tpl == "refuge", static_cast<int>(K)});
	}
	{ const V3 A = At(1, 2, 1).Center, B = At(1, 1, 1).Center; Cracked.push_back({"paroi_secrete", {(A.X + B.X) * 0.5, (A.Y + B.Y) * 0.5 + 2.0, (A.Z + B.Z) * 0.5}, false}); }
	for (const MineRoom& Rm : Rooms)
		if (Rm.Tpl == "minage")
			for (int N = 0; N < 2; ++N)
			{
				MiningNode Mn; Mn.Id = MineId + "_filon_" + std::to_string(Rm.C) + "_" + std::to_string(Rm.R) + "_" + std::to_string(Rm.L) + "_" + std::to_string(N);
				Mn.ToolLevel = 1 + Rm.L; Mn.HitsToMine = 3; Mn.RespawnDays = 3; if (M && !M->Res.empty()) Mn.Drops = {M->Res[static_cast<size_t>(N) % M->Res.size()]};
				Mn.At = {Rm.Center.X - 3 + N * 6, Rm.Center.Y + 0.5, Rm.Center.Z - 3.5}; Nodes.push_back(Mn);
			}
	for (const MineRoom& Rm : Rooms)
		if (Rm.Tpl == "galerie" && Rm.L >= 1)
			Props.push_back({"Etai_" + std::to_string(Rm.C) + "_" + std::to_string(Rm.R) + "_" + std::to_string(Rm.L), {Rm.Center.X, Rm.Center.Y + 1.8, Rm.Center.Z}, false, false});
	ElevY = At(3, 0, 0).Center.Y - 0.2; ElevDir = 1.0;
}

int MineLevel::ReachableFromEntry() const
{
	std::vector<char> Seen(Rooms.size(), 0); std::vector<int> Q{0}; Seen[0] = 1; int N = 1;
	while (!Q.empty()) { const int C = Q.back(); Q.pop_back(); for (int B : Rooms[static_cast<size_t>(C)].Links) if (!Seen[static_cast<size_t>(B)]) { Seen[static_cast<size_t>(B)] = 1; ++N; Q.push_back(B); } }
	return N;
}

int MineLevel::PathsEntryToBottom() const
{
	int N = 0;
	for (const MineLink& L : Links) if ((L.Kind == "ascenseur" || L.Kind == "echelle") && Rooms[static_cast<size_t>(L.A)].L == 0) ++N;
	return N;
}

MineLevel::Result MineLevel::StartRockfall(const V3& P)
{
	Fall.Active = true; Fall.At = P; Fall.T = 2.5;
	return {true, {"Des craquements au-dessus de toi… de la poussière tombe !"}, ""};
}

MineLevel::Result MineLevel::BreakWall(const std::string& WallId, const std::string& Tool)
{
	for (MineCracked& C : Cracked)
	{
		if (C.Id != WallId || C.Broken) continue;
		if (Tool != "masse" && Tool != "explosif" && Tool != "competence" && Tool != "brise_paroi")
			return {false, {"La paroi est fissurée : une masse ou un explosif en viendrait à bout."}, ""};
		C.Broken = true;
		const MineDef* M = FindMine(Id);
		return {true, {"La paroi s'effondre : une salle secrète !"}, M ? M->Hidden : ""};
	}
	return {};
}

bool MineLevel::RepairProp(const std::string& PropId)
{
	for (MineProp& P : Props) if (P.Id == PropId && P.Broken) { P.Broken = false; P.Repaired = true; return true; }
	return false;
}

bool MineLevel::LightLamp(const std::string& LampId)
{
	for (MineLamp& L : Lamps) if (L.Id == LampId && !L.Lit) { L.Lit = true; return true; }
	return false;
}

int MineLevel::DarknessAt(int RoomIndex) const
{
	int D = Rooms[static_cast<size_t>(RoomIndex)].Dark;
	if (AssistVision) return std::min(D, 1);
	for (const MineLamp& L : Lamps) if (L.Lit && L.Room == RoomIndex) D -= 2;
	if (Torch > 0.0 || Oil > 0.0) D -= 1;
	return std::clamp(D, 0, 3);
}

MineLevel::Result MineLevel::Lever(int I)
{
	Result R; R.Ok = true;
	LeverSeq.push_back(I);
	if (LeverSeq.size() == 3)
	{
		if (LeverSeq == LeverOrder)
		{
			R.Messages.push_back("Un mécanisme gronde : un passage s'ouvre.");
			const MineDef* M = FindMine(Id); if (M && M->Hidden == "hid_dague_sceaux") R.OpenAccess = M->Hidden;
		}
		else R.Messages.push_back("Les leviers remontent d'un coup.");
		LeverSeq.clear();
	}
	return R;
}

double MineLevel::Step(double Dt, bool InMine, double HeroDistToFall)
{
	if (InMine) { if (Torch > 0.0) Torch = std::max(0.0, Torch - Dt); else if (Oil > 0.0) Oil = std::max(0.0, Oil - Dt * 0.5); }
	const double Top = At(3, 0, 0).Center.Y - 0.2, Bot = At(3, 0, 1).Center.Y - 0.2;
	double Y = ElevY + ElevDir * 2.0 * Dt;
	if (Y > Top) { Y = Top; ElevDir = -1.0; }
	if (Y < Bot) { Y = Bot; ElevDir = 1.0; }
	ElevY = Y;
	double Dmg = 0.0;
	if (Fall.Active) { Fall.T -= Dt; if (Fall.T <= 0.0) { if (HeroDistToFall < 2.0) Dmg = 25.0; Fall.Active = false; } }
	return Dmg;
}

Json MineLevel::ToJson() const
{
	Json J = Json::MakeObject(), Cw = Json::MakeObject(), Pr = Json::MakeObject(), Lp = Json::MakeObject(), Mn = Json::MakeObject();
	for (const auto& C : Cracked) Cw.Set(C.Id, C.Broken);
	for (const auto& P : Props) Pr.Set(P.Id, P.Repaired);
	for (const auto& L : Lamps) Lp.Set(L.Id, L.Lit);
	for (const auto& N : Nodes) if (N.Depleted) Mn.Set(N.Id, N.DepletedDay);
	J.Set("cracked", Cw); J.Set("props", Pr); J.Set("lamps", Lp); J.Set("nodes", Mn); J.Set("oil", Oil); J.Set("rails", RailsOn);
	return J;
}

void MineLevel::FromJson(const Json& J)
{
	for (const auto& KV : J.Get("cracked").Members()) for (auto& C : Cracked) if (C.Id == KV.first && KV.second.Truthy()) C.Broken = true;
	for (const auto& KV : J.Get("props").Members()) for (auto& P : Props) if (P.Id == KV.first && KV.second.Truthy()) { P.Repaired = true; P.Broken = false; }
	for (const auto& KV : J.Get("lamps").Members()) for (auto& L : Lamps) if (L.Id == KV.first) L.Lit = KV.second.Truthy();
	for (const auto& KV : J.Get("nodes").Members()) for (auto& N : Nodes) if (N.Id == KV.first) { N.Depleted = true; N.DepletedDay = static_cast<int>(KV.second.ToInt()); }
	Oil = J.Has("oil") ? J.Get("oil").ToFloat() : 100.0; RailsOn = J.Get("rails").Truthy();
}

} // namespace velorne
