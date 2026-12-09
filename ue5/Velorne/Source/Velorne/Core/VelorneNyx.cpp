#include "VelorneNyx.h"
#include <algorithm>

namespace velorne {

namespace {
std::string NyxStr(const Json& J) { return J.IsString() ? J.AsString() : std::string(); }
}

bool NyxSystem::LoadJson(const Json& J, std::string* Error) {
	if (!J.IsObject()) { if (Error) *Error = "magie_nyx.json : objet attendu"; return false; }
	for (const auto& KV : J.Get("couts").Members()) if (KV.second.IsNumber() && KV.second.AsNumber() > 0) Costs[KV.first] = static_cast<int>(KV.second.AsNumber());
	for (const auto& KV : J.Get("rarete_garantie").Members()) if (KV.second.IsNumber()) Guaranteed[KV.first] = static_cast<int>(KV.second.AsNumber());
	if (J.Get("poids_disponibilite").IsObject()) {
		AvailabilityWeight.clear();
		for (const auto& KV : J.Get("poids_disponibilite").Members()) if (KV.second.IsNumber()) AvailabilityWeight[KV.first] = std::max(1.0, KV.second.AsNumber());   // jamais nul
	}
	if (J.Get("disponibilite_par_defaut").IsString()) DefaultAvailability = J.Get("disponibilite_par_defaut").AsString();
	Availability.clear(); Excluded.clear();
	for (const auto& KV : J.Get("disponibilite").Members()) if (KV.second.IsString()) Availability[KV.first] = KV.second.AsString();
	for (const Json& E : J.Get("exclues").Items()) if (E.IsString()) Excluded.insert(E.AsString());
	if (!AvailabilityWeight.count(DefaultAvailability)) { if (Error) *Error = "magie_nyx.json : disponibilité par défaut inconnue"; return false; }
	for (const auto& KV : Costs) if (!Guaranteed.count(KV.first)) { if (Error) *Error = "magie_nyx.json : rareté garantie manquante pour " + KV.first; return false; }
	return true;
}

std::string NyxSystem::KindName(const std::string& Kind) { return Kind == "legendaire" ? "Spin Légendaire" : (Kind == "epique" ? "Spin Épique" : Kind); }

std::string NyxSystem::Behavior(bool HasCurrent, int CurrentTier, int NewTier) {
	if (!HasCurrent) return "attribution";
	return NewTier > CurrentTier ? "automatique" : "confirmation";
}

std::vector<NyxCandidate> NyxSystem::Candidates(const std::string& Kind, const std::string& Current) const {
	std::vector<NyxCandidate> Out;
	auto G = Guaranteed.find(Kind);
	if (G == Guaranteed.end()) return Out;
	double Total = 0;
	for (const auto& KV : FamilyTier) {   // std::map : ordre stable, identique à l'affichage
		if (KV.second != G->second || KV.first == Current || Excluded.count(KV.first)) continue;
		NyxCandidate C; C.Family = KV.first; C.Tier = KV.second;
		auto A = Availability.find(KV.first);
		C.Availability = (A != Availability.end() && AvailabilityWeight.count(A->second)) ? A->second : DefaultAvailability;
		C.Weight = AvailabilityWeight.at(C.Availability);
		Total += C.Weight;
		Out.push_back(C);
	}
	for (auto& C : Out) C.Chance = Total > 0 ? C.Weight / Total * 100.0 : 0.0;
	return Out;
}

std::string NyxSystem::CanDraw(const std::string& Kind, const std::string& Current) const {
	if (HasPending) return "Un résultat attend ta décision";
	auto C = Costs.find(Kind);
	if (C == Costs.end()) return "Tirage inconnu";
	if (Stones < C->second) return "Pas assez de Pierres de Nyx";
	if (Candidates(Kind, Current).empty()) return "Aucune magie admissible";
	return "";
}

bool NyxSystem::Draw(const std::string& Kind, const std::string& Current, int CurrentTier, IRandom& Rng, NyxDraw& Out, std::string* Why) {
	const std::string R = CanDraw(Kind, Current);
	if (!R.empty()) { if (Why) *Why = R; return false; }
	const std::vector<NyxCandidate> Cs = Candidates(Kind, Current);
	double Total = 0; for (const auto& C : Cs) Total += C.Weight;
	double X = Rng.Next01() * Total;
	const NyxCandidate* Pick = &Cs.back();
	for (const auto& C : Cs) { X -= C.Weight; if (X < 0.0) { Pick = &C; break; } }
	Stones -= Costs.at(Kind);   // prélèvement unique, après toutes les vérifications
	Out = NyxDraw(); Out.Kind = Kind; Out.Family = Pick->Family; Out.Tier = Pick->Tier; Out.Cost = Costs.at(Kind);
	Out.Previous = Current; Out.PreviousTier = CurrentTier;
	Out.Behavior = Behavior(!Current.empty(), CurrentTier, Pick->Tier);
	if (Out.Behavior == "confirmation") { HasPending = true; Pending = Out; Log(Out, "en attente"); }
	else Log(Out, Out.Behavior);
	return true;
}

bool NyxSystem::Accept(NyxDraw& Out) {
	if (!HasPending) return false;
	Out = Pending; HasPending = false; Pending = NyxDraw();
	Log(Out, "acceptée");
	return true;
}

void NyxSystem::Refuse() {
	if (!HasPending) return;
	Log(Pending, "refusée");
	HasPending = false; Pending = NyxDraw();
}

void NyxSystem::Log(const NyxDraw& D, const std::string& Decision) {
	History.push_back(D.Kind + ":" + D.Family + ":" + Decision);
	if (History.size() > 30) History.erase(History.begin());
}

Json NyxSystem::Save() const {
	Json J = Json::MakeObject(); J.Set("v", 1); J.Set("pierres", Stones);
	if (HasPending) {
		Json P = Json::MakeObject();
		P.Set("type", Pending.Kind); P.Set("magie", Pending.Family); P.Set("rang", Pending.Tier); P.Set("cout", Pending.Cost);
		P.Set("precedente", Pending.Previous); P.Set("rang_precedent", Pending.PreviousTier);
		J.Set("en_attente", P);
	}
	Json H = Json::MakeArray(); for (const auto& L : History) H.Push(L); J.Set("historique", H);
	return J;
}

void NyxSystem::LoadSave(const Json& J) {
	Stones = 0; HasPending = false; Pending = NyxDraw(); History.clear();
	if (!J.IsObject()) return;
	Stones = std::max(0, static_cast<int>(J.Get("pierres").ToInt()));
	const Json& P = J.Get("en_attente");
	if (P.IsObject() && FamilyTier.count(NyxStr(P.Get("magie")))) {
		HasPending = true;
		Pending.Kind = NyxStr(P.Get("type")); Pending.Family = NyxStr(P.Get("magie")); Pending.Tier = FamilyTier.at(Pending.Family);
		Pending.Cost = static_cast<int>(P.Get("cout").ToInt()); Pending.Previous = NyxStr(P.Get("precedente"));
		Pending.PreviousTier = static_cast<int>(P.Get("rang_precedent").ToInt()); Pending.Behavior = "confirmation";
	}
	for (const Json& L : J.Get("historique").Items()) if (L.IsString()) History.push_back(L.AsString());
}

} // namespace velorne
