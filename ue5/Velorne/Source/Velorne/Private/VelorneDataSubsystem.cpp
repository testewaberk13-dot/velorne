#include "VelorneDataSubsystem.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

DEFINE_LOG_CATEGORY_STATIC(LogVelorneData, Log, All);

FString UVelorneDataSubsystem::DefaultDirectory()
{
	return FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Data"), TEXT("fiches"));
}

void UVelorneDataSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	const int32 Total = LoadFromDirectory(DefaultDirectory());
	UE_LOG(LogVelorneData, Log, TEXT("Données Vélorne : %d lignes dans %d tables"), Total, Tables.Num());
}

int32 UVelorneDataSubsystem::LoadFromDirectory(const FString& Directory)
{
	Tables.Reset();
	Index.Reset();
	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *FPaths::Combine(Directory, TEXT("*.json")), true, false);
	int32 Total = 0;
	for (const FString& File : Files)
	{
		if (File.StartsWith(TEXT("_"))) continue;   // _bilan.json
		FString Text;
		if (!FFileHelper::LoadFileToString(Text, *FPaths::Combine(Directory, File)))
		{
			UE_LOG(LogVelorneData, Error, TEXT("Lecture impossible : %s"), *File);
			continue;
		}
		TArray<TSharedPtr<FJsonValue>> Values;
		const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Text);
		if (!FJsonSerializer::Deserialize(Reader, Values))
		{
			// fichier de règles (objet JSON, ex. arsenal.json) : lu par son propre système, ce n'est pas une table de lignes
			TSharedPtr<FJsonObject> Rules;
			const TSharedRef<TJsonReader<>> ObjReader = TJsonReaderFactory<>::Create(Text);
			if (FJsonSerializer::Deserialize(ObjReader, Rules) && Rules.IsValid()) continue;
			UE_LOG(LogVelorneData, Error, TEXT("JSON invalide : %s"), *File);
			continue;
		}
		const FString Table = FPaths::GetBaseFilename(File);
		TArray<TSharedPtr<FJsonObject>>& Rows = Tables.Add(Table);
		TMap<FString, int32>& Idx = Index.Add(Table);
		for (const TSharedPtr<FJsonValue>& V : Values)
		{
			const TSharedPtr<FJsonObject> Obj = V.IsValid() ? V->AsObject() : nullptr;
			if (!Obj.IsValid()) continue;
			Idx.Add(Obj->GetStringField(TEXT("Name")), Rows.Num());
			Rows.Add(Obj);
		}
		Total += Rows.Num();
	}
	return Total;
}

int32 UVelorneDataSubsystem::CountRows(const FString& Table) const
{
	const TArray<TSharedPtr<FJsonObject>>* Rows = Tables.Find(Table);
	return Rows ? Rows->Num() : 0;
}

TArray<FString> UVelorneDataSubsystem::GetTableNames() const
{
	TArray<FString> Names;
	Tables.GetKeys(Names);
	Names.Sort();
	return Names;
}

TSharedPtr<FJsonObject> UVelorneDataSubsystem::FindRow(const FString& Table, const FString& Name) const
{
	const TMap<FString, int32>* Idx = Index.Find(Table);
	const TArray<TSharedPtr<FJsonObject>>* Rows = Tables.Find(Table);
	if (!Idx || !Rows) return nullptr;
	const int32* I = Idx->Find(Name);
	return I ? (*Rows)[*I] : nullptr;
}

const TArray<TSharedPtr<FJsonObject>>* UVelorneDataSubsystem::GetRows(const FString& Table) const
{
	return Tables.Find(Table);
}
