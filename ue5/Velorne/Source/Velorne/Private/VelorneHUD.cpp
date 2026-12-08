#include "VelorneHUD.h"
#include "VelorneCharacter.h"
#include "VelorneCombatSubsystem.h"
#include "VelorneDummy.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "VelorneNarrativeSubsystem.h"

void AVelorneHUD::Bar(float X, float Y, float W, float H, float Ratio, const FLinearColor& Color, const FString& Label)
{
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.55f), X - 2.f, Y - 2.f, W + 4.f, H + 4.f);
	DrawRect(Color, X, Y, W * FMath::Clamp(Ratio, 0.f, 1.f), H);
	DrawText(Label, FLinearColor::White, X + 6.f, Y + 1.f, GEngine->GetSmallFont(), 1.f);
}

void AVelorneHUD::DrawHUD()
{
	Super::DrawHUD();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(GetOwningPawn());
	if (!H || !Canvas) return;
	const velorne::HeroState& S = H->GetHeroState();
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	const float X = 30.f, W = 280.f;
	float Y = Canvas->ClipY - 130.f;
	Bar(X, Y, W, 18.f, static_cast<float>(S.Health.Value / S.Health.Max), FLinearColor(0.75f, 0.1f, 0.1f),
		FString::Printf(TEXT("Vie %.0f / %.0f"), S.Health.Value, S.Health.Max));
	Y += 26.f;
	if (C) Bar(X, Y, W, 14.f, C->GetMana() / FMath::Max(1.f, C->GetMaxMana()), FLinearColor(0.15f, 0.35f, 0.9f),
		FString::Printf(TEXT("Mana %.0f / %.0f"), C->GetMana(), C->GetMaxMana()));
	Y += 22.f;
	Bar(X, Y, W, 12.f, static_cast<float>(S.Stamina.Value / S.Stamina.Max), S.Stamina.Exhausted ? FLinearColor(0.4f, 0.4f, 0.4f) : FLinearColor(0.2f, 0.75f, 0.25f),
		S.Stamina.Exhausted ? TEXT("Épuisé") : FString::Printf(TEXT("Endurance %.0f"), S.Stamina.Value));
	Y += 22.f;
	UFont* Font = GEngine->GetSmallFont();
	FString Line = FString::Printf(TEXT("Niveau %d  ·  XP %d  ·  Or %d"), S.Level(), S.Xp, S.Gold);
	if (C)
	{
		const FString Spell = FString::Printf(TEXT("F%d"), H->GetSelectedSlot());
		const float Cd = C->GetCooldown(Spell);
		Line += FString::Printf(TEXT("  ·  Arme : %s  ·  Sort : %s%s"), *C->CurrentStyleName(), *Spell, Cd > 0.f ? *FString::Printf(TEXT(" (%.1f s)"), Cd) : TEXT(""));
	}
	DrawText(Line, FLinearColor::White, X, Y, Font, 1.f);
	// états, garde, vol
	FString Etats;
	for (const auto& E : S.Status.Effects) Etats += FString::Printf(TEXT("%s %.1f s   "), UTF8_TO_TCHAR(E.first.c_str()), E.second);
	if (H->IsGuarding()) Etats += TEXT("Garde   ");
	const FString Vol = H->GetFlightState();
	if (Vol != TEXT("au sol")) Etats += FString::Printf(TEXT("Vol : %s"), *Vol);
	if (!Etats.IsEmpty()) DrawText(Etats, FLinearColor(1.f, 0.85f, 0.4f), X, Canvas->ClipY - 152.f, Font, 1.f);
	// cible verrouillée
	if (AVelorneDummy* T = H->GetLockTarget(); T && C)
	{
		const float Cx = Canvas->ClipX * 0.5f - 150.f;
		Bar(Cx, 24.f, 300.f, 14.f, static_cast<float>(C->GetHp(T->CombatIndex) / FMath::Max(1.0, C->GetMaxHp(T->CombatIndex))), FLinearColor(0.7f, 0.15f, 0.1f),
			FString::Printf(TEXT("Cible  %.0f / %.0f"), C->GetHp(T->CombatIndex), C->GetMaxHp(T->CombatIndex)));
	}
	// messages (les plus récents en bas)
	const TArray<TPair<FString, float>>& M = H->GetMessages();
	float My = Canvas->ClipY * 0.62f;
	for (const TPair<FString, float>& Msg : M)
	{
		const float A = FMath::Clamp(Msg.Value, 0.f, 1.f);
		float Tw = 0.f, Th = 0.f; GetTextSize(Msg.Key, Tw, Th, Font, 1.f);
		DrawText(Msg.Key, FLinearColor(1.f, 1.f, 1.f, A), (Canvas->ClipX - Tw) * 0.5f, My, Font, 1.f);
		My += Th + 4.f;
	}
	// région, invite d'interaction
	const FString Reg = H->GetRegionName();
	if (!Reg.IsEmpty()) DrawText(Reg, FLinearColor(0.9f, 0.85f, 0.7f), Canvas->ClipX - 260.f, 24.f, Font, 1.f);
	const FString Prompt = H->GetInteractPrompt();
	if (!Prompt.IsEmpty()) { float Tw = 0.f, Th = 0.f; GetTextSize(Prompt, Tw, Th, Font, 1.f); DrawText(Prompt, FLinearColor(1.f, 0.95f, 0.6f), (Canvas->ClipX - Tw) * 0.5f, Canvas->ClipY * 0.72f, Font, 1.f); }
	// fenêtre de dialogue (P2DialogueUI)
	if (UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>(); N && N->IsDialogOpen())
	{
		const float Pw = FMath::Min(760.f, Canvas->ClipX - 60.f), Px = (Canvas->ClipX - Pw) * 0.5f;
		TArray<FString> Lines; N->DialogText().ParseIntoArray(Lines, TEXT("\n"), false);
		// coupe les lignes trop longues pour la fenêtre
		TArray<FString> Wrapped;
		for (const FString& L : Lines)
		{
			FString Cur;
			TArray<FString> Words; L.ParseIntoArray(Words, TEXT(" "));
			for (const FString& Wd : Words)
			{
				const FString Try = Cur.IsEmpty() ? Wd : Cur + TEXT(" ") + Wd;
				float Tw = 0.f, Th = 0.f; GetTextSize(Try, Tw, Th, Font, 1.f);
				if (Tw > Pw - 40.f && !Cur.IsEmpty()) { Wrapped.Add(Cur); Cur = Wd; } else Cur = Try;
			}
			Wrapped.Add(Cur);
		}
		const float Lh = 18.f;
		const float Ph = 60.f + Wrapped.Num() * Lh + N->DialogOptions().Num() * 22.f;
		const float Py = Canvas->ClipY - Ph - 170.f;
		DrawRect(FLinearColor(0.03f, 0.03f, 0.05f, 0.88f), Px, Py, Pw, Ph);
		DrawText(N->DialogWho(), FLinearColor(1.f, 0.82f, 0.45f), Px + 20.f, Py + 12.f, Font, 1.1f);
		float Ly = Py + 38.f;
		for (const FString& L : Wrapped) { DrawText(L, FLinearColor::White, Px + 20.f, Ly, Font, 1.f); Ly += Lh; }
		Ly += 6.f;
		for (int32 i = 0; i < N->DialogOptions().Num(); ++i)
		{ DrawText(FString::Printf(TEXT("%d. %s"), i + 1, *N->DialogOptions()[i]), FLinearColor(0.75f, 0.9f, 1.f), Px + 30.f, Ly, Font, 1.f); Ly += 22.f; }
	}
	// mort
	if (S.Dead())
	{
		DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.45f), 0.f, 0.f, Canvas->ClipX, Canvas->ClipY);
		const FString T = FString::Printf(TEXT("Vaincu  —  reprise dans %.0f s"), FMath::Max(0.0, S.RespawnT));
		float Tw = 0.f, Th = 0.f; GetTextSize(T, Tw, Th, GEngine->GetLargeFont(), 1.f);
		DrawText(T, FLinearColor(0.9f, 0.2f, 0.2f), (Canvas->ClipX - Tw) * 0.5f, Canvas->ClipY * 0.4f, GEngine->GetLargeFont(), 1.f);
	}
}
