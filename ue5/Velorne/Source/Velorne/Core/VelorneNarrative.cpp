#include "VelorneNarrative.h"
#include <algorithm>
#include <cmath>
#include <filesystem>

namespace velorne {

// ------------------------------------------------------------------ NarrState
static Json* FindKv(std::vector<std::pair<std::string, Json>>& v, const std::string& k) {
	for (auto& kv : v) if (kv.first == k) return &kv.second;
	return nullptr;
}
static const Json* FindKv(const std::vector<std::pair<std::string, Json>>& v, const std::string& k) {
	for (const auto& kv : v) if (kv.first == k) return &kv.second;
	return nullptr;
}

void NarrState::SetFlag(const std::string& k, const Json& v) {
	if (Json* p = FindKv(Flags, k)) *p = v; else Flags.emplace_back(k, v);
	Tick(); Emit("flag", k);
}
void NarrState::ClearFlag(const std::string& k) {
	for (size_t i = 0; i < Flags.size(); ++i)
		if (Flags[i].first == k) { Flags.erase(Flags.begin() + static_cast<long>(i)); Tick(); Emit("flag", k); return; }
}
bool NarrState::HasFlag(const std::string& k) const { const Json* p = FindKv(Flags, k); return p && p->Truthy(); }
Json NarrState::Flag(const std::string& k, const Json& def) const { const Json* p = FindKv(Flags, k); return p ? *p : def; }

int NarrState::QuestSt(const std::string& id) const { auto it = Quests.find(id); return it == Quests.end() ? None : it->second.St; }
int NarrState::QuestStep(const std::string& id) const {
	auto it = Quests.find(id);
	return (it != Quests.end() && it->second.St == Active) ? it->second.Step : -1;
}
void NarrState::SetQuest(const std::string& id, int st, int step) {
	NarrQuestState q; q.St = st; q.Step = step; q.N = 0; q.T = Tick(); Quests[id] = q;
	Emit("quest", id);
}
void NarrState::SetStep(const std::string& id, int step) {
	auto it = Quests.find(id); if (it == Quests.end()) return;
	it->second.Step = step; it->second.N = 0; Tick(); Emit("quest", id);
}
int NarrState::AddCount(const std::string& id, int n) {
	auto it = Quests.find(id); if (it == Quests.end()) return 0;
	it->second.N += n; Emit("quest", id);
	return it->second.N;
}
void NarrState::Choose(const std::string& k, const Json& v) {
	if (Json* p = FindKv(Choices, k)) *p = v; else Choices.emplace_back(k, v);
	Tick(); Emit("choice", k);
}
Json NarrState::Choice(const std::string& k) const { const Json* p = FindKv(Choices, k); return p ? *p : Json(); }
bool NarrState::HasChoice(const std::string& k) const { return FindKv(Choices, k) != nullptr; }
int NarrState::Rel(const std::string& npc) const { auto it = Relations.find(npc); return it == Relations.end() ? 0 : it->second; }
void NarrState::AddRel(const std::string& npc, int d) { Relations[npc] = std::clamp(Rel(npc) + d, 0, 5); Emit("rel", npc); }
void NarrState::MarkSeen(const std::string& id) { Seen[id] = Tick(); Emit("seen", id); }
void NarrState::Log(const std::string& kind, const std::string& txt) {
	NarrJournalEntry e; e.Seq = Tick(); e.Kind = kind; e.Txt = txt; Journal.push_back(e); Emit("journal", kind);
}

Json NarrState::ToJson() const {
	Json d = Json::MakeObject();
	d.Set("v", Version); d.Set("player_id", PlayerId);
	Json f = Json::MakeObject(); for (const auto& kv : Flags) f.Set(kv.first, kv.second); d.Set("flags", f);
	Json q = Json::MakeObject();
	for (const auto& kv : Quests) { Json o = Json::MakeObject(); o.Set("st", kv.second.St); o.Set("step", kv.second.Step); o.Set("n", kv.second.N); o.Set("t", kv.second.T); q.Set(kv.first, o); }
	d.Set("quests", q);
	Json c = Json::MakeObject(); for (const auto& kv : Choices) c.Set(kv.first, kv.second); d.Set("choices", c);
	Json r = Json::MakeObject(); for (const auto& kv : Relations) r.Set(kv.first, kv.second); d.Set("relations", r);
	Json s = Json::MakeObject(); for (const auto& kv : Seen) s.Set(kv.first, kv.second); d.Set("seen", s);
	Json j = Json::MakeArray();
	for (const auto& e : Journal) { Json o = Json::MakeObject(); o.Set("seq", e.Seq); o.Set("kind", e.Kind); o.Set("txt", e.Txt); j.Push(o); }
	d.Set("journal", j); d.Set("seq", Seq);
	return d;
}

void NarrState::FromJson(const Json& d) {
	PlayerId = d.GetOr("player_id", Json("solo")).Str();
	Flags.clear(); for (const auto& kv : d.Get("flags").Members()) Flags.emplace_back(kv.first, kv.second);
	Quests.clear();
	for (const auto& kv : d.Get("quests").Members()) {
		NarrQuestState q; const Json& o = kv.second;
		q.St = static_cast<int>(o.GetOr("st", 0).ToInt()); q.Step = static_cast<int>(o.GetOr("step", 0).ToInt());
		q.N = static_cast<int>(o.GetOr("n", 0).ToInt()); q.T = static_cast<int>(o.GetOr("t", 0).ToInt());
		Quests[kv.first] = q;
	}
	Choices.clear(); for (const auto& kv : d.Get("choices").Members()) Choices.emplace_back(kv.first, kv.second);
	Relations.clear(); for (const auto& kv : d.Get("relations").Members()) Relations[kv.first] = static_cast<int>(kv.second.ToInt());
	Seen.clear(); for (const auto& kv : d.Get("seen").Members()) Seen[kv.first] = static_cast<int>(kv.second.ToInt());
	Journal.clear();
	for (const Json& e : d.Get("journal").Items()) { NarrJournalEntry j; j.Seq = static_cast<int>(e.Get("seq").ToInt()); j.Kind = e.Get("kind").Str(); j.Txt = e.Get("txt").Str(); Journal.push_back(j); }
	Seq = static_cast<int>(d.GetOr("seq", 0).ToInt());
	Emit("load", "");
}

// ------------------------------------------------------------------ NarrLogic
static int StCode(const std::string& s) {
	if (s == "none") return 0;
	if (s == "active") return 1;
	if (s == "done") return 2;
	if (s == "failed") return 3;
	return -1;
}

bool NarrLogic::Check(const Json& c) const {
	if (c.IsNull()) return true;
	if (c.IsArray()) { for (const Json& x : c.Items()) if (!Check(x)) return false; return true; }
	if (!c.IsObject()) return c.Truthy();
	if (c.Empty()) return true;
	if (c.Has("all")) return Check(c.Get("all"));
	if (c.Has("any")) { for (const Json& x : c.Get("any").Items()) if (Check(x)) return true; return false; }
	if (c.Has("not")) return !Check(c.Get("not"));
	if (c.Has("flag")) {
		if (c.Has("is")) return State->Flag(c.Get("flag").Str()).SameTypeAndValue(c.Get("is"));
		return State->HasFlag(c.Get("flag").Str());
	}
	if (c.Has("quest")) {
		const std::string id = c.Get("quest").Str();
		if (c.Has("st") && State->QuestSt(id) != StCode(c.Get("st").Str())) return false;
		if (c.Has("step") && State->QuestStep(id) != static_cast<int>(c.Get("step").ToInt())) return false;
		if (c.Has("step_gte") && State->QuestStep(id) < static_cast<int>(c.Get("step_gte").ToInt()) && !State->IsDone(id)) return false;
		return true;
	}
	if (c.Has("seen")) return State->WasSeen(c.Get("seen").Str());
	if (c.Has("choice")) return State->Choice(c.Get("choice").Str()).SameTypeAndValue(c.Get("is"));
	if (c.Has("rel_gte")) return State->Rel(c.Get("rel_gte")[0].Str()) >= static_cast<int>(c.Get("rel_gte")[1].ToInt());
	if (c.Has("hour_between")) {
		const Json h = Fact ? Fact("hour", Json()) : Json();
		if (h.IsNull()) return false;
		const double a = c.Get("hour_between")[0].ToFloat(), b = c.Get("hour_between")[1].ToFloat(), hf = h.ToFloat();
		return a <= b ? (hf >= a && hf < b) : (hf >= a || hf < b);
	}
	if (c.Has("fact")) {
		const Json v = Fact ? Fact(c.Get("fact").Str(), c.Get("arg")) : Json();
		if (c.Has("is")) return v.SameTypeAndValue(c.Get("is"));
		return v.Truthy();
	}
	const_cast<NarrLogic*>(this)->Warnings.push_back("condition inconnue " + c.Dump());
	return false;
}

void NarrLogic::Apply(const Json& effects) {
	if (effects.IsNull()) return;
	std::vector<Json> list;
	if (effects.IsObject()) list.push_back(effects); else list = effects.Items();
	for (const Json& e : list) {
		if (e.Has("set")) State->SetFlag(e.Get("set").Str(), e.GetOr("v", Json(true)));
		else if (e.Has("clear")) State->ClearFlag(e.Get("clear").Str());
		else if (e.Has("choose")) State->Choose(e.Get("choose").Str(), e.Get("v"));
		else if (e.Has("rel")) State->AddRel(e.Get("rel").Str(), static_cast<int>(e.GetOr("d", 1).ToInt()));
		else if (e.Has("seen")) State->MarkSeen(e.Get("seen").Str());
		else if (e.Has("log")) State->Log(e.GetOr("kind", Json("histoire")).Str(), e.Get("log").Str());
		else if (e.Has("quest_start")) { if (Quests) Quests->Start(e.Get("quest_start").Str()); else State->SetQuest(e.Get("quest_start").Str(), NarrState::Active, 0); }
		else if (e.Has("quest_advance")) { if (Quests) Quests->Advance(e.Get("quest_advance").Str()); }
		else if (e.Has("quest_complete")) { if (Quests) Quests->Complete(e.Get("quest_complete").Str()); else State->SetQuest(e.Get("quest_complete").Str(), NarrState::Done, 0); }
		else if (e.Has("quest_fail")) State->SetQuest(e.Get("quest_fail").Str(), NarrState::Failed, 0);
		else if (e.Has("do")) { if (Act) Act(e.Get("do").Str(), e.Get("arg")); }
		else Warnings.push_back("effet inconnu " + e.Dump());
	}
}

// ------------------------------------------------------------------ fichiers
std::vector<std::string> ListJsonFiles(const std::string& dir) {
	std::vector<std::string> out;
	std::error_code ec;
	for (const auto& e : std::filesystem::directory_iterator(dir, ec))
		if (e.is_regular_file() && e.path().extension() == ".json") out.push_back(e.path().string());
	std::sort(out.begin(), out.end());
	return out;
}

// ------------------------------------------------------------------ NarrQuests
NarrQuests::NarrQuests(NarrState* s, NarrLogic* l) : State(s), Logic(l) {
	l->Quests = this;
	s->OnChanged = [this](const std::string& kind, const std::string&) {
		if (kind == "flag" || kind == "choice" || kind == "seen" || kind == "load") Poll();
	};
}

int NarrQuests::LoadDir(const std::string& dir, const std::string& onlyRuntime) {
	for (const std::string& p : ListJsonFiles(dir)) LoadFile(p, onlyRuntime);
	return static_cast<int>(Defs.size());
}

bool NarrQuests::LoadFile(const std::string& path, const std::string& onlyRuntime) {
	Json data; if (!Json::ParseFile(path, data)) return false;
	return LoadJson(data, onlyRuntime);
}

bool NarrQuests::LoadJson(const Json& data, const std::string& onlyRuntime) {
	if (!data.IsObject()) return false;
	for (const Json& q : data.Get("quetes").Items()) {
		if (!onlyRuntime.empty() && q.GetOr("runtime", Json("narr")).Str() != onlyRuntime) continue;
		const std::string id = q.Get("id").Str();
		Defs[id] = q; Order.push_back(id);
	}
	return true;
}

const Json& NarrQuests::Def(const std::string& id) const {
	static const Json Empty = Json::MakeObject();
	auto it = Defs.find(id); return it == Defs.end() ? Empty : it->second;
}

bool NarrQuests::Available(const std::string& id) const {
	return Defs.count(id) && State->QuestSt(id) == NarrState::None && Logic->Check(Def(id).Get("dispo"));
}

std::vector<std::string> NarrQuests::OffersFor(const std::vector<std::string>& npcKeys) const {
	std::vector<std::string> out;
	for (const std::string& id : Order) {
		const Json& g = Def(id).GetOr("donneur", Json(""));
		std::vector<std::string> gs;
		if (g.IsArray()) for (const Json& x : g.Items()) gs.push_back(x.Str()); else gs.push_back(g.Str());
		for (const std::string& k : npcKeys)
			if (std::find(gs.begin(), gs.end(), k) != gs.end() && Available(id)) { out.push_back(id); break; }
	}
	return out;
}

void NarrQuests::Start(const std::string& id) {
	if (!Defs.count(id) || State->QuestSt(id) != NarrState::None) return;
	State->SetQuest(id, NarrState::Active, 0);
	State->Log("quête", "Nouvelle quête : [b]" + Def(id).GetOr("titre", Json(id)).Str() + "[/b].");
	EnterStep(id);
}

Json NarrQuests::CurStep(const std::string& id) const {
	const int st = State->QuestStep(id);
	if (st < 0 || !Defs.count(id)) return Json::MakeObject();
	const Json& et = Def(id).Get("etapes");
	return static_cast<size_t>(st) < et.Size() ? et[static_cast<size_t>(st)] : Json::MakeObject();
}

void NarrQuests::Advance(const std::string& id) {
	if (!State->IsActive(id)) return;
	const Json s = CurStep(id);
	if (!s.Empty()) Logic->Apply(s.Get("effets"));
	const int nxt = State->QuestStep(id) + 1;
	if (nxt >= static_cast<int>(Def(id).Get("etapes").Size())) { Complete(id); return; }
	State->SetStep(id, nxt);
	EnterStep(id);
}

void NarrQuests::Complete(const std::string& id) {
	if (State->IsDone(id) || !Defs.count(id)) return;
	State->SetQuest(id, NarrState::Done, 0);
	Logic->Apply(Def(id).Get("fin_effets"));
	State->Log("quête", "Quête terminée : [b]" + Def(id).GetOr("titre", Json(id)).Str() + "[/b].");
	Poll();
}

static bool IsCondType(const Json& s) {
	const std::string t = s.GetOr("type", Json("")).Str();
	return t == "flag" || t == "wait" || t == "kill";
}

void NarrQuests::EnterStep(const std::string& id) {
	const Json s = CurStep(id);
	if (s.Empty()) return;
	if (IsCondType(s) && CondMet(s)) Advance(id);
}

bool NarrQuests::CondMet(const Json& s) const {
	const std::string t = s.Get("type").Str();
	if (t == "flag") return State->HasFlag(s.Get("cible").Str());
	if (t == "wait") return Logic->Check(s.Get("quand"));
	if (t == "kill") {
		if (s.GetOr("n", 1).ToInt() > 1) return false;
		std::vector<std::string> targets;
		if (s.Get("cible").IsArray()) for (const Json& x : s.Get("cible").Items()) targets.push_back(x.Str()); else targets.push_back(s.Get("cible").Str());
		for (const std::string& k : targets) if (k.rfind("boss_", 0) == 0 && State->HasFlag("tue_" + k)) return true;
		return false;
	}
	return false;
}

void NarrQuests::Poll() {
	if (Polling) return;
	Polling = true;
	for (size_t i = 0; i < Order.size(); ++i) {
		const std::string id = Order[i];
		if (!State->IsActive(id)) continue;
		const Json s = CurStep(id);
		if (!s.Empty() && IsCondType(s) && CondMet(s)) Advance(id);
	}
	Polling = false;
}

bool NarrQuests::Matches(const Json& s, const Json& arg) {
	std::vector<std::string> targets, args;
	if (s.Get("cible").IsArray()) for (const Json& x : s.Get("cible").Items()) targets.push_back(x.Str()); else targets.push_back(s.GetOr("cible", Json("")).Str());
	if (arg.IsArray()) for (const Json& x : arg.Items()) args.push_back(x.Str()); else args.push_back(arg.Str());
	for (const std::string& a : args) if (std::find(targets.begin(), targets.end(), a) != targets.end()) return true;
	return false;
}

std::vector<std::string> NarrQuests::Notify(const std::string& type, const Json& arg, int count) {
	std::vector<std::string> hit;
	for (size_t i = 0; i < Order.size(); ++i) {
		const std::string id = Order[i];
		if (!State->IsActive(id)) continue;
		const Json s = CurStep(id);
		if (s.Empty() || s.GetOr("type", Json("")).Str() != type || !Matches(s, arg)) continue;
		if (s.Has("quand") && !Logic->Check(s.Get("quand"))) continue;
		const long long need = s.GetOr("n", 1).ToInt();
		if (need > 1 && State->AddCount(id, count) < need) continue;
		hit.push_back(id); Advance(id);
	}
	return hit;
}

bool NarrQuests::Peek(const std::string& type, const std::vector<std::string>& args, std::string& outId, Json& outStep) const {
	for (const std::string& id : Order) {
		if (!State->IsActive(id)) continue;
		const Json s = CurStep(id);
		if (s.Empty() || s.GetOr("type", Json("")).Str() != type) continue;
		bool any = false; for (const std::string& a : args) if (Matches(s, Json(a))) { any = true; break; }
		if (!any) continue;
		if (s.Has("quand") && !Logic->Check(s.Get("quand"))) continue;
		outId = id; outStep = s; return true;
	}
	return false;
}

std::vector<std::string> NarrQuests::CheckPosition(double x, double z) {
	std::vector<std::string> hit;
	for (size_t i = 0; i < Order.size(); ++i) {
		const std::string id = Order[i];
		if (!State->IsActive(id)) continue;
		const Json s = CurStep(id);
		if (s.Empty() || s.GetOr("type", Json("")).Str() != "go" || !s.Has("at")) continue;
		const double dx = x - s.Get("at")[0].ToFloat(), dz = z - s.Get("at")[1].ToFloat();
		if (std::sqrt(dx * dx + dz * dz) <= s.GetOr("r", 3.0).ToFloat()) { hit.push_back(id); Advance(id); }
	}
	return hit;
}

std::vector<std::string> NarrQuests::Hold(double x, double z, double dt) {
	std::vector<std::string> hit;
	for (size_t i = 0; i < Order.size(); ++i) {
		const std::string id = Order[i];
		if (!State->IsActive(id)) continue;
		const Json s = CurStep(id);
		if (s.Empty() || s.GetOr("type", Json("")).Str() != "defend" || !s.Has("at")) continue;
		const double dx = x - s.Get("at")[0].ToFloat(), dz = z - s.Get("at")[1].ToFloat();
		double& t = HoldT[id];
		if (std::sqrt(dx * dx + dz * dz) > s.GetOr("r", 8.0).ToFloat()) { t = 0; continue; }   // le héros a quitté la position : on recommence
		t += dt;
		if (t >= s.GetOr("duree", 30.0).ToFloat()) { t = 0; hit.push_back(id); Advance(id); }
	}
	return hit;
}

std::string NarrQuests::Hint(const std::string& id) const { const Json s = CurStep(id); return s.Empty() ? "" : s.GetOr("texte", Json("")).Str(); }

std::vector<std::string> NarrQuests::ActiveIds() const {
	std::vector<std::string> out;
	for (const std::string& id : Order) if (State->IsActive(id)) out.push_back(id);
	return out;
}

// ------------------------------------------------------------------ NarrDialogues
int NarrDialogues::LoadDir(const std::string& dir) {
	for (const std::string& p : ListJsonFiles(dir)) { Json data; if (Json::ParseFile(p, data)) LoadJson(data); }
	return static_cast<int>(Defs.size());
}

bool NarrDialogues::LoadJson(const Json& data) {
	if (!data.IsObject()) return false;
	for (const auto& kv : data.Get("noms").Members()) Names[kv.first] = kv.second.Str();
	for (const Json& d : data.Get("dialogues").Items()) { const std::string id = d.Get("id").Str(); Defs[id] = d; Order.push_back(id); }
	return true;
}

bool NarrDialogues::Eligible(const std::string& id) const {
	auto it = Defs.find(id); if (it == Defs.end() || it->second.Empty()) return false;
	if (it->second.GetOr("unique", false).Truthy() && State->WasSeen(id)) return false;
	return Logic->Check(it->second.Get("quand"));
}

std::string NarrDialogues::Pick(const std::string& npcKey, const std::vector<std::string>& kinds) const {
	std::string best; double bp = -INFINITY;
	for (const std::string& id : Order) {
		const Json& d = Defs.at(id);
		bool forNpc = false; for (const Json& k : d.Get("pnj").Items()) if (k.Str() == npcKey) forNpc = true;
		if (!forNpc) continue;
		const std::string type = d.GetOr("type", Json("scene")).Str();
		if (std::find(kinds.begin(), kinds.end(), type) == kinds.end()) continue;
		if (!Eligible(id)) continue;
		const double p = d.GetOr("priorite", 0).ToFloat();
		if (p > bp) { bp = p; best = id; }
	}
	return best;
}

bool NarrDialogues::Run(const std::string& id, const NarrPresent& present, const std::function<void()>& onEnd) {
	auto it = Defs.find(id); if (it == Defs.end() || it->second.Empty()) return false;
	const Json& d = it->second;
	const Json& pnj = d.Get("pnj");
	const std::string key = pnj.Empty() ? "" : pnj[0].Str();
	auto nm = Names.find(key);
	const std::string whoDef = nm == Names.end() ? "" : nm->second;
	if (d.GetOr("type", Json("scene")).Str() == "repliques") {
		const Json& lines = d.Get("lignes");
		if (lines.Empty()) return false;
		RngState = RngState * 6364136223846793005ull + 1442695040888963407ull;
		const std::string line = lines[static_cast<size_t>((RngState >> 33) % lines.Size())].Str();
		std::vector<NarrOption> opts{{"Au revoir", [this, id, onEnd]() { End(id, onEnd); }}};
		present(d.GetOr("qui", Json(whoDef)).Str(), line, opts);
		return true;
	}
	Show(id, "debut", whoDef, present, onEnd);
	return true;
}

void NarrDialogues::Show(const std::string& id, const std::string& nodeId, const std::string& whoDef, const NarrPresent& present, const std::function<void()>& onEnd) {
	const Json& d = Defs.at(id);
	const Json& nodes = d.Get("noeuds");
	if (!nodes.Has(nodeId)) { End(id, onEnd); return; }
	const Json n = nodes.Get(nodeId);
	Logic->Apply(n.Get("effets"));
	std::vector<NarrOption> opts;
	if (n.Has("choix")) {
		for (const Json& c : n.Get("choix").Items()) {
			if (c.Has("quand") && !Logic->Check(c.Get("quand"))) continue;
			const std::string go = c.GetOr("va", Json("")).Str();
			const Json eff = c.Get("effets");
			opts.push_back({c.Get("label").Str(), [this, id, go, eff, whoDef, present, onEnd]() {
				Logic->Apply(eff);
				if (go.empty()) End(id, onEnd); else Show(id, go, whoDef, present, onEnd);
			}});
		}
	} else if (n.Has("suite")) {
		const std::string nx = n.Get("suite").Str();
		opts.push_back({n.GetOr("bouton", Json("Continuer")).Str(), [this, id, nx, whoDef, present, onEnd]() { Show(id, nx, whoDef, present, onEnd); }});
	} else {
		opts.push_back({n.GetOr("bouton", Json("Fin")).Str(), [this, id, onEnd]() { End(id, onEnd); }});
	}
	present(n.GetOr("qui", Json(whoDef)).Str(), n.GetOr("texte", Json("")).Str(), opts);
}

void NarrDialogues::End(const std::string& id, const std::function<void()>& onEnd) {
	const Json& d = Defs.at(id);
	Logic->Apply(d.Get("fin_effets"));
	if (d.GetOr("unique", false).Truthy()) State->MarkSeen(id);
	if (onEnd) onEnd();
}

} // namespace velorne
