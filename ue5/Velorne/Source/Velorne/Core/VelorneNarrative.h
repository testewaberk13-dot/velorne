// Moteur narratif de Vélorne (socle N1 + arcs 2 à 17), indépendant d'Unreal.
// Équivalent exact de godot/scripts/narratif/narr_state.gd, narr_logic.gd, narr_quests.gd, narr_dialogues.gd :
// mêmes fichiers de données (Content/Data/narratif), mêmes conditions, effets, quêtes et dialogues.
#pragma once
#include "VelorneJson.h"
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace velorne {

// ------------------------------------------------------------------ état d'un joueur
struct NarrQuestState { int St = 0, Step = 0, N = 0, T = 0; };
struct NarrJournalEntry { int Seq = 0; std::string Kind, Txt; };

class NarrState {
public:
	static constexpr int Version = 1, None = 0, Active = 1, Done = 2, Failed = 3;
	std::string PlayerId = "solo";
	std::vector<std::pair<std::string, Json>> Flags;            // ordre d'insertion, comme un Dictionary Godot
	std::map<std::string, NarrQuestState> Quests;
	std::vector<std::pair<std::string, Json>> Choices;
	std::map<std::string, int> Relations;
	std::map<std::string, int> Seen;
	std::vector<NarrJournalEntry> Journal;
	int Seq = 0;
	std::function<void(const std::string& kind, const std::string& key)> OnChanged;

	void SetFlag(const std::string& k, const Json& v = Json(true));
	void ClearFlag(const std::string& k);
	bool HasFlag(const std::string& k) const;
	Json Flag(const std::string& k, const Json& def = Json()) const;

	int QuestSt(const std::string& id) const;
	int QuestStep(const std::string& id) const;
	bool IsDone(const std::string& id) const { return QuestSt(id) == Done; }
	bool IsActive(const std::string& id) const { return QuestSt(id) == Active; }
	void SetQuest(const std::string& id, int st, int step = 0);
	void SetStep(const std::string& id, int step);
	int AddCount(const std::string& id, int n = 1);

	void Choose(const std::string& k, const Json& v);
	Json Choice(const std::string& k) const;
	bool HasChoice(const std::string& k) const;
	int Rel(const std::string& npc) const;
	void AddRel(const std::string& npc, int d);
	void MarkSeen(const std::string& id);
	bool WasSeen(const std::string& id) const { return Seen.count(id) > 0; }
	void Log(const std::string& kind, const std::string& txt);

	Json ToJson() const;            // NarrState.to_dict
	void FromJson(const Json& d);   // NarrState.from_dict

private:
	int Tick() { return ++Seq; }
	void Emit(const char* kind, const std::string& key) { if (OnChanged) OnChanged(kind, key); }
};

class NarrQuests;

// ------------------------------------------------------------------ conditions et effets
class NarrLogic {
public:
	NarrState* State = nullptr;
	std::function<Json(const std::string& name, const Json& arg)> Fact;   // faits du monde (heure, objets…)
	std::function<void(const std::string& name, const Json& arg)> Act;    // actions du monde
	NarrQuests* Quests = nullptr;

	explicit NarrLogic(NarrState* s) : State(s) {}
	bool Check(const Json& c) const;
	void Apply(const Json& effects);
	std::vector<std::string> Warnings;
};

// ------------------------------------------------------------------ quêtes
class NarrQuests {
public:
	NarrState* State; NarrLogic* Logic;
	std::map<std::string, Json> Defs;
	std::vector<std::string> Order;

	NarrQuests(NarrState* s, NarrLogic* l);
	int LoadDir(const std::string& dir, const std::string& onlyRuntime = "narr");
	bool LoadFile(const std::string& path, const std::string& onlyRuntime = "");
	bool LoadJson(const Json& data, const std::string& onlyRuntime = "");   // contenu d'un fichier de quêtes déjà lu
	const Json& Def(const std::string& id) const;
	bool Available(const std::string& id) const;
	std::vector<std::string> OffersFor(const std::vector<std::string>& npcKeys) const;
	void Start(const std::string& id);
	Json CurStep(const std::string& id) const;
	void Advance(const std::string& id);
	void Complete(const std::string& id);
	void Poll();
	std::vector<std::string> Notify(const std::string& type, const Json& arg, int count = 1);
	static bool Matches(const Json& step, const Json& arg);
	std::vector<std::string> CheckPosition(double x, double z);
	/** Étapes « tenir la position » (type defend : at, r, duree en secondes) : le chronomètre avance tant que le héros reste dans le rayon. */
	std::vector<std::string> Hold(double x, double z, double dt);
	std::map<std::string, double> HoldT;   // chronomètres des étapes defend (non sauvegardés : reprise à zéro au chargement)
	/** Première quête active dont l'étape en cours est de ce type et vise l'un de ces arguments (narr_quests.gd peek). */
	bool Peek(const std::string& type, const std::vector<std::string>& args, std::string& id, Json& step) const;
	std::string Hint(const std::string& id) const;
	std::vector<std::string> ActiveIds() const;

private:
	void EnterStep(const std::string& id);
	bool CondMet(const Json& s) const;
	bool Polling = false;
};

// ------------------------------------------------------------------ dialogues
struct NarrOption { std::string Label; std::function<void()> Choose; };
using NarrPresent = std::function<void(const std::string& who, const std::string& text, const std::vector<NarrOption>& options)>;

class NarrDialogues {
public:
	NarrState* State; NarrLogic* Logic;
	std::map<std::string, Json> Defs;
	std::vector<std::string> Order;
	std::map<std::string, std::string> Names;
	uint64_t RngState = 7;   // tirage des répliques au hasard (différent du générateur de Godot : sans effet sur l'histoire)

	NarrDialogues(NarrState* s, NarrLogic* l) : State(s), Logic(l) {}
	int LoadDir(const std::string& dir);
	bool LoadJson(const Json& data);   // contenu d'un fichier de dialogues déjà lu
	bool Eligible(const std::string& id) const;
	std::string Pick(const std::string& npcKey, const std::vector<std::string>& kinds = {"scene", "repliques"}) const;
	bool Run(const std::string& id, const NarrPresent& present, const std::function<void()>& onEnd = nullptr);

private:
	void Show(const std::string& id, const std::string& nodeId, const std::string& whoDef, const NarrPresent& present, const std::function<void()>& onEnd);
	void End(const std::string& id, const std::function<void()>& onEnd);
};

std::vector<std::string> ListJsonFiles(const std::string& dir);   // fichiers .json triés

} // namespace velorne
