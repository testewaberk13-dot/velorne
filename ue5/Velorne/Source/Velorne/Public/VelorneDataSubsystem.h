// Données de jeu de Vélorne (exportées depuis les fiches Godot, vérifiées champ par champ) : chargées au démarrage
// depuis Content/Data/fiches/*.json. Chaque fichier est un tableau de lignes ; chaque ligne a un champ « Name ».
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Dom/JsonObject.h"
#include "VelorneDataSubsystem.generated.h"

UCLASS()
class VELORNE_API UVelorneDataSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Charge (ou recharge) toutes les tables depuis le dossier donné. Renvoie le nombre total de lignes. */
	int32 LoadFromDirectory(const FString& Directory);

	/** Nombre de lignes d'une table (ex. « competences », « ennemis »). */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Donnees")
	int32 CountRows(const FString& Table) const;

	/** Noms de toutes les tables chargées. */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Donnees")
	TArray<FString> GetTableNames() const;

	/** Une ligne (objet JSON) d'après son nom, ou nullptr. */
	TSharedPtr<FJsonObject> FindRow(const FString& Table, const FString& Name) const;

	/** Toutes les lignes d'une table. */
	const TArray<TSharedPtr<FJsonObject>>* GetRows(const FString& Table) const;

	static FString DefaultDirectory();

private:
	TMap<FString, TArray<TSharedPtr<FJsonObject>>> Tables;
	TMap<FString, TMap<FString, int32>> Index;
};
