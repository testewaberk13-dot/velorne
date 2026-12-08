// Personnage non joueur (P2Npc de Godot) : corps provisoire, nom, conversation par la saga (touche G / Entrée).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VelorneNpc.generated.h"

class UStaticMeshComponent;

UCLASS()
class VELORNE_API AVelorneNpc : public AActor
{
	GENERATED_BODY()

public:
	AVelorneNpc();
	UPROPERTY(EditAnywhere, Category = "Velorne") FString NpcName;
	/** Identifiant court (habitants de Brumeval : aldric, borin…) ; vide = dérivé du nom. */
	UPROPERTY(EditAnywhere, Category = "Velorne") FString NpcKey;
	UPROPERTY(EditAnywhere, Category = "Velorne") FString NpcRole;
	UPROPERTY(EditAnywhere, Category = "Velorne") FString Saga;
	UPROPERTY(EditAnywhere, Category = "Velorne") FString Look;
	UPROPERTY(EditAnywhere, Category = "Velorne") FString RegionId;
	/** Nom du lieu pour la formule d'accueil. */
	UPROPERTY(EditAnywhere, Category = "Velorne") FString Where;
	/** Visible et joignable (un habitant endormi chez lui ne l'est pas). */
	bool bShown = true;
	void Talk();
	/** Action propre (tableau des primes, voyageur…) à la place de la conversation de la saga. */
	TFunction<void()> OnTalk;
	/** Routine d'un habitant (vie.json) : à partir de l'heure H, rejoindre le point (cm) et y faire l'action (sleep, work, sit, chat). */
	struct FSched { float Hour; FVector2D Target; FString Action; };
	TArray<FSched> Schedule;
	float WalkSpeed = 130.f;   // cm/s
	FString CurrentAction;
	TArray<FString> Keys() const;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	UPROPERTY(VisibleAnywhere, Category = "Velorne") UStaticMeshComponent* Body;
	UPROPERTY(VisibleAnywhere, Category = "Velorne") UStaticMeshComponent* Head;
};
