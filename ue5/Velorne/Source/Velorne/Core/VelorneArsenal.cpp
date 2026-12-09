#include "VelorneArsenal.h"
#include "VelorneHero.h"
#include "VelorneProgression.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace velorne {

static constexpr double ArsPi = 3.14159265358979323846;

namespace {
std::string ArsStr(const Json& J) { return J.IsString() ? J.AsString() : std::string(); }
double ArsWrap(double V) { while (V > ArsPi) V -= 2 * ArsPi; while (V < -ArsPi) V += 2 * ArsPi; return V; }
bool ArsIsContext(const std::string& T) { return T == "D" || T == "P" || T == "V" || T == "B" || T == "G"; }
ArsType ArsTypeOf(const std::string& S) {
	if (S == "lourd") return ArsType::Lourd;
	if (S == "charge") return ArsType::Charge;
	if (S == "course") return ArsType::Course;
	if (S == "esquive") return ArsType::Esquive;
	if (S == "aerien") return ArsType::Aerien;
	if (S == "riposte") return ArsType::Riposte;
	if (S == "degainage") return ArsType::Degainage;
	if (S == "special") return ArsType::Special;
	return ArsType::Leger;
}
std::vector<std::string> ArsSplit(const std::string& S, char C) {
	std::vector<std::string> Out; std::string Cur;
	for (char Ch : S) { if (Ch == C) { Out.push_back(Cur); Cur.clear(); } else Cur += Ch; }
	Out.push_back(Cur);
	return Out;
}
std::string ArsPct(double V) { char B[32]; std::snprintf(B, sizeof B, "%.0f %%", V * 100.0); return B; }
}

const char* ArsAttack::TypeName(ArsType T) {
	switch (T) {
	case ArsType::Leger: return "leger"; case ArsType::Lourd: return "lourd"; case ArsType::Charge: return "charge";
	case ArsType::Course: return "course"; case ArsType::Esquive: return "esquive"; case ArsType::Aerien: return "aerien";
	case ArsType::Riposte: return "riposte"; case ArsType::Degainage: return "degainage"; default: return "special";
	}
}
bool ArsAttack::Has(const std::string& Tag) const { return Tag == TypeName(Type) || std::find(Tags.begin(), Tags.end(), Tag) != Tags.end(); }

const ArsAttack* ArsFamily::Attack(const std::string& Key) const { for (const auto& A : Attacks) if (A.Id == Key) return &A; return nullptr; }
const ArsTechnique* ArsFamily::Technique(const std::string& Key) const { for (const auto& T : Techniques) if (T.Id == Key) return &T; return nullptr; }
const ArsNode* ArsFamily::Node(const std::string& Key) const { for (const auto& N : Nodes) if (N.Id == Key) return &N; return nullptr; }

// ---------------------------------------------------------------- chargement

bool Arsenal::Load(const std::string& Path, std::string* Error) {
	Json J; if (!Json::ParseFile(Path, J, Error)) return false;
	return LoadJson(J, Error);
}

bool Arsenal::LoadJson(const Json& J, std::string* Error) {
	Families.clear(); Order.clear();
	for (const auto& KV : J.Get("couts").Members()) CommonCosts[KV.first] = KV.second.ToFloat();
	if (J.Get("seuils_maitrise").IsArray()) { Thresholds.clear(); for (const Json& V : J.Get("seuils_maitrise").Items()) Thresholds.push_back(V.ToFloat()); }
	RiposteWindow = J.GetOr("fenetre_riposte", RiposteWindow).ToFloat();
	ChainTimeout = J.GetOr("delai_enchainement", ChainTimeout).ToFloat();
	ChargeMin = J.GetOr("charge_min", ChargeMin).ToFloat();
	ChargeFull = J.GetOr("charge_pleine", ChargeFull).ToFloat();
	DrawConcentrated = J.GetOr("degainage_concentre", DrawConcentrated).ToFloat();
	if (J.Get("degainage_parfait").Size() == 2) { DrawPerfectFrom = J.Get("degainage_parfait")[0].ToFloat(); DrawPerfectTo = J.Get("degainage_parfait")[1].ToFloat(); }
	for (const Json& F : J.Get("familles").Items()) {
		ArsFamily Fa;
		Fa.Id = F.Get("style").Str(); Fa.Name = F.Get("nom").Str(); Fa.Identity = F.Get("identite").Str(); Fa.Signature = F.Get("signature").Str();
		Fa.Strengths = F.Get("forces").Str(); Fa.Weaknesses = F.Get("faiblesses").Str(); Fa.Secondary = ArsStr(F.Get("affinite_secondaire"));
		Fa.ForceAffinity = F.Get("affinite_force").ToFloat(); Fa.Length = F.Get("longueur").ToFloat();
		const Json& P = F.Get("parade");
		Fa.Perfect = P.Get("parfaite").ToFloat(); Fa.Normal = P.Get("normale").ToFloat(); Fa.ParryRecovery = P.Get("recuperation").ToFloat();
		Fa.GuardMult = P.Get("garde").ToFloat(); Fa.GuardMove = P.Get("deplacement").ToFloat();
		for (const auto& KV : F.Get("couts").Members()) Fa.Costs[KV.first] = KV.second.ToFloat();
		for (const Json& V : F.Get("rangs").Items()) Fa.Ranks.push_back(V.Str());
		for (const Json& V : F.Get("branches").Items()) Fa.Branches.push_back(V.Str());
		for (const Json& V : F.Get("configurations").Items()) Fa.Configs.push_back(V.Str());
		for (const Json& R : F.Get("attaques").Items()) {
			ArsAttack A;
			A.Id = R.Get("id").Str(); A.Name = R.Get("nom").Str(); A.Type = ArsTypeOf(R.Get("type").Str());
			const std::string Sh = R.Get("forme").Str(); A.Shape = Sh == "ligne" ? ArsShape::Line : (Sh == "cercle" ? ArsShape::Circle : ArsShape::Arc);
			for (const Json& T : R.Get("tags").Items()) A.Tags.push_back(T.Str());
			A.Startup = R.Get("preparation").ToFloat(); A.Active = R.Get("active").ToFloat(); A.Recovery = R.Get("recuperation").ToFloat();
			A.Window = R.Get("fenetre").ToFloat(); A.Mult = R.Get("mult").ToFloat(); A.Reach = R.Get("portee").ToFloat();
			A.HalfArc = R.Get("angle").ToFloat(); A.Width = R.Get("largeur").ToFloat(); A.Knockback = R.Get("recul").ToFloat();
			A.Stun = R.Get("etourdit").ToFloat(); A.Pressure = R.Get("pression").ToFloat(); A.Lunge = R.Get("avance").ToFloat();
			A.Hits = std::max(1, static_cast<int>(R.Get("coups").ToInt())); A.Sens = static_cast<int>(R.Get("sens").ToInt());
			A.Hand = ArsStr(R.Get("main")); A.Config = R.GetOr("config", "*").Str(); A.Stance = R.GetOr("posture", "neutre").Str();
			Fa.Attacks.push_back(A);
		}
		for (const Json& R : F.Get("combos").Items()) {
			ArsCombo C;
			C.Id = R.Get("id").Str(); C.Name = R.Get("nom").Str(); C.Category = R.Get("categorie").Str(); C.Node = ArsStr(R.Get("noeud"));
			C.Config = R.GetOr("config", "*").Str(); C.Rank = static_cast<int>(R.GetOr("rang", 1).ToInt());
			for (const Json& T : R.Get("sequence").Items()) C.Tokens.push_back(T.Str());
			for (const Json& T : R.Get("attaques").Items()) C.Attacks.push_back(T.IsNull() ? std::string() : T.Str());
			Fa.Combos.push_back(C);
		}
		for (const Json& R : F.Get("techniques").Items()) {
			ArsTechnique T;
			T.Id = R.Get("id").Str(); T.Name = R.Get("nom").Str(); T.Text = R.Get("texte").Str();
			T.Attack = R.Get("attaque").IsNull() ? std::string() : R.Get("attaque").Str();
			T.Rank = static_cast<int>(R.Get("rang").ToInt()); T.Cost = R.Get("cout").ToFloat(); T.Cooldown = R.Get("recharge").ToFloat();
			T.Buff = ArsStr(R.Get("buff")); T.BuffTime = R.Get("duree").ToFloat(); T.RiposteOnly = R.Get("riposte").Truthy();
			Fa.Techniques.push_back(T);
		}
		for (const Json& R : F.Get("noeuds").Items()) {
			ArsNode N;
			N.Id = R.Get("id").Str(); N.Name = R.Get("nom").Str(); N.Text = R.Get("texte").Str(); N.Branch = R.Get("branche").Str();
			N.Requires = ArsStr(R.Get("prerequis")); N.Rank = static_cast<int>(R.Get("rang").ToInt()); N.Cost = static_cast<int>(R.Get("cout").ToInt());
			for (const Json& E : R.Get("effets").Items()) N.Effects.push_back(E.Str());
			Fa.Nodes.push_back(N);
		}
		for (const auto& KV : F.Get("boucliers").Members()) {
			ArsShield S; S.Id = KV.first; S.Name = KV.second.Get("nom").Str(); S.BlockTaken = KV.second.Get("bloque").ToFloat();
			S.Stability = KV.second.Get("stabilite").ToFloat(); S.Perfect = KV.second.Get("parfaite").ToFloat();
			S.Normal = KV.second.Get("normale").ToFloat(); S.GuardMove = KV.second.Get("deplacement").ToFloat();
			Fa.Shields[S.Id] = S;
		}
		for (const auto& KV : F.Get("objets_boucliers").Members()) Fa.ShieldItems[KV.first] = KV.second.Str();
		Order.push_back(Fa.Id);
		Families[Fa.Id] = Fa;
	}
	if (Families.size() != 7) { if (Error) *Error = "arsenal.json : 7 familles attendues"; return false; }
	return true;
}

// ---------------------------------------------------------------- équipement, maîtrise, arbres

const ArsFamily* Arsenal::Family() const { auto It = Families.find(Current); return It == Families.end() ? nullptr : &It->second; }

void Arsenal::Equip(const std::string& StyleId) {
	Current = Families.count(StyleId) ? StyleId : std::string();
	Phase = Ph::Idle; Cur = nullptr; bCharging = false; Buffered.clear(); DrawStance = false; EndChain();
	if (Equipped()) {
		ArsMastery& M = Mastery[Current];
		if (M.Technique.empty()) { auto T = Techniques(Current); if (!T.empty()) M.Technique = T.front()->Id; }
	}
}

bool Arsenal::SetShieldItem(const std::string& ItemId) {
	auto It = Families.find("bouclier"); if (It == Families.end()) return false;
	auto C = It->second.ShieldItems.find(ItemId); if (C == It->second.ShieldItems.end()) return false;
	ShieldCategory = C->second; return true;
}

int Arsenal::Rank(const std::string& Fam) const {
	auto It = Mastery.find(Fam); const double Xp = It == Mastery.end() ? 0.0 : It->second.Xp;
	int R = 0; for (double T : Thresholds) if (Xp >= T) ++R;
	return std::clamp(R, 1, 5);
}
double Arsenal::RankProgress(const std::string& Fam) const {
	const int R = Rank(Fam); if (R >= 5 || static_cast<int>(Thresholds.size()) <= R) return 1.0;
	auto It = Mastery.find(Fam); const double Xp = It == Mastery.end() ? 0.0 : It->second.Xp;
	return std::clamp((Xp - Thresholds[R - 1]) / (Thresholds[R] - Thresholds[R - 1]), 0.0, 1.0);
}
std::string Arsenal::RankName(const std::string& Fam) const {
	auto It = Families.find(Fam); if (It == Families.end() || It->second.Ranks.size() < 5) return "";
	return It->second.Ranks[Rank(Fam) - 1];
}
bool Arsenal::Owns(const std::string& Fam, const std::string& Node) const {
	auto It = Mastery.find(Fam); return It != Mastery.end() && It->second.Nodes.count(Node) > 0;
}
int Arsenal::SkillPointsAvailable(const Progression& P) const { return std::max(0, P.SkillPoints + (P.Level - 1) - SkillPointsSpent); }

std::string Arsenal::NodeStatus(const std::string& Fam, const ArsNode& N, const Progression& P) const {
	if (Owns(Fam, N.Id)) return "acquis";
	if (Rank(Fam) < N.Rank) return "maîtrise " + std::to_string(N.Rank) + " requise";
	if (!N.Requires.empty() && !Owns(Fam, N.Requires)) return "nœud précédent requis";
	if (SkillPointsAvailable(P) < N.Cost) return std::to_string(N.Cost) + " point(s) requis";
	return "disponible (" + std::to_string(N.Cost) + " point" + (N.Cost > 1 ? "s" : "") + ")";
}

std::string Arsenal::BuyNode(const std::string& Fam, const std::string& Id, const Progression& P) {
	auto It = Families.find(Fam); if (It == Families.end()) return "arme inconnue";
	const ArsNode* N = It->second.Node(Id); if (!N) return "technique inconnue";
	const std::string S = NodeStatus(Fam, *N, P);
	if (S.rfind("disponible", 0) != 0) return S;
	Mastery[Fam].Nodes.insert(Id); SkillPointsSpent += N->Cost;
	return "";
}

bool Arsenal::ComboAvailable(const ArsFamily& F, const ArsCombo& C) const {
	if (Rank(F.Id) < C.Rank) return false;
	if (!C.Node.empty() && !Owns(F.Id, C.Node)) return false;
	if (C.Config != "*" && F.Id == "katana" && C.Config != (TwoHanded ? "deux_mains" : "une_main")) return false;
	return true;
}

std::vector<const ArsTechnique*> Arsenal::Techniques(const std::string& Fam) const {
	std::vector<const ArsTechnique*> Out;
	auto It = Families.find(Fam); if (It == Families.end()) return Out;
	for (const auto& T : It->second.Techniques) if (Rank(Fam) >= T.Rank) Out.push_back(&T);
	return Out;
}
const ArsTechnique* Arsenal::EquippedTechnique() const {
	const ArsFamily* F = Family(); if (!F) return nullptr;
	auto It = Mastery.find(Current); if (It == Mastery.end()) return nullptr;
	const ArsTechnique* T = F->Technique(It->second.Technique);
	return (T && Rank(Current) >= T->Rank) ? T : nullptr;
}
bool Arsenal::EquipTechnique(const std::string& Id) {
	const ArsFamily* F = Family(); if (!F) return false;
	const ArsTechnique* T = F->Technique(Id); if (!T || Rank(Current) < T->Rank) return false;
	Mastery[Current].Technique = Id; return true;
}

// ---------------------------------------------------------------- effets des nœuds

double Arsenal::NodeSum(const std::string& Kind, const ArsAttack* A) const {
	const ArsFamily* F = Family(); if (!F) return 0.0;
	auto It = Mastery.find(Current); if (It == Mastery.end()) return 0.0;
	double S = 0.0;
	for (const std::string& Id : It->second.Nodes)
		if (const ArsNode* N = F->Node(Id))
			for (const std::string& E : N->Effects) {
				const auto P = ArsSplit(E, ':'); if (P.size() != 3 || P[0] != Kind) continue;
				if (P[1] == "*" || (A && A->Has(P[1])) || (!A && P[1] == "")) S += std::atof(P[2].c_str());
			}
	return S;
}
double Arsenal::NodeValue(const std::string& Kind) const {
	const ArsFamily* F = Family(); if (!F) return 0.0;
	auto It = Mastery.find(Current); if (It == Mastery.end()) return 0.0;
	double S = 0.0;
	for (const std::string& Id : It->second.Nodes)
		if (const ArsNode* N = F->Node(Id))
			for (const std::string& E : N->Effects) { const auto P = ArsSplit(E, ':'); if (P.size() == 2 && P[0] == Kind) S += std::atof(P[1].c_str()); }
	return S;
}
bool Arsenal::NodeFlag(const std::string& Kind) const {
	const ArsFamily* F = Family(); if (!F) return false;
	auto It = Mastery.find(Current); if (It == Mastery.end()) return false;
	for (const std::string& Id : It->second.Nodes) if (const ArsNode* N = F->Node(Id)) for (const std::string& E : N->Effects) if (E == Kind) return true;
	return false;
}

double Arsenal::NodeSumTag(const std::string& Kind, const std::string& Tag) const {
	const ArsFamily* F = Family(); if (!F) return 0.0;
	auto It = Mastery.find(Current); if (It == Mastery.end()) return 0.0;
	double S = 0.0;
	for (const std::string& Id : It->second.Nodes)
		if (const ArsNode* N = F->Node(Id))
			for (const std::string& E : N->Effects) { const auto P = ArsSplit(E, ':'); if (P.size() == 3 && P[0] == Kind && P[1] == Tag) S += std::atof(P[2].c_str()); }
	return S;
}

// ---------------------------------------------------------------- paramètres défensifs

const ArsShield* Arsenal::Shield() const {
	if (!ShieldMode()) return nullptr;
	const ArsFamily* F = Family(); auto It = F->Shields.find(ShieldCategory);
	return It == F->Shields.end() ? nullptr : &It->second;
}
double Arsenal::PerfectWindow() const {
	const ArsFamily* F = Family(); if (!F) return 0.2;
	double W = Shield() ? Shield()->Perfect : F->Perfect;
	W += NodeValue("parade");
	if (Buffs.count("gardien")) W += 0.03;
	return W;
}
double Arsenal::NormalWindow() const {
	const ArsFamily* F = Family(); if (!F) return 0.0;
	return (Shield() ? Shield()->Normal : F->Normal) + NodeValue("parade_normale") + NodeValue("parade");
}
double Arsenal::ParryRecovery() const { const ArsFamily* F = Family(); return F ? F->ParryRecovery : 0.0; }
double Arsenal::GuardMult() const {
	const ArsFamily* F = Family(); if (!F) return 0.3;
	double G = (Shield() ? Shield()->BlockTaken : F->GuardMult) * (1.0 + NodeValue("garde"));
	if (Buffs.count("rempart")) G *= 0.5;
	if (Buffs.count("mur")) G *= 0.5;
	return std::max(0.0, G);
}
double Arsenal::GuardMove() const {
	const ArsFamily* F = Family(); if (!F) return 0.45;
	double M = Shield() ? Shield()->GuardMove : F->GuardMove;
	if (Buffs.count("forteresse")) M *= 1.25;
	if (Buffs.count("mur")) M *= 0.6;
	return M;
}
double Arsenal::ParryCostMult() const { return std::max(0.1, 1.0 + NodeSumTag("cout", "parade")); }
double Arsenal::GuardCostMult() const { return std::max(0.1, 1.0 + NodeSumTag("cout", "garde")); }
double Arsenal::DodgeCostMult() const { return std::max(0.1, 1.0 + NodeSumTag("cout", "esquive")); }
double Arsenal::StabilityMax() const {
	const ArsShield* S = Shield(); if (!S) return 0.0;
	return S->Stability * (1.0 + NodeValue("stabilite")) * (Buffs.count("forteresse") ? 1.25 : 1.0);
}
double Arsenal::StabilityRegenMult() const { return (1.0 + NodeValue("stabilite_regen")) * (Buffs.count("forteresse") ? 2.0 : 1.0); }
double Arsenal::MoveMult() const {
	if (bCharging) return 0.6;
	if (Cur && Phase != Ph::Idle) return Cur->Has("engage") ? 0.15 : 0.45;
	if (DrawStance) return 0.7;
	if (Buffs.count("gardien")) return 0.7;
	return 1.0;
}
double Arsenal::HeroDamageTakenMult() const { return (Cur && Phase != Ph::Idle && Cur->Has("protection")) ? 0.6 : 1.0; }

// ---------------------------------------------------------------- commandes

void Arsenal::Event(ArsEvent::K K, const std::string& Text, const std::string& Id) { ArsEvent E; E.Kind = K; E.Text = Text; E.Id = Id; Events.push_back(E); }
std::vector<ArsEvent> Arsenal::TakeEvents() { std::vector<ArsEvent> E; E.swap(Events); return E; }

void Arsenal::EndChain() {
	History.clear(); if (DrawStance) History.push_back("G");
	Alternations = 0; Momentum = 0; Rafale = 0; LastHand = 0; LastSens = 0; bConnected = false; CurCombo.clear(); ContextT = 0;
}

void Arsenal::PushContext(const std::string& Token, double Time) {
	const bool Chain = Phase != Ph::Idle || ChainT < ChainTimeout;
	if (!Chain) { History.clear(); if (DrawStance && Token != "G") History.push_back("G"); }
	History.push_back(Token);
	if (History.size() > 8) History.erase(History.begin());
	ContextT = Time; ChainT = 0;
}

double Arsenal::Cost(const ArsAttack& A) const {
	const ArsFamily* F = Family();
	auto Get = [&](const std::string& K) {
		if (F) { auto It = F->Costs.find(K); if (It != F->Costs.end()) return It->second; }
		auto It = CommonCosts.find(K); return It == CommonCosts.end() ? 6.0 : It->second;
	};
	switch (A.Type) {
	case ArsType::Lourd: return Get("lourd");
	case ArsType::Charge: return Get("charge");
	case ArsType::Degainage: return A.Mult >= 1.5 ? Get("lourd") : Get("leger");
	default: return Get("leger");
	}
}

const ArsAttack* Arsenal::Fallback(const ArsFamily& F, const std::string& Token) const {
	const std::string Ctx = (!History.empty() && ArsIsContext(History.back())) ? History.back() : std::string();
	const std::string Cfg = TwoHanded ? "deux_mains" : "une_main";
	auto First = [&](ArsType T, int Nth, bool Stance) -> const ArsAttack* {
		int K = 0; const ArsAttack* Last = nullptr;
		for (const auto& A : F.Attacks) {
			if (A.Type != T || (A.Config != "*" && A.Config != Cfg)) continue;
			if (Stance != (A.Stance == "degainage")) continue;
			Last = &A; if (K++ == Nth) return &A;
		}
		return Last;
	};
	if (DrawStance) {
		if (Token == "L") return First(ArsType::Degainage, 0, true);
		if (Token == "C") return First(ArsType::Charge, 0, true);
	}
	if ((Ctx == "P" || Ctx == "V" || Ctx == "B") && (Token == "L" || Token == "H")) return First(ArsType::Riposte, Token == "L" ? 0 : 1, false);
	if (Ctx == "D" && (Token == "L" || Token == "H")) return First(ArsType::Esquive, Token == "L" ? 0 : 1, false);
	if (Token == "L") return First(ArsType::Leger, 0, false);
	if (Token == "H") return First(ArsType::Lourd, 0, false);
	if (Token == "C") return First(ArsType::Charge, 0, false);
	if (Token == "R") return First(ArsType::Course, 0, false);
	if (Token == "A") return First(ArsType::Aerien, 0, false);
	if (Token == "J") return First(ArsType::Aerien, 99, false);
	return nullptr;
}

const ArsAttack* Arsenal::Resolve(const ArsFamily& F, const std::string& Token, bool& ComboEnd, std::string& ComboName, std::vector<std::string>& NewHistory) const {
	std::vector<std::vector<std::string>> Tries;
	{ auto S = History; S.push_back(Token); Tries.push_back(S); }
	if (!History.empty() && ArsIsContext(History.back())) Tries.push_back({History.back(), Token});
	if (DrawStance) Tries.push_back({"G", Token});
	const bool AfterContext = !History.empty() && ArsIsContext(History.back());
	if (!AfterContext) Tries.push_back({Token});
	for (const auto& Seq : Tries) {
		if (Seq.size() > 8) continue;
		for (const auto& C : F.Combos) {
			if (C.Tokens.size() < Seq.size() || !ComboAvailable(F, C)) continue;
			if (!std::equal(Seq.begin(), Seq.end(), C.Tokens.begin())) continue;
			const std::string& Id = C.Attacks[Seq.size() - 1];
			if (Id.empty()) continue;
			const ArsAttack* A = F.Attack(Id); if (!A) continue;
			// un combo peut se terminer là où un autre continue (même attaque) : le combo terminé l'emporte pour l'annonce
			ComboEnd = false; ComboName.clear();
			for (const auto& E : F.Combos)
				if (E.Tokens.size() == Seq.size() && Seq.size() > 1 && ComboAvailable(F, E) && std::equal(Seq.begin(), Seq.end(), E.Tokens.begin()) && E.Attacks.back() == Id) { ComboEnd = true; ComboName = E.Name; break; }
			NewHistory = Seq;
			return A;
		}
	}
	ComboEnd = false; ComboName.clear();
	if (AfterContext) { NewHistory = {History.back(), Token}; if (const ArsAttack* A = Fallback(F, Token)) return A; }
	NewHistory = {Token};
	// sans contexte reconnu : premier coup du combo fondamental, sinon attaque par type
	for (const auto& C : F.Combos) if (ComboAvailable(F, C) && C.Tokens[0] == Token && !C.Attacks[0].empty()) return F.Attack(C.Attacks[0]);
	return Fallback(F, Token);
}

std::string Arsenal::Light(HeroState& H, const ArsContext& C) {
	if (!Equipped()) return "pas de dossier pour cette arme";
	const bool Chain = Phase != Ph::Idle || ChainT < ChainTimeout;
	bool OnlyContext = true; for (const auto& T : History) if (!ArsIsContext(T)) OnlyContext = false;
	std::string Tok = C.Airborne ? "A" : ((C.Sprinting && (!Chain || OnlyContext)) ? "R" : "L");
	return Press(Tok, H, C, 0.0);
}

void Arsenal::HeavyDown(const ArsContext& C) {
	if (!Equipped()) return;
	bCharging = true; ChargeT = 0.0;
	if (C.Airborne) ChargeT = -1.0;   // en l'air : frappe aérienne lourde au relâchement
}

std::string Arsenal::HeavyUp(HeroState& H, const ArsContext& C) {
	if (!Equipped() || !bCharging) return "";
	bCharging = false;
	const double Held = ChargeT;
	if (Held < 0.0 || C.Airborne) return Press("J", H, C, 0.0);
	if (DrawStance) {
		// posture de dégainage : relâchement rapide = coupe silencieuse (si débloquée), sinon dégainage chargé à trois niveaux
		const ArsFamily* F = Family();
		bool HasGH = false;
		for (const auto& Co : F->Combos) if (Co.Tokens.size() >= 2 && Co.Tokens[0] == "G" && Co.Tokens[1] == "H" && ComboAvailable(*F, Co)) HasGH = true;
		if (Held < ChargeMin && HasGH) return Press("H", H, C, 0.0);
		return Press("C", H, C, std::max(Held, 0.01));
	}
	if (Held < ChargeMin) return Press("H", H, C, 0.0);
	return Press("C", H, C, std::min(Held, ChargeFull));
}

std::string Arsenal::Press(const std::string& Token, HeroState& H, const ArsContext& C, double Charge) {
	const ArsFamily* F = Family(); if (!F) return "pas de dossier pour cette arme";
	if (!H.CanAct()) return "impossible maintenant";
	if (SwitchT > 0.0 && Phase == Ph::Idle) { Buffered = Token; BufferedCharge = Charge; return ""; }   // changement de prise ou de posture en cours
	if (Phase != Ph::Idle) {
		const double Remaining = Cur ? Cur->Recovery - PhaseT : 0.0;
		const bool Heavy = Cur && (Cur->Type == ArsType::Lourd || Cur->Type == ArsType::Charge);
		const bool Locked = Current == "faux" && Cur && Cur->Shape == ArsShape::Circle && Heavy;   // une grande rotation ne change pas de sens instantanément
		if (!(Phase == Ph::Recovery && !Locked && Remaining <= Scratch.Window)) { Buffered = Token; BufferedCharge = Charge; return ""; }
	}
	bool End = false; std::string Name; std::vector<std::string> NewHist;
	const ArsAttack* A = Resolve(*F, Token, End, Name, NewHist);
	// lance : adversaire dans la zone intérieure → frappe courte de hampe à la place de l'estoc
	if (Current == "lance" && Token == "L" && A && A->Has("estoc") && LastWorld) {
		for (const auto& T : LastWorld->Targets) {
			if (T.Dead) continue;
			const Vec2 Rel = T.Pos - C.Pos;
			if (Rel.Length() - T.RadiusM > 0.3 * F->Length || std::fabs(ArsWrap(std::atan2(Rel.Y, Rel.X) - C.Aim)) > 0.8) continue;
			for (const auto& In : F->Attacks) if (In.Has("interieur")) { A = &In; break; }
			break;
		}
	}
	if (!A) return "aucune attaque";
	const std::vector<std::string> Old = History;
	History = NewHist;
	const std::string Err = Start(*A, H, C, End, Name, Charge, false);
	if (!Err.empty()) History = Old;
	return Err;
}

std::string Arsenal::Special(HeroState& H, const ArsContext& C) {
	const ArsFamily* F = Family(); if (!F) return "pas de technique pour cette arme";
	const ArsTechnique* T = EquippedTechnique();
	if (!T) return "aucune technique disponible (maîtrise " + std::to_string(F->Techniques.empty() ? 2 : F->Techniques.front().Rank) + ")";
	auto Cd = Cooldowns.find(T->Id);
	if (Cd != Cooldowns.end() && Cd->second > 0.0) { char B[96]; std::snprintf(B, sizeof B, "%s : recharge %.1f s", T->Name.c_str(), Cd->second); return B; }
	if (T->RiposteOnly && RiposteT <= 0.0) return T->Name + " : seulement juste après une parade parfaite";
	if (Phase != Ph::Idle && !(Phase == Ph::Recovery && Cur && Cur->Recovery - PhaseT <= Scratch.Window)) return "attaque en cours";
	const double TechCost = T->Cost;
	if (H.Stamina.Exhausted || H.Stamina.Value < TechCost) return "Pas assez d'endurance (" + std::to_string(static_cast<int>(TechCost)) + ")";
	if (T->Attack.empty()) {
		H.Stamina.Spend(TechCost);
		const double Dur = T->BuffTime + NodeSumTag("buff", T->Buff);
		Buffs[T->Buff] = Dur; Cooldowns[T->Id] = T->Cooldown;
		char B[96]; std::snprintf(B, sizeof B, "%s (%.0f s)", T->Name.c_str(), Dur); Event(ArsEvent::K::Message, B, T->Id);
		return "";
	}
	const ArsAttack* A = F->Attack(T->Attack); if (!A) return "technique sans attaque";
	TechCostOverride = TechCost;
	const std::string Err = Start(*A, H, C, false, T->Name, 0.0, true);
	TechCostOverride = -1.0;
	if (Err.empty()) Cooldowns[T->Id] = T->Cooldown;
	return Err;
}

std::string Arsenal::ToggleGrip() {
	if (Current != "katana") return "seul le katana change de prise";
	if (Phase != Ph::Idle && !(Phase == Ph::Recovery && Cur && Cur->Recovery - PhaseT <= Scratch.Window)) return "pas pendant une attaque";
	TwoHanded = !TwoHanded; EndChain();
	SwitchT = 0.3;   // animation de changement de prise : pas d'attaque pendant 0,3 s
	return TwoHanded ? "Katana à deux mains" : "Katana à une main";
}

std::string Arsenal::ToggleDraw() {
	if (Current != "katana") return "pas de posture de dégainage pour cette arme";
	if (Phase != Ph::Idle) return "pas pendant une attaque";
	DrawStance = !DrawStance;
	History.clear(); if (DrawStance) History.push_back("G");
	ChainT = 0; SwitchT = DrawStance ? 0.25 : 0.2;
	return DrawStance ? "Posture de dégainage" : "Posture neutre";
}

bool Arsenal::CanDodge() const {
	if (!Cur || Phase == Ph::Idle) return true;
	if (Current == "dagues") return true;                                  // rupture : toujours possible
	if (Cur->Has("engage") && (Phase == Ph::Startup || Phase == Ph::Active)) return false;   // engagement non annulable
	return true;
}

void Arsenal::OnDodge() {
	if (!Equipped()) return;
	if (Phase != Ph::Idle) { Phase = Ph::Idle; Cur = nullptr; }
	bCharging = false; Buffered.clear();
	PushContext("D", DodgeTokenTime);
}

bool Arsenal::CanGuard() const {
	if (!Equipped() || Phase == Ph::Idle || RiposteT > 0.0) return true;
	return Phase == Ph::Recovery && Cur && Cur->Recovery - PhaseT <= Scratch.Window;
}

void Arsenal::OnDefense(const std::string& R) {
	if (!Equipped()) return;
	if (R == "parade") { PushContext("P", RiposteWindow + NodeValue("riposte")); RiposteT = RiposteWindow + NodeValue("riposte"); Gain(Current, 5, false); Event(ArsEvent::K::Message, "Parade parfaite : riposte !"); }
	else if (R == "parade_normale") Gain(Current, 2, false);
	else if (R == "deviation") { PushContext("V", RiposteWindow + NodeValue("riposte")); RiposteT = RiposteWindow + NodeValue("riposte"); Gain(Current, 3, false); }
	else if (R == "garde" && ShieldMode()) { PushContext("B", BlockTokenTime); Gain(Current, 0.5, false); }
	else if (R == "touche" || R == "garde_brisee") {
		Alternations = 0; Rafale = 0;
		if (bCharging || (Phase == Ph::Startup && Cur && !Cur->Has("engage"))) {
			Phase = Ph::Idle; Cur = nullptr; bCharging = false; Buffered.clear(); EndChain();
			Event(ArsEvent::K::Message, "Attaque interrompue");
		}
	}
}

// ---------------------------------------------------------------- départ d'une attaque

std::string Arsenal::Start(const ArsAttack& A, HeroState& H, const ArsContext& C, bool ComboEnd, const std::string& ComboName, double Charge, bool FromTechnique) {
	if (SwitchT > 0.0) return "changement de prise ou de posture en cours";
	const ArsFamily* F = Family();
	ArsAttack S = A;
	S.Startup *= std::max(0.3, 1.0 + NodeSum("preparation", &A));
	S.Recovery *= std::max(0.3, 1.0 + NodeSum("recuperation", &A));
	S.Window += NodeSum("fenetre", &A);
	S.Reach += NodeSum("portee", &A);
	S.Pressure *= 1.0 + NodeSum("pression", &A);
	S.Stun += NodeSum("etourdit", &A);
	if (Current == "katana") {
		if (TwoHanded) { if (A.Type == ArsType::Lourd || A.Type == ArsType::Charge) { S.Mult *= 1.15; S.Reach += 0.15; S.Startup *= 1.1; } }
		else {
			if (A.Type == ArsType::Leger) { S.Startup *= 0.9; S.Window += 0.04; }
			if (A.Type == ArsType::Course || A.Type == ArsType::Esquive) S.Lunge *= 1.2;
			if (A.Type == ArsType::Lourd) S.Mult *= 0.92;
		}
	}
	// dégainage chargé : trois niveaux (rapide, concentré, parfait — le parfait récompense le timing, pas le maintien)
	DrawLevel = 0;
	if (A.Stance == "degainage" && A.Type == ArsType::Charge) {
		const double To = DrawPerfectTo + NodeValue("parfait");
		if (Charge < DrawConcentrated) { DrawLevel = 1; S.Mult *= 0.75; }
		else if (Charge >= DrawPerfectFrom && Charge <= To) { DrawLevel = 3; S.Mult *= 1.3; S.Pressure *= 1.5; }
		else DrawLevel = 2;
	} else if (A.Type == ArsType::Charge && Charge > 0.0) {
		S.Mult *= 0.75 + 0.25 * std::clamp((Charge - ChargeMin) / std::max(0.01, ChargeFull - ChargeMin), 0.0, 1.0);
	}
	// faux : l'élan raccourcit la préparation
	if (Current == "faux") S.Startup *= 1.0 - 0.25 * Momentum;
	// dagues : accélération (transitions plus rapides, pas une vitesse permanente)
	const int AccelAt = std::max(1, 3 - static_cast<int>(NodeValue("rythme")));
	if (Current == "dagues" && Alternations >= AccelAt) { S.Startup *= 0.8; S.Window += 0.08; }

	double Cst = FromTechnique && TechCostOverride >= 0.0 ? TechCostOverride : Cost(A);
	if (Current == "dagues" && A.Type == ArsType::Leger) Cst += std::min(4, Rafale);   // une longue rafale coûte davantage
	if (H.Stamina.Exhausted || H.Stamina.Value < Cst) {
		if (MsgCd <= 0.0) { Event(ArsEvent::K::Message, "Pas assez d'endurance"); MsgCd = 1.5; }
		return "Pas assez d'endurance";
	}
	H.Stamina.Spend(Cst);

	// rythme croisé des dagues
	if (Current == "dagues" && !A.Hand.empty()) {
		const char Hand = A.Hand[0];
		if (Hand != '2') { if (LastHand && LastHand != '2' && LastHand != Hand) ++Alternations; else if (LastHand == Hand) Alternations = 0; }
		LastHand = Hand;
		Rafale = A.Type == ArsType::Leger ? Rafale + 1 : 0;
	}
	// inertie circulaire de la faux
	if (Current == "faux") {
		if (A.Sens != 0 && LastSens != 0 && bConnected) {
			if (A.Sens == -LastSens || A.Has("circulaire")) Momentum = std::min(1.0, Momentum + 0.34 * (1.0 + NodeValue("elan")));
			else Momentum *= 0.5;
		} else if (!bConnected) Momentum = 0.0;
		if (A.Sens != 0) LastSens = A.Sens;
	}
	bRiposte = A.Type == ArsType::Riposte || (FromTechnique && A.Has("riposte"));
	if (bRiposte) RiposteT = 0.0;
	Scratch = S; Cur = &Scratch; Phase = Ph::Startup; PhaseT = 0; HitsDone = 0; bConnected = false; bComboEnd = ComboEnd; bFromTechnique = FromTechnique;
	CurCombo = ComboName; ChainT = 0; ContextT = 0; Buffered.clear();
	if (A.Stance == "degainage" || A.Type == ArsType::Degainage || A.Has("degainage")) {
		if (DrawStance && !NodeFlag("retour_fourreau")) DrawStance = false;
	}
	ArsMastery& M = Mastery[Current];
	M.RecentAttacks.push_back(A.Id); while (M.RecentAttacks.size() > 8) M.RecentAttacks.pop_front();
	ArsEvent E; E.Kind = ArsEvent::K::Start; E.Id = A.Id; E.Text = A.Name;
	if (DrawLevel == 3) E.Text += " — dégainage parfait !"; else if (DrawLevel == 2) E.Text += " (concentré)"; else if (DrawLevel == 1) E.Text += " (rapide)";
	E.Duration = S.Startup + S.Active + S.Recovery; E.Lunge = S.Lunge; E.LungeTime = S.Startup + S.Active;
	E.Heavy = A.Type == ArsType::Lourd || A.Type == ArsType::Charge || A.Type == ArsType::Special;
	Events.push_back(E);
	if (ComboEnd && !ComboName.empty()) { Event(ArsEvent::K::Combo, ComboName); LastCombo = ComboName; }
	(void)F; (void)C;
	return "";
}

// ---------------------------------------------------------------- boucle et coups

double Arsenal::LanceZoneMult(const ArsAttack& A, double D) const {
	if (Current != "lance" || !A.Has("estoc")) return 1.0;
	const ArsFamily* F = Family(); const double L = F ? F->Length : 2.4;
	const double Relief = std::clamp(NodeValue("zone"), 0.0, 1.0);
	if (D >= 0.8 * L) return 1.1;                        // pointe : zone optimale
	if (D >= 0.55 * L) return 1.0;
	if (D >= 0.3 * L) return 0.75 + 0.25 * Relief;        // zone rapprochée
	return 0.45 + 0.30 * Relief;                          // zone intérieure : la longueur devient une contrainte
}

double Arsenal::EffectiveMult(const ArsAttack& A, const CombatTarget* T, const ArsContext& C) const {
	double M = A.Mult;
	if (A.Type == ArsType::Leger) {
		int Attacks = 0; for (const auto& Tok : History) if (!ArsIsContext(Tok)) ++Attacks;
		if (bComboEnd) M *= (1.10 / 0.80) * (1.0 + NodeSumTag("mult", "final"));
		else if (Attacks >= 2) M *= 0.90 / 0.80;
	}
	M *= 1.0 + NodeSum("mult", &A);
	if (Current == "faux") M *= 1.0 + 0.3 * Momentum;
	if (Current == "dagues" && A.Has("croisement") && Alternations >= 1) M *= 1.15;
	if (T) {
		if (A.Has("dos") && T->Stun > 0.0) M *= 1.5;
		if (A.Has("execution") && T->Stun > 0.0) M *= T->IsBoss ? 1.5 : 2.5;   // jamais d'élimination instantanée d'un boss
		if (A.Has("colosse") && (T->IsHeavy || T->IsBoss)) M *= 1.4;
		M *= LanceZoneMult(A, (T->Pos - C.Pos).Length());
	}
	return M;
}

void Arsenal::Gain(const std::string& Fam, double Xp, bool Harmless) {
	if (Fam.empty() || Xp <= 0.0) return;
	if (Harmless) { if (Rank(Fam) >= 2) return; Xp *= 0.1; }   // un mannequin inoffensif n'apprend que les bases
	const int Before = Rank(Fam);
	Mastery[Fam].Xp += Xp;
	const int After = Rank(Fam);
	if (After > Before) {
		ArsEvent E; E.Kind = ArsEvent::K::Rank; E.Count = After;
		E.Text = "Maîtrise : " + Families[Fam].Name + " — rang " + std::to_string(After) + " (" + RankName(Fam) + ")";
		Events.push_back(E);
	}
}

void Arsenal::ResolveHit(CombatWorld& W, HeroState& H, const ArsContext& C) {
	(void)H;
	if (!Cur) return;
	const ArsAttack& A = *Cur;
	const Vec2 Dir{std::cos(C.Aim), std::sin(C.Aim)};
	W.Caster.Pos = C.Pos;
	int Hits = 0;
	ArsMastery& Ms = Mastery[Current];
	int Same = 0; for (size_t i = 0; i + 1 < Ms.RecentAttacks.size(); ++i) if (Ms.RecentAttacks[i] == Ms.RecentAttacks.back()) ++Same;
	const double Variety = 1.0 / (1.0 + Same);
	for (auto& E : W.Targets) {
		if (E.Dead) continue;
		const Vec2 Rel = E.Pos - C.Pos;
		const double D = Rel.Length(), R = E.RadiusM;
		bool In = false;
		if (A.Shape == ArsShape::Circle) In = D <= A.Reach + R * 0.6;
		else if (A.Shape == ArsShape::Line) { const double Along = Rel.Dot(Dir), Side = std::fabs(Rel.Cross(Dir)); In = Along >= -0.2 && Along <= A.Reach + R * 0.6 && Side <= A.Width * 0.5 + R * 0.5; }
		else { const double Da = std::fabs(ArsWrap(std::atan2(Rel.Y, Rel.X) - C.Aim)); In = D <= A.Reach + R * 0.6 && (Da <= A.HalfArc || D < 0.45); }
		if (In && (C.Airborne || E.Alt > CombatWorld::GroundReach) && !E.IsBoss && !E.IsHeavy && std::fabs(E.Z - C.Z) > C.VerticalReach + A.Reach * 0.5) In = false;   // en vol, ou cible volante : trop haute ou trop basse (grandes cibles exceptées)
		if (!In) continue;
		if (W.Solid(C.Pos.Lerp(E.Pos, 0.5))) continue;   // pas de coup à travers un mur
		const double Mult = EffectiveMult(A, &E, C);
		const bool Massive = E.IsBoss || E.IsHeavy;
		double Kb = A.Knockback; if (Kb < 0.0 && Massive) Kb = 0.0;   // traction : pas de déplacement forcé des ennemis massifs
		double Stun = A.Stun; if (E.IsBoss) Stun *= 0.4;
		// interception (lance, posture Gardien de la ligne) : l'ennemi qui s'arme est interrompu, sauf un boss
		const bool Intercepts = (A.Has("interception") || (Buffs.count("gardien") && A.Has("estoc"))) && E.Winding && !E.IsBoss;
		if (Intercepts) Stun = std::max(Stun, 0.6 + NodeValue("interception"));
		W.Strike(E, Mult, false, "physique", Kb, Stun);
		++Hits;
		if (Intercepts) { PushContext("P", RiposteWindow); RiposteT = RiposteWindow; Event(ArsEvent::K::Message, "Interception !"); Gain(Current, 4, E.Harmless); }
		// pression sur la garde : déséquilibre quand elle déborde (un boss vacille, il n'est pas renversé)
		double& P = Pressure[E.Id]; P += A.Pressure; PressureT[E.Id] = 2.0;
		const double Limit = E.IsBoss ? 300.0 : (E.IsHeavy ? 140.0 : 70.0);
		if (P >= Limit && !E.Dead) {
			P = 0.0; E.Stun = std::max(E.Stun, E.IsBoss ? 0.5 : 1.0);
			Event(ArsEvent::K::Message, E.IsBoss ? "Le boss vacille" : "Garde brisée : déséquilibre");
		}
		double G = 2.0 * Variety;
		if (bRiposte) G += 3.0;
		if (bFromTechnique) G += 3.0;
		if (E.Dead) G += 10.0;
		Gain(Current, G, E.Harmless);
	}
	if (Hits > 0) {
		if (!bConnected && bComboEnd && !CurCombo.empty()) {
			int SameC = 0; for (const auto& Cn : Ms.RecentCombos) if (Cn == CurCombo) ++SameC;
			Ms.RecentCombos.push_back(CurCombo); while (Ms.RecentCombos.size() > 5) Ms.RecentCombos.pop_front();
			bool Harmless = true; for (const auto& E : W.Targets) if (!E.Harmless) Harmless = false;
			Gain(Current, 6.0 / (1.0 + SameC), Harmless);
		}
		bConnected = true;
		ArsEvent Ev; Ev.Kind = ArsEvent::K::Hit; Ev.Count = Hits; Ev.Id = A.Id; Events.push_back(Ev);
	}
}

void Arsenal::Step(double Dt, CombatWorld& W, HeroState& H, const ArsContext& C) {
	LastWorld = &W;
	MsgCd = std::max(0.0, MsgCd - Dt); RiposteT = std::max(0.0, RiposteT - Dt); SwitchT = std::max(0.0, SwitchT - Dt);
	for (auto It = Buffs.begin(); It != Buffs.end();) { It->second -= Dt; if (It->second <= 0.0) It = Buffs.erase(It); else ++It; }
	for (auto& KV : Cooldowns) KV.second = std::max(0.0, KV.second - Dt);
	for (auto& KV : PressureT) { KV.second -= Dt; if (KV.second <= 0.0) Pressure[KV.first] = std::max(0.0, Pressure[KV.first] - 15.0 * Dt); }
	if (bCharging && ChargeT >= 0.0) ChargeT = std::min(ChargeT + Dt, 3.0);
	if (!Equipped()) return;
	switch (Phase) {
	case Ph::Idle:
		if (!bCharging) ChainT += Dt;   // l'enchaînement attend pendant qu'on charge
		if (ContextT > 0.0 && !bCharging) { ContextT -= Dt; if (ContextT <= 0.0 && !History.empty() && ArsIsContext(History.back()) && History.back() != "G") EndChain(); }
		if (ChainT >= ChainTimeout && ContextT <= 0.0 && !(History.size() == 1 && History[0] == "G") && !History.empty()) EndChain();
		if (!Buffered.empty() && SwitchT <= 0.0) { const std::string B = Buffered; Buffered.clear(); Press(B, H, C, BufferedCharge); }
		break;
	case Ph::Startup:
		PhaseT += Dt;
		if (PhaseT >= Cur->Startup) { Phase = Ph::Active; PhaseT = 0; ResolveHit(W, H, C); HitsDone = 1; }
		break;
	case Ph::Active: {
		PhaseT += Dt;
		const double Gap = Cur->Active / std::max(1, Cur->Hits);
		while (HitsDone < Cur->Hits && PhaseT >= HitsDone * Gap) { ResolveHit(W, H, C); ++HitsDone; }
		if (PhaseT >= Cur->Active && HitsDone >= Cur->Hits) { Phase = Ph::Recovery; PhaseT = 0; }
		break;
	}
	case Ph::Recovery: {
		PhaseT += Dt;
		const bool Heavy = Cur->Type == ArsType::Lourd || Cur->Type == ArsType::Charge;
		const bool Locked = Current == "faux" && Cur->Shape == ArsShape::Circle && Heavy;
		if (!Buffered.empty() && !Locked && Cur->Recovery - PhaseT <= Cur->Window) { const std::string B = Buffered; Buffered.clear(); Press(B, H, C, BufferedCharge); break; }
		if (PhaseT >= Cur->Recovery) { Phase = Ph::Idle; Cur = nullptr; ChainT = 0; bComboEnd = false; if (!Buffered.empty()) { const std::string B = Buffered; Buffered.clear(); Press(B, H, C, BufferedCharge); } }
		break;
	}
	}
}

// ---------------------------------------------------------------- affichage et sauvegarde

std::string Arsenal::HudLine() const {
	const ArsFamily* F = Family(); if (!F) return "";
	std::string S = F->Name + " — maîtrise " + std::to_string(Rank(Current)) + " (" + RankName(Current) + ")";
	if (Rank(Current) < 5) S += " " + ArsPct(RankProgress(Current));
	if (Current == "katana") S += TwoHanded ? " · deux mains" : " · une main";
	if (DrawStance) S += " · posture de dégainage";
	if (Current == "faux" && Momentum > 0.01) S += " · élan " + ArsPct(Momentum);
	if (Current == "dagues" && Alternations > 0) S += " · rythme " + std::to_string(Alternations);
	if (bCharging && ChargeT >= 0.0) { char B[32]; std::snprintf(B, sizeof B, " · charge %.1f s", ChargeT); S += B; }
	if (RiposteT > 0.0) S += " · RIPOSTE";
	for (const auto& KV : Buffs) { char B[48]; std::snprintf(B, sizeof B, " · %s %.0f s", KV.first.c_str(), KV.second); S += B; }
	if (const ArsTechnique* T = EquippedTechnique()) {
		auto Cd = Cooldowns.find(T->Id);
		char B[96]; if (Cd != Cooldowns.end() && Cd->second > 0.0) std::snprintf(B, sizeof B, " · [O] %s %.0f s", T->Name.c_str(), Cd->second); else std::snprintf(B, sizeof B, " · [O] %s", T->Name.c_str());
		S += B;
	}
	if (!LastCombo.empty()) S += " · combo : " + LastCombo;
	return S;
}

Json Arsenal::Save() const {
	Json J = Json::MakeObject(); J.Set("v", 1);
	Json Fm = Json::MakeObject();
	for (const auto& KV : Mastery) {
		Json M = Json::MakeObject(); M.Set("xp", KV.second.Xp); M.Set("technique", KV.second.Technique);
		Json N = Json::MakeArray(); for (const auto& Id : KV.second.Nodes) N.Push(Id); M.Set("noeuds", N);
		Fm.Set(KV.first, M);
	}
	J.Set("familles", Fm); J.Set("deux_mains", TwoHanded); J.Set("points_depenses", SkillPointsSpent); J.Set("bouclier", ShieldCategory);
	return J;
}

void Arsenal::LoadSave(const Json& J) {
	Mastery.clear(); SkillPointsSpent = 0; TwoHanded = true; ShieldCategory = "rond";
	if (!J.IsObject()) return;
	for (const auto& KV : J.Get("familles").Members()) {
		if (!Families.count(KV.first)) continue;
		ArsMastery& M = Mastery[KV.first];
		M.Xp = std::max(0.0, KV.second.Get("xp").ToFloat()); M.Technique = ArsStr(KV.second.Get("technique"));
		const ArsFamily& F = Families[KV.first];
		for (const Json& N : KV.second.Get("noeuds").Items()) if (const ArsNode* Nd = F.Node(N.Str())) { M.Nodes.insert(Nd->Id); SkillPointsSpent += Nd->Cost; }
	}
	TwoHanded = J.GetOr("deux_mains", true).Truthy();
	if (Families.count("bouclier") && Families["bouclier"].Shields.count(ArsStr(J.Get("bouclier")))) ShieldCategory = ArsStr(J.Get("bouclier"));
	Equip(Current);
}

} // namespace velorne
