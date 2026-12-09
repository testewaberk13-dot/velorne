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
#include "VelorneMonde.h"
#include "VelorneArsenal.h"

void AVelorneHUD::Bar(float X, float Y, float W, float H, float Ratio, const FLinearColor& Color, const FString& Label)
{
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.55f), X - 2.f, Y - 2.f, W + 4.f, H + 4.f);
	DrawRect(Color, X, Y, W * FMath::Clamp(Ratio, 0.f, 1.f), H);
	DrawText(Label, FLinearColor::White, X + 6.f, Y + 1.f, GEngine->GetSmallFont(), 1.f);
}

void AVelorneHUD::DrawJournal(AVelorneCharacter* H)
{
	AVelorneMonde* M = H->GetMonde();
	UFont* Font = GEngine->GetSmallFont();
	const float W = FMath::Min(Canvas->ClipX - 40.f, 760.f), X = (Canvas->ClipX - W) * 0.5f;
	float Y = 60.f;
	DrawRect(FLinearColor(0.05f, 0.04f, 0.03f, 0.88f), X - 14.f, Y - 12.f, W + 28.f, Canvas->ClipY - 2.f * Y + 24.f);
	if (!M || !M->Life.Data.IsObject()) { DrawText(TEXT("Journal de Brumeval (K pour fermer) : rien à noter pour l'instant."), FLinearColor::White, X, Y, Font, 1.f); return; }
	bool bFirst = true;
	for (const std::string& Ln : M->Life.Journal())
	{
		const FString T(UTF8_TO_TCHAR(Ln.c_str()));
		DrawText(bFirst ? T + TEXT("   (K pour fermer)") : T, bFirst ? FLinearColor(1.f, 0.85f, 0.4f) : FLinearColor(0.95f, 0.92f, 0.85f), X, Y, Font, bFirst ? 1.3f : 1.f);
		Y += bFirst ? 30.f : 20.f; bFirst = false;
	}
}

void AVelorneHUD::DrawWorldMap(AVelorneCharacter* H)
{
	AVelorneMonde* M = H->GetMonde();
	if (!M || M->Geo.MapW <= 0.0) return;
	const float Top = 44.f, Left = 24.f;
	const float K = FMath::Min((Canvas->ClipX - 2.f * Left) / static_cast<float>(M->Geo.MapW), (Canvas->ClipY - Top - 70.f) / static_cast<float>(M->Geo.MapH));
	UFont* Font = GEngine->GetSmallFont();
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.78f), 0.f, 0.f, Canvas->ClipX, Canvas->ClipY);
	DrawText(TEXT("Carte de Vélorne (N pour fermer)"), FLinearColor::White, Left, 12.f, Font, 1.4f);
	const FVector HP = H->GetActorLocation();
	const FString Here(UTF8_TO_TCHAR(M->Geo.RegionAt(velorne::P2{HP.X / 100.0, HP.Y / 100.0}).c_str()));
	for (const velorne::GeoRegion& R : M->Geo.Regions)
	{
		const bool bHere = UTF8_TO_TCHAR(R.Id.c_str()) == Here;
		const float X = Left + static_cast<float>(R.X0) * K, Y = Top + static_cast<float>(R.Y0) * K, W = static_cast<float>(R.X1 - R.X0) * K, Ht = static_cast<float>(R.Y1 - R.Y0) * K;
		DrawRect(bHere ? FLinearColor(0.35f, 0.5f, 0.3f, 0.95f) : FLinearColor(0.25f, 0.32f, 0.25f, 0.9f), X, Y, W, Ht);
		DrawLine(X, Y, X + W, Y, FLinearColor(0.1f, 0.1f, 0.1f)); DrawLine(X, Y, X, Y + Ht, FLinearColor(0.1f, 0.1f, 0.1f));
		DrawText(UTF8_TO_TCHAR(R.Name.c_str()), FLinearColor(1.f, 1.f, 0.9f), X + 4.f, Y + 3.f, Font, 0.9f);
	}
	auto Pt = [&](double X, double Y) { return FVector2D(Left + X * K, Top + Y * K); };
	for (const velorne::RoadNet::Road& Rd : M->Net.Roads)
		for (size_t i = 0; i + 1 < Rd.Pts.size(); ++i)
		{ const FVector2D A = Pt(Rd.Pts[i].X, Rd.Pts[i].Y), B = Pt(Rd.Pts[i + 1].X, Rd.Pts[i + 1].Y); DrawLine(A.X, A.Y, B.X, B.Y, FLinearColor(0.78f, 0.66f, 0.45f), FMath::Max(1.5f, static_cast<float>(Rd.W) * K)); }
	const FLinearColor Cols[5] = {FLinearColor(1.f, 0.82f, 0.3f), FLinearColor(1.f, 0.55f, 0.25f), FLinearColor(0.75f, 0.75f, 0.82f), FLinearColor(0.95f, 0.95f, 0.95f), FLinearColor(0.6f, 0.45f, 0.85f)};
	int32 Ci = 0;
	for (const velorne::NamedRoute& NR : M->Named.Built)
	{
		const FLinearColor C = Cols[Ci++ % 5];
		for (const velorne::NamedLeg& L : NR.Legs)
			for (size_t i = 0; i + 1 < L.Path.size(); ++i)
			{ if (!L.Road && (i % 2)) continue; const FVector2D A = Pt(L.Path[i].X, L.Path[i].Y), B = Pt(L.Path[i + 1].X, L.Path[i + 1].Y); DrawLine(A.X, A.Y, B.X, B.Y, C, 3.f); }
	}
	for (const velorne::GeoPassage& P : M->Geo.Passages)
	{
		const FVector2D A = P.Axis == "x" ? Pt(P.At, P.From) : Pt(P.From, P.At), B = P.Axis == "x" ? Pt(P.At, P.To) : Pt(P.To, P.At);
		DrawLine(A.X, A.Y, B.X, B.Y, P.Gate ? FLinearColor(1.f, 0.4f, 0.3f) : FLinearColor(1.f, 0.85f, 0.4f), 3.f);
	}
	for (const velorne::GeoTravel& T : M->Geo.Travel) { const FVector2D A = Pt(T.X, T.Y); DrawRect(FLinearColor(0.55f, 0.8f, 1.f), A.X - 2.5f, A.Y - 2.5f, 5.f, 5.f); }
	const FVector2D Me = Pt(HP.X / 100.0, HP.Y / 100.0); DrawRect(FLinearColor::White, Me.X - 4.f, Me.Y - 4.f, 8.f, 8.f);
	const float Ly = Top + static_cast<float>(M->Geo.MapH) * K + 8.f;
	DrawText(TEXT("bleu : destination de voyage   jaune : passage   rouge : porte   beige : chemin   blanc : toi"), FLinearColor(0.9f, 0.9f, 0.9f), Left, Ly, Font, 1.f);
	DrawText(TEXT("Routes : Royale (or), Caravanes d'Arkhan (orange), Métaux (gris), Sel (blanc), Souterrains (violet) ; pointillés : piste"), FLinearColor(0.9f, 0.9f, 0.9f), Left, Ly + 16.f, Font, 1.f);
}

void AVelorneHUD::DrawHUD()
{
	Super::DrawHUD();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(GetOwningPawn());
	if (!H || !Canvas) return;
	if (H->bMapOpen) { DrawWorldMap(H); return; }
	if (H->bJournalOpen) DrawJournal(H);
	// obscurité des mines (0 à 3) : jamais totalement illisible
	if (AVelorneMonde* Mo = H->GetMonde())
	{
		const int32 Dk = Mo->MineDarkness();
		if (Dk > 0) DrawRect(FLinearColor(0.f, 0.f, 0.f, Dk == 1 ? 0.25f : Dk == 2 ? 0.45f : 0.65f), 0.f, 0.f, Canvas->ClipX, Canvas->ClipY);
		// sous l'eau : teinte selon la profondeur et réserve d'air ; en mer : coque du bateau
		if (Mo->IsUnderwater())
		{
			const float K = FMath::Clamp(static_cast<float>(Mo->Sea.Depth / 60.0), 0.f, 1.f);
			DrawRect(FLinearColor(0.05f, 0.25f * (1.f - K) + 0.03f, 0.35f, 0.25f + 0.35f * K), 0.f, 0.f, Canvas->ClipX, Canvas->ClipY);
			Bar(Canvas->ClipX * 0.5f - 140.f, 40.f, 280.f, 14.f, static_cast<float>(Mo->Sea.Air / Mo->Sea.AirMax), FLinearColor(0.7f, 0.9f, 1.f),
				FString::Printf(TEXT("Air %.0f s — profondeur %.0f m"), Mo->Sea.Air, Mo->Sea.Depth));
		}
		else if (Mo->Sea.OnBoat)
			Bar(Canvas->ClipX * 0.5f - 140.f, 40.f, 280.f, 14.f, static_cast<float>(Mo->Sea.BoatHp / 100.0), FLinearColor(0.6f, 0.45f, 0.25f),
				FString::Printf(TEXT("Coque %.0f / 100%s"), Mo->Sea.BoatHp, Mo->Sea.Surf.Storm ? TEXT(" — tempête") : TEXT("")));
	}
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
	if (S.ShieldMode && S.StabilityMax > 0.0)   // bouclier : stabilité défensive, à droite de l'endurance
		Bar(X + W + 12.f, Y, 180.f, 12.f, static_cast<float>(S.Stability / S.StabilityMax), FLinearColor(0.85f, 0.7f, 0.3f), FString::Printf(TEXT("Stabilité %.0f"), S.Stability));
	Y += 22.f;
	if (S.Lev.Value < S.Lev.Max - 0.5 || H->IsAirborneCombat())   // énergie de lévitation (énergie aérienne) : affichée en vol ou quand elle n'est pas pleine
	{
		// combat aérien : temps de vol restant au rythme actuel, pour anticiper la redescente (rouge sous 3 s)
		const float Left = H->FlightSecondsLeft();
		const FString Lab = Left >= 0.f ? FString::Printf(TEXT("Énergie aérienne %.0f / %.0f  ·  %s  ·  %.0f s"), S.Lev.Value, S.Lev.Max, *H->GetFlightState(), Left)
			: FString::Printf(TEXT("Énergie aérienne %.0f / %.0f"), S.Lev.Value, S.Lev.Max);
		Bar(X, Y, W, 10.f, static_cast<float>(S.Lev.Value / S.Lev.Max), (Left >= 0.f && Left < 3.f) ? FLinearColor(1.f, 0.35f, 0.3f) : FLinearColor(0.55f, 0.75f, 1.f), Lab);
		Y += 18.f;
	}
	UFont* Font = GEngine->GetSmallFont();
	FString Line = FString::Printf(TEXT("Niveau %d  ·  XP %lld / %lld%s  ·  Or %d"), S.Level(), S.Prog.XpInLevel, velorne::Progression::XpToNext(S.Level()), S.Prog.AttrPoints > 0 ? *FString::Printf(TEXT("  ·  %d point(s) : touche I"), S.Prog.AttrPoints) : TEXT(""), S.Gold);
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
	// arsenal : famille, maîtrise, prise, posture, élan, rythme, charge, riposte, technique (touche L : menu Armes)
	if (C && C->ArsenalEquipped())
		DrawText(UTF8_TO_TCHAR(C->GetArsenal()->HudLine().c_str()), FLinearColor(0.75f, 0.9f, 1.f), X, Canvas->ClipY - 172.f, Font, 1.f);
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
