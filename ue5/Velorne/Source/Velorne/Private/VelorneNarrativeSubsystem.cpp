#include "VelorneNarrativeSubsystem.h"
#include "VelorneJsonFiles.h"
#include "VelorneNarrative.h"
#include "Misc/Paths.h"
#include <algorithm>

DEFINE_LOG_CATEGORY_STATIC(LogVelorneSaga, Log, All);

struct FVelorneNarrativeState
{
	velorne::NarrState S;
	velorne::NarrLogic L{&S};
	velorne::NarrQuests Q{&S, &L};
	velorne::NarrDialogues D{&S, &L};
};

static std::string U8(const FString& S) { return std::string(TCHAR_TO_UTF8(*S)); }
static FString FromU8(const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); }
static TArray<FString> ToArray(const std::vector<std::string>& V) { TArray<FString> A; for (const std::string& s : V) A.Add(FromU8(s)); return A; }

void UVelorneNarrativeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	N = MakeShared<FVelorneNarrativeState>();
	N->L.Fact = [this](const std::string& Name, const velorne::Json& Arg) -> velorne::Json {
		if (Name == "hour") return velorne::Json(static_cast<double>(Hour));
		if (Name == "has_item") { const int32* C = Inventory.Find(FromU8(Arg.IsArray() && Arg.Size() > 0 ? Arg[0].Str() : Arg.Str())); return velorne::Json(C && *C > 0); }
		if (Name == "item_count") { const int32* C = Inventory.Find(FromU8(Arg.Str())); return velorne::Json(C ? static_cast<double>(*C) : 0.0); }
		return velorne::Json();   // autres faits du monde (lieux, missions de Brumeval) : branchés avec les systèmes correspondants
	};
	N->L.Act = [this](const std::string& Name, const velorne::Json& Arg) {
		if (Name == "give") Give(FromU8(Arg.IsArray() ? Arg[0].Str() : Arg.Str()), Arg.IsArray() && Arg.Size() > 1 ? static_cast<int32>(Arg[1].ToInt()) : 1);
		else if (Name == "message") PendingMessages.Add(FromU8(Arg.Str()));
		else if (Name == "reward" && Arg.IsObject()) { PendingGold += static_cast<int32>(Arg.Get("gold").ToInt()); PendingXp += static_cast<int32>(Arg.Get("xp").ToInt());
			for (const auto& KV : Arg.Get("items").Members()) Give(FromU8(KV.first), static_cast<int32>(KV.second.ToInt())); }
		else if (Name == "narr_start") { if (N->Q.Available(Arg.Str())) N->Q.Start(Arg.Str()); }
	};
	const FString Dir = FPaths::Combine(VelorneFiles::DataDir(), TEXT("narratif"));
	for (const FString& F : VelorneFiles::List(FPaths::Combine(Dir, TEXT("quetes")))) { velorne::Json J; if (VelorneFiles::Read(F, J)) N->Q.LoadJson(J, "narr"); }
	for (const FString& F : VelorneFiles::List(FPaths::Combine(Dir, TEXT("dialogues")))) { velorne::Json J; if (VelorneFiles::Read(F, J)) N->D.LoadJson(J); }
	UE_LOG(LogVelorneSaga, Log, TEXT("Saga : %d quêtes, %d dialogues"), NumQuests(), NumDialogues());
}

void UVelorneNarrativeSubsystem::Deinitialize() { N.Reset(); Super::Deinitialize(); }

int32 UVelorneNarrativeSubsystem::NumQuests() const { return N ? static_cast<int32>(N->Q.Defs.size()) : 0; }
int32 UVelorneNarrativeSubsystem::NumDialogues() const { return N ? static_cast<int32>(N->D.Defs.size()) : 0; }
bool UVelorneNarrativeSubsystem::IsQuestAvailable(const FString& Id) const { return N && N->Q.Available(U8(Id)); }
void UVelorneNarrativeSubsystem::StartQuest(const FString& Id) { if (N) N->Q.Start(U8(Id)); }
TArray<FString> UVelorneNarrativeSubsystem::ActiveQuests() const { return N ? ToArray(N->Q.ActiveIds()) : TArray<FString>(); }
FString UVelorneNarrativeSubsystem::QuestTitle(const FString& Id) const { return N ? FromU8(N->Q.Def(U8(Id)).GetOr("titre", velorne::Json(U8(Id))).Str()) : Id; }
FString UVelorneNarrativeSubsystem::QuestHint(const FString& Id) const { return N ? FromU8(N->Q.Hint(U8(Id))) : FString(); }
bool UVelorneNarrativeSubsystem::IsQuestDone(const FString& Id) const { return N && N->S.IsDone(U8(Id)); }

TArray<UVelorneNarrativeSubsystem::FQuestCard> UVelorneNarrativeSubsystem::QuestCards() const
{
	TArray<FQuestCard> Out;
	if (!N) return Out;
	const std::vector<std::string> Act = N->Q.ActiveIds();
	for (const std::string& Id : N->Q.Order)
	{
		const bool bAct = std::find(Act.begin(), Act.end(), Id) != Act.end();
		const bool bDone = N->S.IsDone(Id);
		if (!bAct && !bDone) continue;
		const velorne::Json& D = N->Q.Def(Id);
		FQuestCard C;
		C.Id = FromU8(Id); C.Title = FromU8(D.GetOr("titre", velorne::Json(Id)).Str());
		const velorne::Json& Gv = D.Get("donneur");
		C.Giver = Gv.IsArray() && Gv.Size() > 0 ? FromU8(Gv[0].Str()) : FString();
		C.bMain = D.Get("principale").IsBool() && D.Get("principale").AsBool();
		C.bActive = bAct; C.bDone = bDone;
		C.Level = static_cast<int32>(D.Get("niveau").ToInt()); C.Arc = static_cast<int32>(D.Get("arc").ToInt());
		if (bAct) C.Hint = FromU8(N->Q.Hint(Id));
		for (const velorne::Json& E : D.Get("fin_effets").Items())
			if (E.Get("do").IsString() && E.Get("do").Str() == "reward") { C.Gold += static_cast<int32>(E.Get("arg").Get("gold").ToInt()); C.Xp += static_cast<int32>(E.Get("arg").Get("xp").ToInt()); }
		Out.Add(C);
	}
	Out.StableSort([](const FQuestCard& A, const FQuestCard& B) { return A.bActive && !B.bActive; });
	return Out;
}
TArray<FString> UVelorneNarrativeSubsystem::Notify(const FString& Type, const FString& Arg, int32 Count) { return N ? ToArray(N->Q.Notify(U8(Type), velorne::Json(U8(Arg)), Count)) : TArray<FString>(); }
TArray<FString> UVelorneNarrativeSubsystem::CheckPosition(float X, float Z) { return N ? ToArray(N->Q.CheckPosition(X, Z)) : TArray<FString>(); }
TArray<FString> UVelorneNarrativeSubsystem::HoldPosition(float X, float Z, float Dt) { return N ? ToArray(N->Q.Hold(X, Z, Dt)) : TArray<FString>(); }
bool UVelorneNarrativeSubsystem::HasFlag(const FString& Flag) const { return N && N->S.HasFlag(U8(Flag)); }
void UVelorneNarrativeSubsystem::SetFlag(const FString& Flag) { if (N) N->S.SetFlag(U8(Flag)); }
FString UVelorneNarrativeSubsystem::SaveToString() const { return N ? FromU8(N->S.ToJson().Dump()) : FString(); }

void UVelorneNarrativeSubsystem::LoadFromString(const FString& Saved)
{
	velorne::Json J;
	if (N && velorne::Json::Parse(U8(Saved), J)) N->S.FromJson(J);
}

// ---------------------------------------------------------------- conversations

void UVelorneNarrativeSubsystem::Give(const FString& Item, int32 Count)
{
	if (Item.StartsWith(TEXT("gold:"))) { PendingGold += FCString::Atoi(*Item.Mid(5)) * Count; return; }
	Inventory.FindOrAdd(Item) += Count;
	if (N) N->Q.Notify("collect", velorne::Json(U8(Item)), Count);
}

void UVelorneNarrativeSubsystem::PresentOptions(const FString& Who, const FString& Text, TArray<FString> Labels, TArray<TFunction<void()>> Actions)
{
	if (Labels.Num() == 0) { Labels.Add(TEXT("Continuer")); Actions.Add(nullptr); }
	bDialogOpen = true; DialogWhoText = Who;
	// le texte des données peut contenir des balises HTML simples (<br>, <i>, <small>) : on les traduit pour l'affichage
	FString T = Text.Replace(TEXT("<br>"), TEXT("\n"));
	for (const TCHAR* Tag : {TEXT("<i>"), TEXT("</i>"), TEXT("<b>"), TEXT("</b>"), TEXT("<small>"), TEXT("</small>")}) T = T.Replace(Tag, TEXT(""));
	DialogBody = T; DialogLabels = MoveTemp(Labels); DialogActions = MoveTemp(Actions);
}

void UVelorneNarrativeSubsystem::ShowDialog(const FString& Who, const FString& Text, const TArray<TPair<FString, TFunction<void()>>>& Options)
{
	TArray<FString> L; TArray<TFunction<void()>> A;
	for (const auto& O : Options) { L.Add(O.Key); A.Add(O.Value); }
	PresentOptions(Who, Text, L, A);
}

void UVelorneNarrativeSubsystem::Choose(int32 Index)
{
	if (!bDialogOpen || !DialogActions.IsValidIndex(Index)) return;
	TFunction<void()> Fn = DialogActions[Index];
	bDialogOpen = false; DialogLabels.Empty(); DialogActions.Empty();
	if (Fn) Fn();   // peut rouvrir une fenêtre (dialogue suivant)
}

void UVelorneNarrativeSubsystem::Talk(const TArray<FString>& NpcKeys, const FString& NpcName, const FString& Where, TFunction<bool()> Usual, bool bUsualFirst)
{
	if (!N || bDialogOpen) return;
	std::vector<std::string> Ids; for (const FString& K : NpcKeys) Ids.push_back(U8(K));
	const velorne::NarrPresent Present = [this](const std::string& Who, const std::string& Text, const std::vector<velorne::NarrOption>& Opts) {
		TArray<FString> L; TArray<TFunction<void()>> A;
		for (const velorne::NarrOption& O : Opts) { L.Add(FromU8(O.Label)); std::function<void()> F = O.Choose; A.Add([F]() { if (F) F(); }); }
		PresentOptions(FromU8(Who), FromU8(Text), L, A);
	};
	// 1) étape « parler » d'une quête en cours, 2) étape « choix », 3) scène unique du PNJ
	std::string Qid; velorne::Json St;
	if (N->Q.Peek("talk", Ids, Qid, St))
	{
		const std::string Dlg = St.GetOr("dialogue", velorne::Json("")).Str();
		if (!Dlg.empty() && N->D.Defs.count(Dlg)) N->D.Run(Dlg, Present, [this, Qid]() { N->Q.Advance(Qid); });
		else ShowDialog(NpcName, FromU8(St.GetOr("dit", velorne::Json("…")).Str()), {TPair<FString, TFunction<void()>>(TEXT("Continuer"), [this, Qid]() { N->Q.Advance(Qid); })});
		return;
	}
	if (N->Q.Peek("choice", Ids, Qid, St))
	{
		TArray<TPair<FString, TFunction<void()>>> Opts;
		for (const velorne::Json& O : St.Get("options").Items())
		{
			const FString Lab = FromU8(O[0].Str()); const velorne::Json Val = O[1]; const FString Txt = O.Size() > 2 ? FromU8(O[2].Str()) : FString();
			const std::string Key = St.GetOr("cle", velorne::Json(Qid)).Str();
			Opts.Add(TPair<FString, TFunction<void()>>(Lab, [this, Key, Val, Txt, Qid, NpcName]() {
				N->S.Choose(Key, Val);
				ShowDialog(NpcName, Txt, {TPair<FString, TFunction<void()>>(TEXT("Terminer"), [this, Qid]() { N->Q.Advance(Qid); })});
			}));
		}
		ShowDialog(NpcName, FromU8(St.GetOr("question", velorne::Json("")).Str()), Opts);
		return;
	}
	for (const std::string& K : Ids)
	{
		const std::string Id = N->D.Pick(K, {"scene"});
		if (!Id.empty()) { N->D.Run(Id, Present); return; }
	}
	if (Usual && bUsualFirst && Usual()) return;
	// 4) offres de quêtes, 5) répliques d'état, 6) formule d'accueil
	const std::vector<std::string> Offers = N->Q.OffersFor(Ids);
	if (!Offers.empty())
	{
		const velorne::Json& Q = N->Q.Def(Offers[0]);
		const std::string Dlg = Q.GetOr("dialogue_offre", velorne::Json("")).Str();
		if (!Dlg.empty() && N->D.Defs.count(Dlg)) { N->D.Run(Dlg, Present); return; }
		const std::string Id = Offers[0];
		FString Txt = FromU8(Q.GetOr("offre", velorne::Json("")).Str());
		if (Q.Has("niveau")) Txt += FString::Printf(TEXT("\n\n%s · niveau conseillé %lld"), *FromU8(Q.GetOr("titre", velorne::Json("")).Str()), Q.Get("niveau").ToInt());
		ShowDialog(NpcName, Txt, {TPair<FString, TFunction<void()>>(TEXT("Accepter"), [this, Id]() { N->Q.Start(Id); }), TPair<FString, TFunction<void()>>(TEXT("Plus tard"), nullptr)});
		return;
	}
	for (const std::string& K : Ids)
	{
		const std::string Id = N->D.Pick(K, {"repliques"});
		if (!Id.empty()) { N->D.Run(Id, Present); return; }
	}
	if (Usual && !bUsualFirst && Usual()) return;
	ShowDialog(NpcName, FString::Printf(TEXT("Bienvenue à %s, voyageur."), *Where), {TPair<FString, TFunction<void()>>(TEXT("Au revoir"), nullptr)});
}
