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
	/** Fiche d'une quête pour le journal (écran Quêtes). */
	struct FQuestCard { FString Id, Title, Giver, Hint; bool bMain = false, bDone = false, bActive = false; int32 Level = 0, Gold = 0, Xp = 0, Arc = 0; };
	/** Quêtes en cours puis terminées, dans l'ordre du jeu. */
	TArray<FQuestCard> QuestCards() const;
	/** Événement du monde : talk (pnj), go, inspect, kill (type d'ennemi), collect (objet). Renvoie les quêtes avancées. */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") TArray<FString> Notify(const FString& Type, const FString& Arg, int32 Count = 1);
	/** Position du héros (coordonnées du monde de jeu, mètres) pour les étapes « aller à ». */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") TArray<FString> CheckPosition(float X, float Z);
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") TArray<FString> HoldPosition(float X, float Z, float Dt);   // étapes « tenir la position »
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") bool HasFlag(const FString& Flag) const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") void SetFlag(const FString& Flag);
	/** Sauvegarde de l'état narratif (même format que NarrState.to_dict de Godot). */
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") FString SaveToString() const;
	UFUNCTION(BlueprintCallable, Category = "Velorne|Saga") void LoadFromString(const FString& Saved);

	// ---- conversations (P2DialogueUI + NarrSaga.talk_scene / talk_late de Godot)
	/** Parler à un PNJ (clés : identifiant court et nom complet) ; Where : nom du lieu pour la formule d'accueil. */
	/** Usual : réplique habituelle du PNJ (vraie si elle a été montrée) ; bUsualFirst : avant les offres et répliques de la saga. */
	void Talk(const TArray<FString>& NpcKeys, const FString& NpcName, const FString& Where, TFunction<bool()> Usual = nullptr, bool bUsualFirst = false);
	/** Fenêtre de dialogue générique : texte et options (libellé, action). */
	void ShowDialog(const FString& Who, const FString& Text, const TArray<TPair<FString, TFunction<void()>>>& Options);
	void Choose(int32 Index);
	bool IsDialogOpen() const { return bDialogOpen; }
	const FString& DialogWho() const { return DialogWhoText; }
	const FString& DialogText() const { return DialogBody; }
	const TArray<FString>& DialogOptions() const { return DialogLabels; }
	/** Inventaire (objets donnés par la saga, les coffres, le butin) : identifiant → quantité. */
	TMap<FString, int32> Inventory;
	void Give(const FString& Item, int32 Count = 1);
	/** Messages et récompenses produits par la saga, à afficher par le héros. */
	TArray<FString> PendingMessages;
	int32 PendingGold = 0, PendingXp = 0;

	/** Heure du jour (0-24), utilisée par les conditions « hour_between ». */
	UPROPERTY(BlueprintReadWrite, Category = "Velorne|Saga") float Hour = 12.f;

private:
	TSharedPtr<FVelorneNarrativeState> N;
	bool bDialogOpen = false;
	FString DialogWhoText, DialogBody;
	TArray<FString> DialogLabels;
	TArray<TFunction<void()>> DialogActions;
	void PresentOptions(const FString& Who, const FString& Text, TArray<FString> Labels, TArray<TFunction<void()>> Actions);
};
