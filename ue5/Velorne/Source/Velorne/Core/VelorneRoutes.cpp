#include "VelorneRoutes.h"
#include <algorithm>
#include <cmath>

namespace velorne {

const std::vector<std::string>& Factions::RankNames() { static const std::vector<std::string> R = {"Inconnu", "Connu", "Reconnu", "Apprécié", "Respecté", "Éminent", "Légendaire"}; return R; }
const std::vector<int>& Factions::RankAt() { static const std::vector<int> R = {0, 100, 300, 700, 1500, 3000, 6000}; return R; }
const std::vector<Factions::Def>& Factions::List() {
	static const std::vector<Def> L = {
		{"garde", "Garde des Routes", "Protège les routes et les voyageurs. Réputation : chasser les monstres, aider les villages."},
		{"artisans", "Cercle des Artisans", "Forgerons, alchimistes et fabricants. Réputation : fabriquer et améliorer. Effet : réduction chez les marchands."},
		{"cartographes", "Cartographes de l'Aube", "Explorateurs qui dressent la carte de Vélorne. Réputation : explorer. Effet : voyage rapide moins cher."},
		{"vivant", "Gardiens du Vivant", "Veillent sur les marais et les créatures. Réputation : libérer les marais."},
		{"navigateurs", "Ligue des Navigateurs", "Maîtres des mers et des côtes (régions maritimes à venir)."},
		{"archives", "Veilleurs des Archives", "Gardiens du savoir ancien. Réputation : remplir le codex."},
		{"cendre", "Ordre de la Cendre", "Ordre forgé au cœur du volcan. Réputation : briser le sceau du cratère."},
		{"pacte", "Pacte des Peuples Libres", "Alliance des peuples du désert et des cimes. Réputation : briser les sceaux du désert et des Pics."},
		{"voile", "Veilleurs du Voile", "Surveillent la frontière entre le monde et Nyx. Réputation : affronter Malvorak."}};
	return L;
}
int Factions::Rank(const std::string& f) const {
	auto it = Rep.find(f); const int v = it == Rep.end() ? 0 : it->second; int r = 0;
	for (size_t i = 0; i < RankAt().size(); ++i) if (v >= RankAt()[i]) r = static_cast<int>(i);
	return r;
}
std::string Factions::Gain(const std::string& f, int n) {
	const bool known = Rep.count(f) > 0; const int before = known ? Rank(f) : -1;
	Rep[f] += n;
	std::string name = f; for (const auto& d : List()) if (d.Id == f) name = d.Name;
	if (!known) return "Faction découverte : " + name;
	if (Rank(f) > before) return name + " : rang « " + RankNames()[Rank(f)] + " »";
	return "";
}

const std::vector<CriminalFaction>& CriminalList() {
	static const std::vector<CriminalFaction> L = {
		{"chene_rouge", "Frères du Chêne Rouge", "grande_route_royale", {}, "tronc", "brigand", 3, false,
		 "Un tronc couché barre la route. Des branches fraîchement coupées… c'est un piège.", "Embuscade ! Les Frères du Chêne Rouge surgissent des fourrés."},
		{"crochet_rouge", "Guilde du Crochet Rouge", "", {"desert"}, "campement", "pillard", 4, false,
		 "Un campement abandonné, un feu encore chaud… personne en vue.", "Embuscade ! La Guilde du Crochet Rouge sort des tentes."},
		{"scorie_noir", "Bande du Scorie Noir", "", {"monts"}, "eboulement", "orc_forge", 3, false,
		 "Des cailloux roulent de la paroi. Des barils miniers sont empilés au bord du chemin.", "Éboulement ! La Bande du Scorie Noir attaque."},
		{"ecume", "Maraudeurs de l'Écume", "", {"cote"}, "fanal", "corsaire", 3, true,
		 "Un fanal brille hors du chemin, là où il n'y a pas de port.", "Faux fanal ! Les Maraudeurs de l'Écume t'encerclent."},
		{"banquise", "Coupeurs de Banquise", "", {"neige", "fjord"}, "blizzard", "pillard_fjord", 3, false,
		 "Le blizzard se lève. Des silhouettes blanches bougent entre les rafales.", "Les Coupeurs de Banquise jaillissent de la neige !"}};
	return L;
}
std::vector<std::string> CriminalsAt(const std::string& region, const std::vector<std::string>& routes, bool night) {
	std::vector<std::string> out;
	for (const auto& f : CriminalList()) {
		if (f.NightOnly && !night) continue;
		const bool onRoute = !f.Route.empty() && std::find(routes.begin(), routes.end(), f.Route) != routes.end();
		const bool inRegion = std::find(f.Regions.begin(), f.Regions.end(), region) != f.Regions.end();
		if (onRoute || inRegion) out.push_back(f.Id);
	}
	return out;
}

const std::vector<Bounty>& BountyList() {
	static const std::vector<Bounty> L = {
		{"Q-CRIM-01", "chene_rouge", "Aldous, le Sergent Déchu", "rel_egide_sergent", "La Souche Rouge", "marais",
		 "Recherché : Aldous, dit le Sergent Déchu. Chef des Frères du Chêne Rouge, qui couchent des troncs sur la Grande Route Royale.", 12, 600, {46, 108}},
		{"Q-CRIM-02", "crochet_rouge", "Rashid au Crochet", "rel_cimeterre_crochet", "Le campement des dunes", "desert",
		 "Recherché : Rashid au Crochet. La Guilde du Crochet Rouge attire les caravanes dans de faux campements du Désert d'Arkhan.", 22, 1200, {132, 46}},
		{"Q-CRIM-03", "scorie_noir", "Garrik Bras-d'Enclume", "rel_broyeroche", "Le fond de la mine des Monts de Fer", "monts",
		 "Recherché : Garrik Bras-d'Enclume. La Bande du Scorie Noir provoque des éboulements sur les routes des Monts de Fer.", 34, 2200, {240, 262}},
		{"Q-CRIM-04", "ecume", "Capitaine Morue-Noire", "rel_harpon_abysses", "Le Fanal Mort", "cote",
		 "Recherché : le Capitaine Morue-Noire. Les Maraudeurs de l'Écume allument de faux fanaux sur la Côte des Épaves.", 30, 1800, {18, 196}},
		{"Q-CRIM-05", "banquise", "Hrolf Coupe-Givre", "rel_pelisse_haldor", "La crevasse des Coupeurs", "fjord",
		 "Recherché : Hrolf Coupe-Givre. Les Coupeurs de Banquise attaquent sous le blizzard, des Pics de Givrenuit au Fjord des Baleines.", 44, 3000, {222, 330}}};
	return L;
}

RoadEvent RoadEvents::Step(double dt, IRandom& rng, bool safe, bool calm, const std::vector<std::string>& criminalsHere) {
	if (Timer < 0) Timer = First;
	if (Busy) return {};
	Timer -= dt;
	if (Timer > 0) return {};
	if (safe || !calm) { Timer = 5; return {}; }   // on attend de quitter le village ou que le calme revienne
	if (rng.Next01() > Chance) { Done(rng); return {}; }
	Busy = true;
	RoadEvent e;
	if (!criminalsHere.empty() && rng.Next01() < AmbushShare) {
		e.Kind = RoadEvent::K::Ambush;
		e.Faction = criminalsHere[static_cast<size_t>(rng.Next01() * criminalsHere.size()) % criminalsHere.size()];
	} else e.Kind = rng.Next01() < TravelerShare ? RoadEvent::K::Traveler : RoadEvent::K::Caravan;
	return e;
}

const Bounty* Bounties::Find(const std::string& id) { for (const auto& b : BountyList()) if (b.Id == id) return &b; return nullptr; }
std::string Bounties::ForFaction(const std::string& faction) const { for (const auto& b : BountyList()) if (b.Faction == faction) return b.Id; return ""; }
bool Bounties::Accept(const std::string& id) {
	auto it = S.find(id); if (it == S.end() || it->second.State != "affiche") return false;
	it->second.State = "acceptee"; return true;
}
std::string DirectionWord(Vec2 d) {
	static const char* D[] = {"est", "sud-est", "sud", "sud-ouest", "ouest", "nord-ouest", "nord", "nord-est"};
	double a = std::atan2(d.Y, d.X); if (a < 0) a += 6.283185307179586;
	return D[static_cast<int>(std::lround(a / (6.283185307179586 / 8))) % 8];
}
std::string Bounties::AmbushCleared(const std::string& faction, Vec2 hero) {
	const std::string id = ForFaction(faction);
	if (id.empty() || S[id].State != "acceptee") return "";
	St& s = S[id]; const Bounty* b = Find(id);
	if (++s.Clues >= CluesNeeded) {
		s.State = "repaire";
		return "Un bandit avoue : " + b->Chief + " se cache à « " + b->Lair + " », vers l'" + DirectionWord(b->At - hero) + ".";
	}
	return "Indice sur " + b->Chief + " (" + std::to_string(s.Clues) + "/" + std::to_string(CluesNeeded) + ")";
}
std::string Bounties::LairNear(Vec2 hero) {
	for (const auto& b : BountyList()) {
		St& s = S[b.Id];
		if (!LairInMine(b.Id) && s.State == "repaire" && !s.ChiefOut && (b.At - hero).Length() <= LairRadius) { s.ChiefOut = true; return b.Id; }
	}
	return "";
}
bool Bounties::ChiefDue(const std::string& id) { auto it = S.find(id); if (it == S.end() || it->second.State != "repaire" || it->second.ChiefOut) return false; it->second.ChiefOut = true; return true; }
void Bounties::ChiefLeft(const std::string& id) { auto it = S.find(id); if (it != S.end() && it->second.State == "repaire") it->second.ChiefOut = false; }
void Bounties::ChiefDown(const std::string& id) { auto it = S.find(id); if (it != S.end() && it->second.State == "repaire") { it->second.State = "chef_vaincu"; it->second.ChiefOut = false; } }
bool Bounties::Claim(const std::string& id, int& gold, std::string& relic) {
	auto it = S.find(id); if (it == S.end() || it->second.State != "chef_vaincu") return false;
	const Bounty* b = Find(id); it->second.State = "terminee"; ++BlackCoins;
	gold = b->Gold; relic = b->Relic; return true;
}
Json Bounties::ToJson() const {
	Json j = Json::MakeObject(); Json st = Json::MakeObject();
	for (const auto& kv : S) { Json o = Json::MakeObject(); o.Set("etat", kv.second.State); o.Set("indices", kv.second.Clues); st.Set(kv.first, o); }
	j.Set("primes", st); j.Set("ecus_noirs", BlackCoins);
	return j;
}
void Bounties::FromJson(const Json& j) {
	for (const auto& kv : j.Get("primes").Members()) { St& s = S[kv.first]; s.State = kv.second.Get("etat").Str(); s.Clues = static_cast<int>(kv.second.Get("indices").ToInt()); s.ChiefOut = false; }
	BlackCoins = static_cast<int>(j.Get("ecus_noirs").ToInt());
}

} // namespace velorne
