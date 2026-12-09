// Interface du héros (équivalent de p1_hud.gd / hud_phase1.gd) : vie, mana, endurance, arme, sort choisi, niveau, or,
// cible verrouillée, état du vol, messages, écran de mort. Dessinée dans le code (aucun fichier .uasset).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "VelorneHUD.generated.h"

UCLASS()
class VELORNE_API AVelorneHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	void DrawWorldMap(class AVelorneCharacter* H);
	void DrawJournal(class AVelorneCharacter* H);
	void Bar(float X, float Y, float W, float H, float Ratio, const FLinearColor& Color, const FString& Label);
};
