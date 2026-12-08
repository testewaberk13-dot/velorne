// Moteur narratif de Vélorne dans Unreal : la saga (17 arcs, quêtes, dialogues), mêmes données et mêmes règles que
// le noyau C++ testé contre Godot (Core/VelorneNarrative.h).
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VelorneNarrativeSubsystem.generated.h"

struct FVelorneNarrativeState;

UCLASS()
class VELORNE_API UVelorneNarrativeSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") int32 NumQuests() const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") int32 NumDialogues() const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") bool IsQuestAvailable(const FString& Id) const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") void StartQuest(const FString& Id);
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") TArray<FString> ActiveQuests() const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") FString QuestTitle(const FString& Id) const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") FString QuestHint(const FString& Id) const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") bool IsQuestDone(const FString& Id) const;
	/** Événement du monde : talk (pnj), go, inspect, kill (type d'ennemi), collect (objet). Renvoie les quêtes avancées. */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") TArray<FString> Notify(const FString& Type, const FString& Arg, int32 Count = 1);
	/** Position du héros (coordonnées du monde de jeu, mètres) pour les étapes « aller à ». */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") TArray<FString> CheckPosition(float X, float Z);
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") bool HasFlag(const FString& Flag) const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") void SetFlag(const FString& Flag);
	/** Sauvegarde de l'état narratif (même format que NarrState.to_dict de Godot). */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") FString SaveToString() const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") void LoadFromString(const FString& Saved);

	/** Heure du jour (0-24), utilisée par les conditions « hour_between ». */
	UPROPERTY(BlueprintReadWrite, Category = "Velorne|Saga") float Hour = 12.f;

private:
	TSharedPtr<FVelorneNarrativeState> N;
};
