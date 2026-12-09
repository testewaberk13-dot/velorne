#include "VelorneRegionQuests.h"

namespace velorne {

const std::vector<RqDef>& RegionQuestList()
{
	static const std::vector<RqDef> T = {
		{"m_remedes", "marais", "Mère Odile", "Remèdes pour Vasebourg",
			"La fièvre des marais revient. Rapporte-moi trois racines de vase : elles ne poussent que sur la boue découverte à marée basse. Les sentiers sûrs longent les berges.",
			"Merci. La marée donne et reprend : tu as appris à lire ses heures.",
			{{"collect", "racine_vase", "", "", "Ramasser 3 racines de vase à marée basse (bord des chenaux)", 3}, {"talk", "", "", "", "Rapporter les racines à Mère Odile", 1}}, 150, 300},
		{"m_follets", "marais", "Brin", "Les lueurs qui égarent",
			"Des voyageurs suivent des lueurs la nuit et ne reviennent pas. Va voir de près deux de ces feux-follets, sans t'attarder dans le gaz.",
			"Des poches de gaz sous la tourbière… les lueurs y mènent. Je préviendrai le passeur.",
			{{"visit", "", "wisp", "", "Approcher deux feux-follets, la nuit", 2}, {"talk", "", "", "", "Raconter à Brin ce que tu as vu", 1}}, 120, 260},
		{"m_grisebrume", "marais", "Gobo", "La Mère Grisebrume",
			"Une bête énorme commande les crapauds et les sangsues. Tant qu'elle vit, ma barque ne sort plus la nuit.",
			"La meute s'est dispersée ! Les chenaux sont à nous.",
			{{"flag", "", "", "alpha_mere_grisebrume", "Vaincre la Mère Grisebrume", 1}, {"talk", "", "", "", "Annoncer la nouvelle à Gobo", 1}}, 400, 900},
		{"m_ile", "marais", "Brin", "Ce que garde l'île engloutie",
			"Mon grand-père parlait d'une île qui sort des eaux quand la marée est basse, la nuit. Il disait qu'une faux y dort.",
			"Alors c'était vrai… Garde-la bien.",
			{{"flag", "", "", "hidden_faux_marais", "Trouver ce que cache l'île engloutie (marée basse, la nuit)", 1}, {"talk", "", "", "", "Retourner voir Brin", 1}}, 200, 500},
	};
	return T;
}

namespace { const RqDef* Find(const std::string& Id) { for (const RqDef& Q : RegionQuestList()) if (Q.Id == Id) return &Q; return nullptr; } }

std::vector<const RqDef*> RegionQuests::GiverQuests(const std::string& Npc) const
{
	std::vector<const RqDef*> Out;
	for (const RqDef& Q : RegionQuestList()) if (Npc.rfind(Q.Giver, 0) == 0) Out.push_back(&Q);
	return Out;
}

const RqStep* RegionQuests::Current(const std::string& Id) const
{
	auto It = State.find(Id); const RqDef* Q = Find(Id);
	if (It == State.end() || !Q || It->second.Done || It->second.Step >= static_cast<int>(Q->Steps.size())) return nullptr;
	return &Q->Steps[static_cast<size_t>(It->second.Step)];
}

RegionQuests::Talk RegionQuests::TalkTo(const std::string& Npc)
{
	Talk R;
	for (const RqDef* Q : GiverQuests(Npc))
	{
		auto It = State.find(Q->Id);
		if (It == State.end()) { R.Any = true; R.Text = Q->Intro; R.Offer = Q->Id; return R; }
		if (It->second.Done) continue;
		const RqStep* S = Current(Q->Id);
		if (S && S->Type == "talk") { It->second.Done = true; R.Any = true; R.Text = Q->Done; R.Done = Q->Id; R.Gold = Q->Gold; R.Xp = Q->Xp; return R; }
		R.Any = true; R.Text = "« " + Q->Title + " » : " + (S ? S->Hint : std::string()) + ".";
		return R;
	}
	return R;
}

void RegionQuests::Advance(const std::string& Id, std::vector<std::string>& Messages)
{
	St& S = State[Id]; ++S.Step; S.N = 0;
	const RqDef* Q = Find(Id);
	if (Q && S.Step < static_cast<int>(Q->Steps.size())) Messages.push_back("« " + Q->Title + " » : " + Q->Steps[static_cast<size_t>(S.Step)].Hint);
}

bool RegionQuests::Collect(const std::string& Item, std::vector<std::string>& Messages)
{
	bool Any = false;
	for (auto& KV : State)
	{
		const RqStep* S = Current(KV.first);
		if (!S || S->Type != "collect" || S->Item != Item) continue;
		++KV.second.N; Any = true;
		Messages.push_back(S->Hint + " (" + std::to_string(KV.second.N) + "/" + std::to_string(S->N) + ")");
		if (KV.second.N >= S->N) Advance(KV.first, Messages);
	}
	return Any;
}

bool RegionQuests::Visit(const std::string& What, std::vector<std::string>& Messages)
{
	bool Any = false;
	for (auto& KV : State)
	{
		const RqStep* S = Current(KV.first);
		if (!S || S->Type != "visit" || S->What != What) continue;
		++KV.second.N; Any = true;
		Messages.push_back("Feu-follet observé (" + std::to_string(KV.second.N) + "/" + std::to_string(S->N) + ")");
		if (KV.second.N >= S->N) Advance(KV.first, Messages);
	}
	return Any;
}

void RegionQuests::CheckFlags(const std::function<bool(const std::string&)>& Has, std::vector<std::string>& Messages)
{
	for (auto& KV : State)
	{
		const RqStep* S = Current(KV.first);
		if (S && S->Type == "flag" && Has(S->Flag)) Advance(KV.first, Messages);
	}
}

Json RegionQuests::ToJson() const
{
	Json J = Json::MakeObject();
	for (const auto& KV : State) { Json S = Json::MakeObject(); S.Set("step", KV.second.Step); S.Set("n", KV.second.N); S.Set("done", KV.second.Done); J.Set(KV.first, S); }
	return J;
}

void RegionQuests::FromJson(const Json& J)
{
	State.clear();
	for (const auto& KV : J.Members()) State[KV.first] = St{static_cast<int>(KV.second.Get("step").ToInt()), static_cast<int>(KV.second.Get("n").ToInt()), KV.second.Get("done").Truthy()};
}

} // namespace velorne
