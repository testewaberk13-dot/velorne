#include "VelorneBruLife.h"
#include <cmath>

namespace velorne {


const std::vector<std::string>& BruLife::Books()
{
	static const std::vector<std::string> B = {"Chroniques du Zénith", "Traité de l'Aube", "Contes du Crépuscule", "Herbier des Brumes", "Annales de la Lune"};
	return B;
}

std::vector<std::string> BruLife::T(const std::string& K) const
{
	std::vector<std::string> L;
	for (const Json& S : Data.Get("text").Get(K).Items()) L.push_back(S.Str());
	if (L.empty()) L.push_back("…");
	return L;
}

std::string BruLife::Nearest(double Lx, double Lz, std::string* Label) const
{
	std::string Best; double Bd = 1e9;
	for (const Json& It : Data.Get("interact").Items())
	{
		const std::string Id = It.Get("id").Str();
		if (Id == "coffre_edran" && !Bookcase) continue;   // derrière la bibliothèque
		const double D = std::hypot(It.Get("x").ToFloat() - Lx, It.Get("z").ToFloat() - Lz);
		if (D < It.Get("r").ToFloat() + 0.5 && D < Bd) { Bd = D; Best = Id; if (Label) *Label = It.Get("label").Str(); }
	}
	return Best;
}

BruLife::Say BruLife::Act(const std::string& Id, double Hour)
{
	Say S;
	static const char* StoryIds[4] = {"ab_lettre", "ab_berceau", "ab_portrait", "ab_journal"};
	auto StoryCount = [this]() { int N = 0; for (const char* K : StoryIds) N += Story.count(K) ? 1 : 0; return N; };
	if (Id == "chat") { if (!Found.count("chat")) { S.Lines = {"Le chat s'étire, ronronne bruyamment et se frotte contre vos jambes.", "Sur son collier, un petit médaillon : « Mousse ». Il semble décidé à vous suivre un moment."}; S.Discover = "chat"; } else S.Lines = {"Rrrr… rrr…"}; }
	else if (Id == "initiales") { S.Lines = T(Found.count("initiales") ? "initiales_re" : "initiales"); S.Discover = "initiales"; }
	else if (Id == "puits" || Id == "panneau" || Id == "grotte_runes") S.Lines = T(Id);
	else if (Id == "note_edran") { Flags.insert("note"); Flags.insert("hint_bibliotheque"); S.Lines = T("note_edran"); }
	else if (Id == "livres")
	{
		if (Found.count("bibliotheque") || Bookcase) S.Lines = {"La bibliothèque reste écartée. Derrière, la petite pièce d'Édran."};
		else { S.Lines = T("livres_intro"); S.Book = true; S.BookStep = 0; }
	}
	else if (Id == "coffre_edran")
	{
		if (!Items.count("registre")) { Items.insert("registre"); S.Lines = T("coffre_edran"); }
		else S.Lines = {"Le coffre ne contient plus que de la poussière."};
	}
	else if (Id == "grotte_coffre") { if (!Items.count("carte")) { Items.insert("carte"); S.Lines = T("grotte_coffre"); S.Discover = "grotte"; } else S.Lines = T("grotte_vide"); }
	else if (Id == "grenouille")
	{
		const bool Dawn = Hour >= 5.0 && Hour < 7.2;
		if (Items.count("cle_aube")) S.Lines = T("grenouille_vu");
		else if (Dawn) { Items.insert("cle_aube"); S.Lines = T("grenouille_aube"); S.Discover = "grenouille"; }
		else S.Lines = T("grenouille_jour");
	}
	else if (Id == "souche_renard")
	{
		// sous Godot le renard mène à la souche, la nuit ; ici, fouiller la souche de nuit suffit (PROPOSITION, CHOIX 169)
		if (Hour >= 20.0 || Hour < 6.0) Flags.insert("renard");
		if (Items.count("pendentif")) S.Lines = T("souche_vide");
		else if (Flags.count("renard")) { Items.insert("pendentif"); S.Lines = T("souche_renard"); S.Discover = "renard"; }
		else S.Lines = T("souche_jour");
	}
	else if (Id == "ab_lettre" || Id == "ab_berceau" || Id == "ab_portrait" || Id == "ab_journal")
	{
		const int Before = StoryCount(); Story.insert(Id); Flags.insert("hint_maison");
		S.Lines = T(Id);
		if (StoryCount() == 4 && Before < 4) S.Then = "ab_trace_toutes";
	}
	else if (Id == "ab_plancher")
	{
		if (StoryCount() < 4) S.Lines = T("ab_plancher_tot");
		else if (Items.count("lettre_torven")) S.Lines = T("ab_plancher_vide");
		else if (!Items.count("cle_aube")) S.Lines = T("ab_plancher_ferme");
		else { Items.insert("lettre_torven"); S.Lines = T("ab_plancher_ok"); S.Discover = "maison"; }
	}
	return S;
}

BruLife::Say BruLife::Book(int Step, int Choice)
{
	Say S;
	static const char* Q[3] = {"Quel livre enfoncer en premier ?", "Le livre s’enfonce avec un léger déclic. Et ensuite ?", "Un deuxième déclic. Le dernier ?"};
	if (Choice < 0) { S.Lines = {Q[Step < 0 ? 0 : Step % 3]}; S.Choices = Books(); S.Book = true; S.BookStep = Step; return S; }
	if (Step < 0 || Step > 2 || Choice != BookOrder[Step]) { S.Lines = T("livres_ko"); return S; }
	if (Step < 2) { S.Lines = {Q[Step + 1]}; S.Choices = Books(); S.Book = true; S.BookStep = Step + 1; return S; }
	Bookcase = true; S.Lines = T("livres_ok"); S.Discover = "bibliotheque";
	return S;
}

std::string BruLife::Discover(const std::string& Id, double Day)
{
	if (Id.empty() || Found.count(Id)) return "";
	Found[Id] = Day;
	const Json& Sc = Data.Get("secrets").Get(Id);
	const int Lvl = static_cast<int>(Sc.Get("lvl").ToInt());
	const Json& Lv = Data.Get("levels");
	return "Secret découvert — " + Sc.Get("name").Str() + " (niveau " + std::to_string(Lvl) + " : " + (Lv.IsArray() && Lvl < static_cast<int>(Lv.Size()) ? Lv[static_cast<size_t>(Lvl)].Str() : std::string()) + ")";
}

std::vector<std::string> BruLife::CheckEvolution(double Now)
{
	std::vector<std::string> M;
	if (Items.count("lettre_torven") && Repair == 0) { Repair = 1; RepairAt = Now; M.push_back("Torven commence à réparer la maison des Vey."); }
	if (Repair == 1 && Now - RepairAt >= 1.0) { Repair = 2; M.push_back("La maison des Vey est réparée."); }
	if (Found.size() >= 4 && !Fete) { Fete = true; M.push_back("Brumeval prépare une fête : rendez-vous sur la place, le soir venu !"); }
	return M;
}

bool BruLife::InBuilding(double X, double Z, double Margin) const
{
	for (const Json& B : Data.Get("buildings").Items())
	{
		const double R = B.Get("rot").ToFloat(), Dx = X - B.Get("x").ToFloat(), Dz = Z - B.Get("z").ToFloat();
		const double Lx = Dx * std::cos(R) - Dz * std::sin(R), Lz = Dx * std::sin(R) + Dz * std::cos(R);
		if (std::fabs(Lx) <= B.Get("w").ToFloat() / 2.0 + Margin && std::fabs(Lz) <= B.Get("d").ToFloat() / 2.0 + Margin) return true;
	}
	return false;
}

bool BruLife::LockHour(double Hour) const
{
	const double From = Data.Get("day").Get("lock_from").ToFloat(), To = Data.Get("day").Get("lock_to").ToFloat();
	return From > To ? (Hour >= From || Hour < To) : (Hour >= From && Hour < To);
}

std::vector<std::string> BruLife::ClosedDoor(double Lx, double Lz, double Hour, const std::string& InsideId) const
{
	for (const Json& D : Data.Get("doors").Items())
	{
		const Json& O = D.Get("out");
		if (!O.IsObject() || std::hypot(O.Get("x").ToFloat() - Lx, O.Get("z").ToFloat() - Lz) >= 1.3) continue;
		const std::string B = D.Get("b").Str();
		bool OpenAtNight = false;
		for (const Json& N : Data.Get("day").Get("open_at_night").Items()) OpenAtNight = OpenAtNight || N.Str() == B;
		const bool Fake = D.Get("fake").Truthy();
		if (Fake || (!OpenAtNight && LockHour(Hour) && InsideId != B)) return T(Fake ? "porte_fermee" : "porte_nuit");
	}
	return {};
}

std::vector<std::string> BruLife::Journal() const
{
	static const std::map<std::string, std::string> Names = {{"registre", "Registre de Brumeval"}, {"carte", "Fragment de carte"}, {"cle_aube", "Clé de l'aube"}, {"pendentif", "Pendentif d'argent « Pour Ilya »"}, {"lettre_torven", "Lettre scellée « À mon frère Torven »"}};
	static const char* StoryIds[4] = {"ab_lettre", "ab_berceau", "ab_portrait", "ab_journal"};
	const Json& Se = Data.Get("secrets"); const Json& Lv = Data.Get("levels");
	std::vector<std::string> L; int Total = 0, Got = 0;
	for (const auto& KV : Se.Members()) { ++Total; Got += Found.count(KV.first) ? 1 : 0; }
	L.push_back("Journal de Brumeval");
	L.push_back("Secrets : " + std::to_string(Got) + " / " + std::to_string(Total));
	for (int Lvl = 1; Lvl <= 5; ++Lvl)
		for (const auto& KV : Se.Members())
		{
			if (KV.second.Get("lvl").ToInt() != Lvl) continue;
			const std::string Line = Found.count(KV.first) ? "✔ " + KV.second.Get("name").Str() : (Flags.count("hint_" + KV.first) ? "… " + KV.second.Get("hint").Str() : "???");
			L.push_back("Niv. " + std::to_string(Lvl) + " · " + Lv[static_cast<size_t>(Lvl)].Str() + " — " + Line);
		}
	std::string Objs;
	for (const std::string& K : Items) { if (!Objs.empty()) Objs += ", "; auto It = Names.find(K); Objs += It != Names.end() ? It->second : K; }
	L.push_back("Objets : " + (Objs.empty() ? std::string("—") : Objs));
	int Tr = 0; for (const char* K : StoryIds) Tr += Story.count(K) ? 1 : 0;
	if (Tr > 0) L.push_back("Maison abandonnée : " + std::to_string(Tr) + "/4 indices.");
	std::string V;
	if (Repair == 2) V = "La maison des Vey est réparée. "; else if (Repair == 1) V = "Torven répare la maison des Vey. ";
	if (Fete) V += "La fête de Brumeval a lieu chaque soir sur la place.";
	if (!V.empty()) L.push_back(V);
	return L;
}

Json BruLife::ToJson() const
{
	Json J = Json::MakeObject(), F = Json::MakeObject(), I = Json::MakeArray(), Fl = Json::MakeArray(), St = Json::MakeArray();
	for (const auto& KV : Found) F.Set(KV.first, KV.second);
	for (const std::string& S : Items) I.Push(S);
	for (const std::string& S : Flags) Fl.Push(S);
	for (const std::string& S : Story) St.Push(S);
	J.Set("found", F); J.Set("items", I); J.Set("flags", Fl); J.Set("story", St);
	J.Set("repair", Repair); J.Set("repairAt", RepairAt); J.Set("fete", Fete); J.Set("bookcase", Bookcase);
	return J;
}

void BruLife::FromJson(const Json& J)
{
	Found.clear(); Items.clear(); Flags.clear(); Story.clear();
	for (const auto& KV : J.Get("found").Members()) Found[KV.first] = KV.second.ToFloat();
	for (const Json& S : J.Get("items").Items()) Items.insert(S.Str());
	for (const Json& S : J.Get("flags").Items()) Flags.insert(S.Str());
	for (const Json& S : J.Get("story").Items()) Story.insert(S.Str());
	Repair = static_cast<int>(J.Get("repair").ToInt()); RepairAt = J.Get("repairAt").ToFloat(); Fete = J.Get("fete").Truthy(); Bookcase = J.Get("bookcase").Truthy();
}

} // namespace velorne
