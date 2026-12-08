#include "VelorneNarrativeSubsystem.h"
#include "VelorneJsonFiles.h"
#include "VelorneNarrative.h"
#include "Misc/Paths.h"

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
	N->L.Fact = [this](const std::string& Name, const velorne::Json&) -> velorne::Json {
		if (Name == "hour") return velorne::Json(static_cast<double>(Hour));
		return velorne::Json();   // faits du monde (objets, lieux, missions de Brumeval) : branchés avec les systèmes correspondants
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
TArray<FString> UVelorneNarrativeSubsystem::Notify(const FString& Type, const FString& Arg, int32 Count) { return N ? ToArray(N->Q.Notify(U8(Type), velorne::Json(U8(Arg)), Count)) : TArray<FString>(); }
TArray<FString> UVelorneNarrativeSubsystem::CheckPosition(float X, float Z) { return N ? ToArray(N->Q.CheckPosition(X, Z)) : TArray<FString>(); }
bool UVelorneNarrativeSubsystem::HasFlag(const FString& Flag) const { return N && N->S.HasFlag(U8(Flag)); }
void UVelorneNarrativeSubsystem::SetFlag(const FString& Flag) { if (N) N->S.SetFlag(U8(Flag)); }
FString UVelorneNarrativeSubsystem::SaveToString() const { return N ? FromU8(N->S.ToJson().Dump()) : FString(); }

void UVelorneNarrativeSubsystem::LoadFromString(const FString& Saved)
{
	velorne::Json J;
	if (N && velorne::Json::Parse(U8(Saved), J)) N->S.FromJson(J);
}
