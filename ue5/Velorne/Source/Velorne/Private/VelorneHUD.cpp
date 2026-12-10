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
#include "VelorneBossActor.h"
#include "VelorneNpc.h"
#include "EngineUtils.h"
#include "HAL/IConsoleManager.h"

namespace
{
	TAutoConsoleVariable<float> CVarHudScale(TEXT("velorne.HudEchelle"), 1.f, TEXT("Échelle du HUD (0,6 à 2)."));
	TAutoConsoleVariable<float> CVarHudText(TEXT("velorne.HudTexte"), 1.f, TEXT("Taille du texte du HUD (0,7 à 2)."));
	TAutoConsoleVariable<float> CVarHudOpacity(TEXT("velorne.HudOpacite"), 0.82f, TEXT("Opacité des panneaux du HUD (0,3 à 1)."));

	const FLinearColor Gold(0.80f, 0.64f, 0.30f, 1.f);
	const FLinearColor GoldDim(0.55f, 0.43f, 0.20f, 1.f);
	const FLinearColor Ink(0.035f, 0.04f, 0.055f, 1.f);
	const FLinearColor Mist(0.86f, 0.88f, 0.92f, 1.f);
	const FLinearColor ArcaneBlue(0.38f, 0.62f, 1.f, 1.f);
}

void AVelorneHUD::Panel(float X, float Y, float W, float H, float Alpha)
{
	if (Alpha < 0.f) Alpha = Opacity;
	DrawRect(FLinearColor(Ink.R, Ink.G, Ink.B, Alpha), X, Y, W, H);
	Frame(X, Y, W, H, GoldDim, FMath::Max(1.f, Ui));
}

void AVelorneHUD::Frame(float X, float Y, float W, float H, const FLinearColor& Color, float Thick)
{
	DrawRect(Color, X, Y, W, Thick);
	DrawRect(Color, X, Y + H - Thick, W, Thick);
	DrawRect(Color, X, Y, Thick, H);
	DrawRect(Color, X + W - Thick, Y, Thick, H);
}

float AVelorneHUD::TextW(const FString& S, float Scale, bool bMedium)
{
	float Tw = 0.f, Th = 0.f;
	GetTextSize(S, Tw, Th, bMedium ? GEngine->GetMediumFont() : GEngine->GetSmallFont(), Scale * Tx);
	return Tw;
}

void AVelorneHUD::Txt(const FString& S, float X, float Y, const FLinearColor& Color, float Scale, bool bMedium)
{
	UFont* F = bMedium ? GEngine->GetMediumFont() : GEngine->GetSmallFont();
	DrawText(S, FLinearColor(0.f, 0.f, 0.f, Color.A * 0.85f), X + 1.f, Y + 1.f, F, Scale * Tx);   // ombre : lisible sur tous les fonds
	DrawText(S, Color, X, Y, F, Scale * Tx);
}

void AVelorneHUD::Badge(const FString& Key, float X, float Y, float Size)
{
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.75f), X, Y, Size, Size);
	Frame(X, Y, Size, Size, Gold, 1.f);
	const float Tw = TextW(Key, 1.f);
	Txt(Key, X + (Size - Tw) * 0.5f, Y + Size * 0.16f, Gold, 1.f);
}

void AVelorneHUD::Bar(float X, float Y, float W, float H, float Ratio, const FLinearColor& Color, const FString& Label)
{
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.70f), X, Y, W, H);
	const float R = FMath::Clamp(Ratio, 0.f, 1.f);
	DrawRect(Color, X, Y, W * R, H);
	DrawRect(FLinearColor(1.f, 1.f, 1.f, 0.14f), X, Y, W * R, FMath::Max(1.f, H * 0.35f));   // reflet
	Frame(X, Y, W, H, GoldDim, 1.f);
	if (!Label.IsEmpty()) Txt(Label, X + 6.f * Ui, Y + (H - 11.f * Tx) * 0.5f - 1.f, Mist, 0.9f);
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

void AVelorneHUD::DrawPlayerFrame(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	const velorne::HeroState& S = H->GetHeroState();
	const float X = 24.f * Ui, Y = 20.f * Ui, W = 350.f * Ui;
	const float Bw = W - 74.f * Ui;
	float Ph = 104.f * Ui;
	const bool bShield = S.ShieldMode && S.StabilityMax > 0.0;
	const bool bLev = S.Lev.Value < S.Lev.Max - 0.5 || H->IsAirborneCombat();
	if (bShield) Ph += 14.f * Ui;
	if (bLev) Ph += 16.f * Ui;
	Panel(X, Y, W, Ph);
	// niveau
	const float Bx = X + 10.f * Ui, By = Y + 10.f * Ui, Bs = 52.f * Ui;
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.7f), Bx, By, Bs, Bs);
	Frame(Bx, By, Bs, Bs, Gold, FMath::Max(1.f, Ui));
	const FString Lv = FString::Printf(TEXT("%d"), S.Level());
	Txt(TEXT("Niv."), Bx + (Bs - TextW(TEXT("Niv."), 0.8f)) * 0.5f, By + 5.f * Ui, GoldDim, 0.8f);
	Txt(Lv, Bx + (Bs - TextW(Lv, 1.5f, true)) * 0.5f, By + 20.f * Ui, Gold, 1.5f, true);
	// barres
	const float Cx = X + 72.f * Ui;
	float Cy = Y + 10.f * Ui;
	Bar(Cx, Cy, Bw, 20.f * Ui, static_cast<float>(S.Health.Value / FMath::Max(1.0, S.Health.Max)), FLinearColor(0.72f, 0.10f, 0.10f), FString::Printf(TEXT("Vie  %.0f / %.0f"), S.Health.Value, S.Health.Max));
	Cy += 26.f * Ui;
	if (C) Bar(Cx, Cy, Bw, 16.f * Ui, C->GetMana() / FMath::Max(1.f, C->GetMaxMana()), FLinearColor(0.16f, 0.36f, 0.92f), FString::Printf(TEXT("Mana  %.0f / %.0f"), C->GetMana(), C->GetMaxMana()));
	Cy += 22.f * Ui;
	Bar(Cx, Cy, Bw, 12.f * Ui, static_cast<float>(S.Stamina.Value / FMath::Max(1.0, S.Stamina.Max)), S.Stamina.Exhausted ? FLinearColor(0.4f, 0.4f, 0.4f) : FLinearColor(0.20f, 0.72f, 0.28f),
		S.Stamina.Exhausted ? TEXT("Épuisé") : FString::Printf(TEXT("Endurance  %.0f"), S.Stamina.Value));
	Cy += 18.f * Ui;
	if (bShield) { Bar(Cx, Cy, Bw, 10.f * Ui, static_cast<float>(S.Stability / S.StabilityMax), FLinearColor(0.85f, 0.70f, 0.30f), FString::Printf(TEXT("Stabilité  %.0f"), S.Stability)); Cy += 14.f * Ui; }
	if (bLev)
	{
		// énergie aérienne : affichée en vol ou quand elle n'est pas pleine ; temps de vol restant, rouge sous 3 s (le texte reste lisible sans la couleur)
		const float Left = H->FlightSecondsLeft();
		const FString Lab = Left >= 0.f ? FString::Printf(TEXT("Vol  %.0f / %.0f  ·  %s  ·  %.0f s"), S.Lev.Value, S.Lev.Max, *H->GetFlightState(), Left) : FString::Printf(TEXT("Vol  %.0f / %.0f"), S.Lev.Value, S.Lev.Max);
		Bar(Cx, Cy, Bw, 12.f * Ui, static_cast<float>(S.Lev.Value / FMath::Max(1.0, S.Lev.Max)), (Left >= 0.f && Left < 3.f) ? FLinearColor(1.f, 0.35f, 0.3f) : FLinearColor(0.55f, 0.75f, 1.f), Lab);
		Cy += 16.f * Ui;
	}
	// expérience (barre fine au bas du cadre) et points à dépenser
	const double XpMax = static_cast<double>(velorne::Progression::XpToNext(S.Level()));
	const float XpR = XpMax > 0.0 ? static_cast<float>(static_cast<double>(S.Prog.XpInLevel) / XpMax) : 0.f;
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.7f), X + 6.f * Ui, Y + Ph - 10.f * Ui, W - 12.f * Ui, 4.f * Ui);
	DrawRect(Gold, X + 6.f * Ui, Y + Ph - 10.f * Ui, (W - 12.f * Ui) * FMath::Clamp(XpR, 0.f, 1.f), 4.f * Ui);
	Txt(FString::Printf(TEXT("XP %.0f %%"), XpR * 100.f), Bx, By + Bs + 4.f * Ui, GoldDim, 0.8f);
	if (S.Prog.AttrPoints > 0) Txt(FString::Printf(TEXT("+%d point(s) d'attribut"), S.Prog.AttrPoints), Cx, Y + Ph - 24.f * Ui, Gold, 0.85f);
	// effets actifs : nom et durée en texte (jamais la couleur seule)
	float Ey = Y + Ph + 6.f * Ui;
	for (const auto& E : S.Status.Effects)
	{
		Txt(FString::Printf(TEXT("%s  %.1f s"), UTF8_TO_TCHAR(E.first.c_str()), E.second), X + 4.f * Ui, Ey, FLinearColor(1.f, 0.85f, 0.4f), 0.85f);
		Ey += 15.f * Ui;
	}
	if (H->IsGuarding()) { Txt(TEXT("Garde"), X + 4.f * Ui, Ey, FLinearColor(0.75f, 0.9f, 1.f), 0.85f); Ey += 15.f * Ui; }
	const FString Vol = H->GetFlightState();
	if (Vol != TEXT("au sol") && !bLev) Txt(FString::Printf(TEXT("Vol : %s"), *Vol), X + 4.f * Ui, Ey, FLinearColor(0.75f, 0.9f, 1.f), 0.85f);
}

void AVelorneHUD::DrawMinimap(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	AVelorneMonde* Mo = H->GetMonde();
	const float Sz = 168.f * Ui;
	const float X = Canvas->ClipX - 24.f * Ui - Sz, Y = 20.f * Ui;
	Panel(X, Y, Sz, Sz, 0.78f);
	const float Cx = X + Sz * 0.5f, Cy = Y + Sz * 0.5f;
	const float RangeCm = 6000.f;            // 60 m de rayon
	const float K = (Sz * 0.5f - 6.f * Ui) / RangeCm;
	const FVector P = H->GetActorLocation();
	auto Dot = [&](const FVector& W, const FLinearColor& Col, float Size, bool bSquare)
	{
		const float Dx = (W.X - P.X) * K, Dy = (W.Y - P.Y) * K;   // même orientation que la carte du monde : X vers la droite, Y vers le bas
		if (FMath::Abs(Dx) > Sz * 0.5f - 5.f * Ui || FMath::Abs(Dy) > Sz * 0.5f - 5.f * Ui) return;
		DrawRect(Col, Cx + Dx - Size * 0.5f, Cy + Dy - Size * 0.5f, Size, Size);
		if (bSquare) Frame(Cx + Dx - Size * 0.5f - 1.f, Cy + Dy - Size * 0.5f - 1.f, Size + 2.f, Size + 2.f, Gold, 1.f);
	};
	if (Mo) for (const AVelorneMonde::FTravel& T : Mo->Travels()) Dot(T.At, Gold, 6.f * Ui, true);   // villes et relais : lieux déjà connus
	for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It) if (It->bShown) Dot(It->GetActorLocation(), FLinearColor(1.f, 0.88f, 0.4f), 4.f * Ui, false);
	if (C) for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It)
	{
		if (It->CombatIndex == INDEX_NONE || C->GetHp(It->CombatIndex) <= 0.0) continue;
		const bool bBoss = Cast<AVelorneBoss>(*It) != nullptr;
		Dot(It->GetActorLocation(), bBoss ? FLinearColor(0.75f, 0.35f, 1.f) : FLinearColor(0.95f, 0.18f, 0.15f), (bBoss ? 7.f : 4.f) * Ui, bBoss);
	}
	// flèche du joueur (sa direction)
	const FVector F = H->GetActorForwardVector();
	const FVector2D Dir = FVector2D(F.X, F.Y).GetSafeNormal();
	const FVector2D Side(-Dir.Y, Dir.X);
	const float L = 9.f * Ui, Wd = 5.f * Ui;
	const FVector2D A = FVector2D(Cx, Cy) + Dir * L, B = FVector2D(Cx, Cy) - Dir * L * 0.6f + Side * Wd, D = FVector2D(Cx, Cy) - Dir * L * 0.6f - Side * Wd;
	DrawLine(A.X, A.Y, B.X, B.Y, FLinearColor::White, 2.f * Ui); DrawLine(B.X, B.Y, D.X, D.Y, FLinearColor::White, 2.f * Ui); DrawLine(D.X, D.Y, A.X, A.Y, FLinearColor::White, 2.f * Ui);
	Txt(TEXT("N"), Cx - TextW(TEXT("N"), 0.9f) * 0.5f, Y + 3.f * Ui, Gold, 0.9f);   // haut de la minicarte = haut de la carte du monde
	// région et heure
	const FString Reg = H->GetRegionName();
	float Ty = Y + Sz + 6.f * Ui;
	if (!Reg.IsEmpty()) { Txt(Reg, X + Sz - TextW(Reg, 0.95f), Ty, FLinearColor(0.9f, 0.85f, 0.7f), 0.95f); Ty += 16.f * Ui; }
	if (Mo) { const int32 Hh = static_cast<int32>(Mo->Hour) % 24, Mm = static_cast<int32>((Mo->Hour - FMath::FloorToFloat(Mo->Hour)) * 60.f); const FString Tm = FString::Printf(TEXT("%02d:%02d"), Hh, Mm); Txt(Tm, X + Sz - TextW(Tm, 0.9f), Ty, GoldDim, 0.9f); }
}

void AVelorneHUD::DrawSkillBar(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	if (!C) return;
	const float Sz = 52.f * Ui, Gap = 6.f * Ui;
	const float Total = 10.f * Sz + 9.f * Gap;
	const float X0 = (Canvas->ClipX - Total) * 0.5f, Y0 = Canvas->ClipY - Sz - 28.f * Ui;
	// ligne d'arsenal (famille, maîtrise, posture, élan…) au-dessus, discrète
	if (C->ArsenalEquipped()) Txt(UTF8_TO_TCHAR(C->GetArsenal()->HudLine().c_str()), X0, Y0 - 38.f * Ui, FLinearColor(0.75f, 0.9f, 1.f, 0.9f), 0.85f);
	Txt(FString::Printf(TEXT("Arme : %s"), *C->CurrentStyleName()), X0, Y0 - 20.f * Ui, Mist, 0.9f);
	if (!H->Magic.IsEmpty()) { const FString M = FString::Printf(TEXT("Magie : %s"), *C->FamilyName(H->Magic)); Txt(M, X0 + Total - TextW(M, 0.9f), Y0 - 20.f * Ui, ArcaneBlue, 0.9f); }
	for (int32 i = 1; i <= 10; ++i)
	{
		const float X = X0 + (i - 1) * (Sz + Gap);
		const FString Id = H->MagicSlots.IsValidIndex(i - 1) ? H->MagicSlots[i - 1] : FString::Printf(TEXT("F%d"), i);
		const float Cd = C->GetCooldown(Id);
		const bool bSel = H->GetSelectedSlot() == i;
		Panel(X, Y0, Sz, Sz, 0.85f);
		const FString Lbl = Id.Len() > 5 ? Id.Left(5) : Id;
		Txt(Lbl, X + (Sz - TextW(Lbl, 0.9f)) * 0.5f, Y0 + Sz * 0.36f, Mist, 0.9f);
		if (Cd > 0.f)
		{
			DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.62f), X + 1.f, Y0 + 1.f, Sz - 2.f, Sz - 2.f);
			const FString Cs = Cd >= 10.f ? FString::Printf(TEXT("%.0f"), Cd) : FString::Printf(TEXT("%.1f"), Cd);   // la recharge s'écrit : jamais la couleur seule
			Txt(Cs, X + (Sz - TextW(Cs, 1.2f, true)) * 0.5f, Y0 + Sz * 0.3f, FLinearColor(1.f, 0.85f, 0.5f), 1.2f, true);
		}
		if (bSel) Frame(X - 1.f, Y0 - 1.f, Sz + 2.f, Sz + 2.f, Gold, FMath::Max(2.f, 2.f * Ui));
		Txt(i == 10 ? TEXT("0") : FString::Printf(TEXT("%d"), i), X + 4.f * Ui, Y0 + 2.f * Ui, bSel ? Gold : GoldDim, 0.85f);
	}
}

void AVelorneHUD::DrawTarget(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	AVelorneDummy* T = H->GetLockTarget();
	if (!T || !C) return;
	const double Hp = FMath::Max(0.0, C->GetHp(T->CombatIndex)), Mx = FMath::Max(1.0, C->GetMaxHp(T->CombatIndex));
	FString Name = T->DisplayNameText();
	if (Name.IsEmpty()) Name = TEXT("Cible");
	const AVelorneBoss* B = Cast<AVelorneBoss>(T);
	const float W = (B ? 660.f : 380.f) * Ui, H2 = (B ? 74.f : 50.f) * Ui;
	const float X = (Canvas->ClipX - W) * 0.5f, Y = 18.f * Ui;
	Panel(X, Y, W, H2);
	Txt(Name, X + (W - TextW(Name, B ? 1.3f : 1.05f, B)) * 0.5f, Y + 6.f * Ui, B ? Gold : Mist, B ? 1.3f : 1.05f, B);
	const float By = Y + (B ? 34.f : 26.f) * Ui;
	Bar(X + 12.f * Ui, By, W - 24.f * Ui, (B ? 22.f : 16.f) * Ui, static_cast<float>(Hp / Mx), B ? FLinearColor(0.62f, 0.08f, 0.14f) : FLinearColor(0.7f, 0.15f, 0.1f), FString::Printf(TEXT("%.0f / %.0f"), Hp, Mx));
	if (B && B->CurrentPhase() > 0) Txt(FString::Printf(TEXT("Phase %d"), B->CurrentPhase()), X + 14.f * Ui, Y + H2 - 18.f * Ui, GoldDim, 0.9f);   // seulement les phases réelles du boss
}

void AVelorneHUD::DrawNotifications(AVelorneCharacter* H)
{
	// notifications non urgentes : en bas à droite, hors du centre (le combat reste lisible)
	const TArray<TPair<FString, float>>& M = H->GetMessages();
	const float Right = Canvas->ClipX - 24.f * Ui;
	float Y = Canvas->ClipY - 150.f * Ui;
	for (int32 i = M.Num() - 1; i >= 0; --i)
	{
		const float A = FMath::Clamp(M[i].Value, 0.f, 1.f);
		const float Tw = TextW(M[i].Key, 0.95f);
		Y -= 22.f * Ui;
		DrawRect(FLinearColor(Ink.R, Ink.G, Ink.B, 0.6f * A), Right - Tw - 20.f * Ui, Y - 2.f * Ui, Tw + 20.f * Ui, 20.f * Ui);
		Txt(M[i].Key, Right - Tw - 10.f * Ui, Y, FLinearColor(1.f, 1.f, 1.f, A), 0.95f);
		if (Y < Canvas->ClipY * 0.35f) break;
	}
}

void AVelorneHUD::DrawPrompt(AVelorneCharacter* H)
{
	const FString Prompt = H->GetInteractPrompt();
	if (Prompt.IsEmpty()) return;
	FString Key, Text = Prompt;
	int32 Sep = INDEX_NONE;
	if (Prompt.FindChar(TEXT(':'), Sep) && Sep > 0 && Sep <= 6) { Key = Prompt.Left(Sep).TrimStartAndEnd(); Text = Prompt.Mid(Sep + 1).TrimStartAndEnd(); }   // « G : parler à … »
	const float Bs = 26.f * Ui, Tw = TextW(Text, 1.f);
	const float W = (Key.IsEmpty() ? 0.f : Bs + 10.f * Ui) + Tw + 24.f * Ui;
	const float X = (Canvas->ClipX - W) * 0.5f, Y = Canvas->ClipY * 0.70f;
	Panel(X, Y, W, Bs + 14.f * Ui, 0.7f);
	float Tx0 = X + 12.f * Ui;
	if (!Key.IsEmpty()) { Badge(Key, Tx0, Y + 7.f * Ui, Bs); Tx0 += Bs + 10.f * Ui; }
	Txt(Text, Tx0, Y + 10.f * Ui, FLinearColor(1.f, 0.95f, 0.65f), 1.f);
}

void AVelorneHUD::DrawDialogue()
{
	UVelorneNarrativeSubsystem* N = GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>();
	if (!N || !N->IsDialogOpen()) return;
	const float Pw = FMath::Min(820.f * Ui, Canvas->ClipX - 60.f), Px = (Canvas->ClipX - Pw) * 0.5f;
	TArray<FString> Lines; N->DialogText().ParseIntoArray(Lines, TEXT("\n"), false);
	TArray<FString> Wrapped;
	for (const FString& L : Lines)
	{
		FString Cur;
		TArray<FString> Words; L.ParseIntoArray(Words, TEXT(" "));
		for (const FString& Wd : Words)
		{
			const FString Try = Cur.IsEmpty() ? Wd : Cur + TEXT(" ") + Wd;
			if (TextW(Try, 1.f) > Pw - 48.f * Ui && !Cur.IsEmpty()) { Wrapped.Add(Cur); Cur = Wd; } else Cur = Try;
		}
		Wrapped.Add(Cur);
	}
	const float Lh = 19.f * Ui * Tx, Oh = 26.f * Ui * Tx;
	const float Ph = 64.f * Ui + Wrapped.Num() * Lh + N->DialogOptions().Num() * Oh;
	const float Py = Canvas->ClipY - Ph - 120.f * Ui;
	Panel(Px, Py, Pw, Ph, 0.9f);
	Txt(N->DialogWho(), Px + 22.f * Ui, Py + 12.f * Ui, Gold, 1.15f, true);
	DrawRect(GoldDim, Px + 22.f * Ui, Py + 38.f * Ui, Pw - 44.f * Ui, 1.f);
	float Ly = Py + 48.f * Ui;
	for (const FString& L : Wrapped) { Txt(L, Px + 24.f * Ui, Ly, Mist, 1.f); Ly += Lh; }
	Ly += 8.f * Ui;
	for (int32 i = 0; i < N->DialogOptions().Num(); ++i)
	{
		Badge(FString::Printf(TEXT("%d"), i + 1), Px + 24.f * Ui, Ly - 2.f * Ui, 20.f * Ui);
		Txt(N->DialogOptions()[i], Px + 54.f * Ui, Ly, FLinearColor(0.75f, 0.9f, 1.f), 1.f);
		Ly += Oh;
	}
}

void AVelorneHUD::DrawDeath(AVelorneCharacter* H)
{
	const velorne::HeroState& S = H->GetHeroState();
	if (!S.Dead()) return;
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.55f), 0.f, 0.f, Canvas->ClipX, Canvas->ClipY);
	const FString T = TEXT("Vaincu");
	const FString Sub = FString::Printf(TEXT("Reprise dans %.0f s"), FMath::Max(0.0, S.RespawnT));   // seule règle réelle : le compte à rebours de reprise
	const float Y = Canvas->ClipY * 0.38f;
	Txt(T, (Canvas->ClipX - TextW(T, 2.2f, true)) * 0.5f, Y, FLinearColor(0.85f, 0.2f, 0.2f), 2.2f, true);
	Txt(Sub, (Canvas->ClipX - TextW(Sub, 1.2f)) * 0.5f, Y + 52.f * Ui, Mist, 1.2f);
}

void AVelorneHUD::DrawHUD()
{
	Super::DrawHUD();
	AVelorneCharacter* H = Cast<AVelorneCharacter>(GetOwningPawn());
	if (!H || !Canvas) return;
	Ui = FMath::Clamp(Canvas->ClipY / 1080.f, 0.6f, 2.f) * FMath::Clamp(CVarHudScale.GetValueOnGameThread(), 0.6f, 2.f);
	Tx = FMath::Clamp(CVarHudText.GetValueOnGameThread(), 0.7f, 2.f) * FMath::Clamp(Canvas->ClipY / 1080.f, 0.8f, 1.6f) * 1.15f;
	Opacity = FMath::Clamp(CVarHudOpacity.GetValueOnGameThread(), 0.3f, 1.f);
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
			Bar(Canvas->ClipX * 0.5f - 160.f * Ui, 96.f * Ui, 320.f * Ui, 16.f * Ui, static_cast<float>(Mo->Sea.Air / Mo->Sea.AirMax), FLinearColor(0.7f, 0.9f, 1.f),
				FString::Printf(TEXT("Air %.0f s — profondeur %.0f m"), Mo->Sea.Air, Mo->Sea.Depth));
		}
		else if (Mo->Sea.OnBoat)
			Bar(Canvas->ClipX * 0.5f - 160.f * Ui, 96.f * Ui, 320.f * Ui, 16.f * Ui, static_cast<float>(Mo->Sea.BoatHp / 100.0), FLinearColor(0.6f, 0.45f, 0.25f),
				FString::Printf(TEXT("Coque %.0f / 100%s"), Mo->Sea.BoatHp, Mo->Sea.Surf.Storm ? TEXT(" — tempête") : TEXT("")));
	}
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	DrawPlayerFrame(H, C);
	DrawMinimap(H, C);
	DrawTarget(H, C);
	DrawSkillBar(H, C);
	DrawNotifications(H);
	DrawPrompt(H);
	DrawDialogue();
	DrawDeath(H);
}
