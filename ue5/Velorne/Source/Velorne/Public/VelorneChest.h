// Coffre (jeu3d / RegionNode) : s'ouvre une seule fois (touche G / Entrée), donne son contenu (or et objets).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneChest.generated.h"

class UStaticMeshComponent;

UCLASS()
class VELORNE_API AVelorneChest : public AActor
{
	GENERATED_BODY()

public:
	AVelorneChest();
	UPROPERTY(EditAnywhere, Category = "Velorne") FString ChestId;
	UPROPERTY(EditAnywhere, Category = "Velorne") TArray<FString> Items;
	bool IsOpened() const;
	/** Ouvre le coffre : renvoie le texte du contenu (vide s'il était déjà ouvert). */
	FString Open();
	/** Condition d'accès (arme cachée) : renvoie le texte du refus, ou vide si le coffre peut s'ouvrir. */
	TFunction<FString()> Gate;
	FString DisplayLabel;

protected:
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere, Category = "Velorne") UStaticMeshComponent* Box;
};
