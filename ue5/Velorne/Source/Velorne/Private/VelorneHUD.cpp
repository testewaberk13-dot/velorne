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
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "ImageUtils.h"
#include "Misc/Paths.h"
#include "VelorneRace.h"
#include "VelorneCamp.h"
#include "VelorneBindings.h"

namespace
{
	TAutoConsoleVariable<float> CVarHudScale(TEXT("velorne.HudEchelle"), 1.f, TEXT("Échelle du HUD (0,6 à 2)."));
	TAutoConsoleVariable<float> CVarHudText(TEXT("velorne.HudTexte"), 1.f, TEXT("Taille du texte du HUD (0,7 à 2)."));
	TAutoConsoleVariable<float> CVarHudOpacity(TEXT("velorne.HudOpacite"), 0.82f, TEXT("Opacité des panneaux du HUD (0,3 à 1)."));

	const FLinearColor HudGold(0.80f, 0.64f, 0.30f, 1.f);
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
	Frame(X, Y, Size, Size, HudGold, 1.f);
	const float Tw = TextW(Key, 1.f);
	Txt(Key, X + (Size - Tw) * 0.5f, Y + Size * 0.16f, HudGold, 1.f);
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

UTexture2D* AVelorneHUD::Icon(const FString& Name)
{
	if (UTexture2D** T = Icons.Find(Name)) return *T;
	if (MissingIcons.Contains(Name)) return nullptr;
	UTexture2D* T = FImageUtils::ImportFileAsTexture2D(FPaths::ProjectDir() / TEXT("Interface") / (Name + TEXT(".png")));
	if (!T) { MissingIcons.Add(Name); return nullptr; }
	T->Filter = TF_Bilinear;
	Icons.Add(Name, T);
	return T;
}

void AVelorneHUD::Pic(const FString& Name, float X, float Y, float W, float H, const FLinearColor& Tint)
{
	if (UTexture2D* T = Icon(Name)) DrawTexture(T, X, Y, W, H, 0.f, 0.f, 1.f, 1.f, Tint, BLEND_Translucent);
	else DrawRect(FLinearColor(0.1f, 0.1f, 0.14f, 0.8f), X, Y, W, H);
}

void AVelorneHUD::Corners(float X, float Y, float W, float H)
{
	// petits ornements d'angle dorés (fins), comme sur les panneaux des références
	const float L = 10.f * Ui, T = FMath::Max(1.f, Ui);
	for (int32 i = 0; i < 4; ++i)
	{
		const float Cx = (i & 1) ? X + W : X, Cy = (i & 2) ? Y + H : Y, Sx = (i & 1) ? -1.f : 1.f, Sy = (i & 2) ? -1.f : 1.f;
		DrawRect(HudGold, Sx > 0 ? Cx - T : Cx - L, Sy > 0 ? Cy - T : Cy, L + T, T);
		DrawRect(HudGold, Sx > 0 ? Cx - T : Cx, Sy > 0 ? Cy - T : Cy - L, T, L + T);
		DrawRect(HudGold, Cx - 2.f * T + (Sx > 0 ? 2.f * T : 0.f) - T, Cy - 2.f * T + (Sy > 0 ? 2.f * T : 0.f) - T, 3.f * T, 3.f * T);   // petit losange d'angle (carré)
	}
}

void AVelorneHUD::DrawPlayerFrame(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	const velorne::HeroState& S = H->GetHeroState();
	// portrait rond (provisoire), puis niveau et barres (image 4 : barres fines à droite du portrait)
	const float X = 22.f * Ui, Y = 16.f * Ui, Pd = 74.f * Ui;
	Pic(TEXT("portrait_provisoire"), X, Y, Pd, Pd);
	const FString Lv = FString::Printf(TEXT("Nv. %d"), S.Level());
	const float Bx = X + Pd + 10.f * Ui, Bw = 250.f * Ui;
	Txt(Lv, Bx, Y + 2.f * Ui, Mist, 1.05f, true);
	Bar(Bx, Y + 26.f * Ui, Bw, 16.f * Ui, static_cast<float>(S.Health.Value / FMath::Max(1.0, S.Health.Max)), FLinearColor(0.78f, 0.10f, 0.10f), FString::Printf(TEXT("%.0f / %.0f"), S.Health.Value, S.Health.Max));
	float Cy = Y + 46.f * Ui;
	if (C) { Bar(Bx, Cy, Bw, 14.f * Ui, C->GetMana() / FMath::Max(1.f, C->GetMaxMana()), FLinearColor(0.12f, 0.55f, 0.95f), FString::Printf(TEXT("%.0f / %.0f"), C->GetMana(), C->GetMaxMana())); Cy += 18.f * Ui; }
	Bar(Bx, Cy, Bw, 8.f * Ui, static_cast<float>(S.Stamina.Value / FMath::Max(1.0, S.Stamina.Max)), S.Stamina.Exhausted ? FLinearColor(0.4f, 0.4f, 0.4f) : FLinearColor(0.85f, 0.65f, 0.15f), FString());
	Cy += 12.f * Ui;
	const bool bShield = S.ShieldMode && S.StabilityMax > 0.0;
	if (bShield) { Bar(Bx, Cy, Bw, 8.f * Ui, static_cast<float>(S.Stability / S.StabilityMax), FLinearColor(0.85f, 0.7f, 0.3f), FString()); Cy += 12.f * Ui; }
	const bool bLev = S.Lev.Value < S.Lev.Max - 0.5 || H->IsAirborneCombat();
	if (bLev)
	{
		const float Left = H->FlightSecondsLeft();
		const FString Lab = Left >= 0.f ? FString::Printf(TEXT("Vol %.0f  ·  %s  ·  %.0f s"), S.Lev.Value, *H->GetFlightState(), Left) : FString::Printf(TEXT("Vol %.0f / %.0f"), S.Lev.Value, S.Lev.Max);
		Bar(Bx, Cy, Bw, 12.f * Ui, static_cast<float>(S.Lev.Value / FMath::Max(1.0, S.Lev.Max)), (Left >= 0.f && Left < 3.f) ? FLinearColor(1.f, 0.35f, 0.3f) : FLinearColor(0.55f, 0.75f, 1.f), Lab);
		Cy += 16.f * Ui;
	}
	// XP : mince filet doré sous les barres ; points à dépenser
	const double XpMax = static_cast<double>(velorne::Progression::XpToNext(S.Level()));
	const float XpR = XpMax > 0.0 ? static_cast<float>(static_cast<double>(S.Prog.XpInLevel) / XpMax) : 0.f;
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.7f), Bx, Cy + 2.f * Ui, Bw, 3.f * Ui);
	DrawRect(HudGold, Bx, Cy + 2.f * Ui, Bw * FMath::Clamp(XpR, 0.f, 1.f), 3.f * Ui);
	Cy += 10.f * Ui;
	if (S.Prog.AttrPoints > 0) { Txt(FString::Printf(TEXT("+%d point(s) d'attribut  (C)"), S.Prog.AttrPoints), Bx, Cy, HudGold, 0.85f); Cy += 15.f * Ui; }
	// effets actifs, en texte
	for (const auto& E : S.Status.Effects) { Txt(FString::Printf(TEXT("%s  %.1f s"), UTF8_TO_TCHAR(E.first.c_str()), E.second), Bx, Cy, FLinearColor(1.f, 0.85f, 0.4f), 0.85f); Cy += 15.f * Ui; }
	if (H->IsGuarding()) { Txt(TEXT("Garde"), Bx, Cy, FLinearColor(0.75f, 0.9f, 1.f), 0.85f); Cy += 15.f * Ui; }
	const FString Vol = H->GetFlightState();
	if (Vol != TEXT("au sol") && !bLev) { Txt(FString::Printf(TEXT("Vol : %s"), *Vol), Bx, Cy, FLinearColor(0.75f, 0.9f, 1.f), 0.85f); Cy += 15.f * Ui; }
	PlayerFrameBottom = FMath::Max(Cy, Y + Pd);
}

void AVelorneHUD::DrawTracker(AVelorneCharacter* H)
{
	// objectif suivi (image 4) : seul le journal de Brumeval existe comme suivi réel pour l'instant
	AVelorneMonde* M = H->GetMonde();
	if (!M || !M->Life.Data.IsObject()) return;
	const std::vector<std::string> J = M->Life.Journal();
	if (J.size() < 2) return;
	const float X = 22.f * Ui, Y = FMath::Max(PlayerFrameBottom, 100.f * Ui) + 12.f * Ui;
	DrawRect(HudGold, X, Y + 5.f * Ui, 9.f * Ui, 9.f * Ui);   // losange doré de la référence (carré)
	Txt(UTF8_TO_TCHAR(J[0].c_str()), X + 18.f * Ui, Y, HudGold, 1.f);
	Txt(FString(TEXT("▸ ")) + UTF8_TO_TCHAR(J[1].c_str()), X + 18.f * Ui, Y + 19.f * Ui, Mist, 0.9f);
}

void AVelorneHUD::DrawCompass(AVelorneCharacter* H)
{
	// boussole horizontale (image 4) : le nord est la direction -Y du monde, comme sur la carte et la minicarte
	if (!H->Controller) return;
	const float W = 520.f * Ui, Hh = 22.f * Ui, X = (Canvas->ClipX - W) * 0.5f, Y = 12.f * Ui;
	const float Yaw = H->Controller->GetControlRotation().Yaw;
	const float Bearing = FMath::Fmod(Yaw + 90.f + 720.f, 360.f);   // 0 = nord, 90 = est
	DrawRect(FLinearColor(Ink.R, Ink.G, Ink.B, 0.55f * Opacity / 0.82f), X, Y, W, Hh);
	DrawRect(GoldDim, X, Y, W, 1.f); DrawRect(GoldDim, X, Y + Hh - 1.f, W, 1.f);
	const float PxPerDeg = W / 180.f;   // 180° visibles
	auto At = [&](float B) { float D = FMath::Fmod(B - Bearing + 540.f, 360.f) - 180.f; return X + W * 0.5f + D * PxPerDeg; };
	for (int32 D = 0; D < 360; D += 15)
	{
		const float Px = At(static_cast<float>(D));
		if (Px < X + 4.f || Px > X + W - 4.f) continue;
		const bool bCard = D % 90 == 0;
		if (bCard)
		{
			const TCHAR* L = D == 0 ? TEXT("N") : D == 90 ? TEXT("E") : D == 180 ? TEXT("S") : TEXT("O");
			Txt(L, Px - TextW(L, 1.f, true) * 0.5f, Y + 2.f * Ui, D == 0 ? HudGold : Mist, 1.f, true);
		}
		else DrawRect(GoldDim, Px, Y + Hh - 7.f * Ui, 1.f, 5.f * Ui);
	}
	DrawRect(HudGold, X + W * 0.5f - 1.f, Y - 3.f * Ui, 2.f, 5.f * Ui);   // repère central
	// repère vers le lieu connu le plus proche, avec sa distance
	AVelorneMonde* Mo = H->GetMonde();
	if (!Mo) return;
	const FVector P = H->GetActorLocation();
	float Best = 1e12f; const AVelorneMonde::FTravel* Near = nullptr;
	for (const AVelorneMonde::FTravel& T : Mo->Travels()) { const float D = FVector::Dist2D(T.At, P); if (D < Best) { Best = D; Near = &T; } }
	if (!Near) return;
	const float B = FMath::Fmod(FMath::RadiansToDegrees(FMath::Atan2(Near->At.X - P.X, -(Near->At.Y - P.Y))) + 360.f, 360.f);
	const float Px = FMath::Clamp(At(B), X + 8.f, X + W - 8.f);
	DrawRect(HudGold, Px - 4.f * Ui, Y + Hh * 0.5f - 4.f * Ui, 8.f * Ui, 8.f * Ui);
	const FString Ds = FString::Printf(TEXT("%.0f m"), Best / 100.f);
	Txt(Ds, X + (W - TextW(Ds, 0.9f)) * 0.5f, Y + Hh + 3.f * Ui, Mist, 0.9f);
}

void AVelorneHUD::DrawMinimap(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	AVelorneMonde* Mo = H->GetMonde();
	const float Sz = 168.f * Ui;
	const float X = Canvas->ClipX - 22.f * Ui - Sz, Y = 40.f * Ui;
	// nom de la région en bandeau au-dessus (image 4)
	const FString Reg = H->GetRegionName();
	DrawRect(FLinearColor(Ink.R, Ink.G, Ink.B, 0.85f), X, Y - 24.f * Ui, Sz, 22.f * Ui);
	Frame(X, Y - 24.f * Ui, Sz, 22.f * Ui, GoldDim, FMath::Max(1.f, Ui));
	if (!Reg.IsEmpty()) Txt(Reg, X + (Sz - TextW(Reg, 0.95f)) * 0.5f, Y - 21.f * Ui, Mist, 0.95f);
	Panel(X, Y, Sz, Sz, 0.78f);
	Corners(X, Y, Sz, Sz);
	const float Cx = X + Sz * 0.5f, Cy = Y + Sz * 0.5f;
	const float RangeCm = 6000.f;            // 60 m de rayon
	const float K = (Sz * 0.5f - 6.f * Ui) / RangeCm;
	const FVector P = H->GetActorLocation();
	auto Dot = [&](const FVector& W, const FLinearColor& Col, float Size, bool bSquare)
	{
		const float Dx = (W.X - P.X) * K, Dy = (W.Y - P.Y) * K;   // même orientation que la carte du monde : X vers la droite, Y vers le bas
		if (FMath::Abs(Dx) > Sz * 0.5f - 5.f * Ui || FMath::Abs(Dy) > Sz * 0.5f - 5.f * Ui) return;
		DrawRect(Col, Cx + Dx - Size * 0.5f, Cy + Dy - Size * 0.5f, Size, Size);
		if (bSquare) Frame(Cx + Dx - Size * 0.5f - 1.f, Cy + Dy - Size * 0.5f - 1.f, Size + 2.f, Size + 2.f, HudGold, 1.f);
	};
	if (Mo) for (const AVelorneMonde::FTravel& T : Mo->Travels()) Dot(T.At, HudGold, 6.f * Ui, true);
	for (TActorIterator<AVelorneNpc> It(GetWorld()); It; ++It) if (It->bShown) Dot(It->GetActorLocation(), FLinearColor(1.f, 0.88f, 0.4f), 4.f * Ui, false);
	if (C) for (TActorIterator<AVelorneDummy> It(GetWorld()); It; ++It)
	{
		if (It->CombatIndex == INDEX_NONE || C->GetHp(It->CombatIndex) <= 0.0) continue;
		const bool bBoss = Cast<AVelorneBoss>(*It) != nullptr;
		Dot(It->GetActorLocation(), bBoss ? FLinearColor(0.75f, 0.35f, 1.f) : FLinearColor(0.95f, 0.18f, 0.15f), (bBoss ? 7.f : 4.f) * Ui, bBoss);
	}
	const FVector F = H->GetActorForwardVector();
	const FVector2D Dir = FVector2D(F.X, F.Y).GetSafeNormal();
	const FVector2D Side(-Dir.Y, Dir.X);
	const float L = 9.f * Ui, Wd = 5.f * Ui;
	const FVector2D A = FVector2D(Cx, Cy) + Dir * L, B = FVector2D(Cx, Cy) - Dir * L * 0.6f + Side * Wd, D = FVector2D(Cx, Cy) - Dir * L * 0.6f - Side * Wd;
	const FLinearColor Cy2(0.35f, 0.85f, 1.f);
	DrawLine(A.X, A.Y, B.X, B.Y, Cy2, 2.f * Ui); DrawLine(B.X, B.Y, D.X, D.Y, Cy2, 2.f * Ui); DrawLine(D.X, D.Y, A.X, A.Y, Cy2, 2.f * Ui);
	Txt(TEXT("N"), Cx - TextW(TEXT("N"), 0.9f) * 0.5f, Y + 3.f * Ui, HudGold, 0.9f);
	// heure du jeu, sous la minicarte
	if (Mo) { const int32 Hh = static_cast<int32>(Mo->Hour) % 24, Mm = static_cast<int32>((Mo->Hour - FMath::FloorToFloat(Mo->Hour)) * 60.f); const FString Tm = FString::Printf(TEXT("%02d:%02d"), Hh, Mm); DrawRect(HudGold, X + Sz - TextW(Tm, 0.95f) - 18.f * Ui, Y + Sz + 9.f * Ui, 8.f * Ui, 8.f * Ui); Txt(Tm, X + Sz - TextW(Tm, 0.95f), Y + Sz + 5.f * Ui, Mist, 0.95f); }
}

void AVelorneHUD::DrawQuickUse(AVelorneCharacter* H)
{
	// raccourcis d'objets et de race : nombre en réserve, recharge, effets actifs, ordre du compagnon (touches lues dans les commandes réglées)
	const float S = 40.f * Ui;
	float X = Canvas->ClipX * 0.5f - 3.f * (S + 10.f * Ui) * 0.5f, Y = Canvas->ClipY - 150.f * Ui;
	struct FQ { const char* Id; const TCHAR* Label; int32 Count; FLinearColor Col; };
	const velorne::RaceDef* R = velorne::FindRace(H->RaceSt.Id);
	const int32 Other = H->Pack.Count("tonique") + H->Pack.Count("antidote") + H->Pack.Count("elixir_force") + H->Pack.Count("elixir_garde");
	const FQ Q[] = {{"potion", TEXT("Potion"), H->Pack.Count("potion"), FLinearColor(1.f, 0.4f, 0.4f)}, {"ether", TEXT("Éther"), H->Pack.Count("ether"), ArcaneBlue}, {"autre_conso", TEXT("Tonique"), Other, FLinearColor(0.6f, 1.f, 0.7f)}};
	for (const FQ& E : Q)
	{
		Panel(X, Y, S, S, 0.75f);
		Frame(X, Y, S, S, E.Count > 0 ? E.Col : GoldDim, 1.f);
		Txt(E.Label, X + 3.f * Ui, Y + 4.f * Ui, E.Count > 0 ? Mist : GoldDim, 0.62f);
		Txt(FString::Printf(TEXT("x%d"), E.Count), X + 3.f * Ui, Y + 22.f * Ui, E.Count > 0 ? HudGold : GoldDim, 0.85f);
		Badge(BindLabel(H, E.Id, 0).Left(4), X + S - 22.f * Ui, Y - 8.f * Ui, 20.f * Ui);
		X += S + 10.f * Ui;
	}
	X += 10.f * Ui;
	if (R)
	{
		Panel(X, Y, S * 1.6f, S, 0.75f);
		const bool bAct = H->RaceSt.Active(), bCd = H->RaceSt.CdT > 0;
		Frame(X, Y, S * 1.6f, S, bAct ? FLinearColor(0.6f, 1.f, 0.7f) : (bCd ? GoldDim : HudGold), 1.f);
		Txt(UTF8_TO_TCHAR(R->ActiveName.c_str()), X + 3.f * Ui, Y + 4.f * Ui, Mist, 0.62f);
		Txt(bAct ? FString::Printf(TEXT("actif %.0f s"), H->RaceSt.ActiveT) : (bCd ? FString::Printf(TEXT("%.0f s"), H->RaceSt.CdT) : FString(TEXT("prête"))), X + 3.f * Ui, Y + 22.f * Ui, bAct ? FLinearColor(0.6f, 1.f, 0.7f) : (bCd ? GoldDim : HudGold), 0.85f);
		Badge(BindLabel(H, "race", 0).Left(4), X + S * 1.6f - 22.f * Ui, Y - 8.f * Ui, 20.f * Ui);
		X += S * 1.6f + 10.f * Ui;
	}
	float Ty = Y - 20.f * Ui;
	FString Fx;
	if (H->Buff.AtkT > 0) Fx += FString::Printf(TEXT("Force %.0f s   "), H->Buff.AtkT);
	if (H->Buff.DefT > 0) Fx += FString::Printf(TEXT("Garde %.0f s   "), H->Buff.DefT);
	if (H->Buff.InfStaT > 0) Fx += FString::Printf(TEXT("Endurance %.0f s   "), H->Buff.InfStaT);
	if (const velorne::Meal* M = H->Camp.ActiveMeal()) Fx += FString::Printf(TEXT("%s %.0f s   "), UTF8_TO_TCHAR(M->Name.c_str()), H->Camp.MealLeft);
	if (!H->Camp.Comp.empty()) Fx += FString::Printf(TEXT("Compagnon : %s (%s)"), UTF8_TO_TCHAR(H->Camp.Comp.c_str()), UTF8_TO_TCHAR(velorne::OrderName(H->Camp.Ord)));
	if (!Fx.IsEmpty()) Txt(Fx, Canvas->ClipX * 0.5f - TextW(Fx, 0.8f) * 0.5f, Ty, FLinearColor(0.6f, 1.f, 0.7f), 0.8f);
}

void AVelorneHUD::DrawShortcuts(AVelorneCharacter* H)
{
	// bas gauche : Menu, Carte, Quêtes ; bas droite : accès réels (Personnage, Inventaire, Social, Paramètres). Les icônes sont provisoires.
	const float Y = Canvas->ClipY - 36.f * Ui, S = 26.f * Ui;
	struct FS { const TCHAR* Icon; const TCHAR* Key; const TCHAR* Label; };
	static const FS Left[] = {{TEXT("icone_menu"), TEXT("Échap"), TEXT("Menu")}, {TEXT("icone_carte"), TEXT("N"), TEXT("Carte")}, {TEXT("icone_quetes"), TEXT("K"), TEXT("Quêtes")}};   // libellés par défaut ; les touches réglées se lisent dans Paramètres > Commandes
	float X = 22.f * Ui;
	for (const FS& E : Left) { Pic(E.Icon, X, Y, S, S); Txt(E.Label, X + S + 6.f * Ui, Y + 2.f * Ui, Mist, 0.9f); Txt(E.Key, X + S + 6.f * Ui, Y + 15.f * Ui, GoldDim, 0.75f); X += S + 18.f * Ui + FMath::Max(TextW(E.Label, 0.9f), TextW(E.Key, 0.75f)); }
	static const FS Right[] = {{TEXT("icone_perso"), TEXT("C"), TEXT("")}, {TEXT("icone_sac"), TEXT("U"), TEXT("")}, {TEXT("icone_groupe"), TEXT("F4"), TEXT("")}, {TEXT("icone_reglages"), TEXT("F10"), TEXT("")}};
	float Rx = Canvas->ClipX - 22.f * Ui - 4.f * (S + 10.f * Ui);
	for (const FS& E : Right) { Pic(E.Icon, Rx, Y - 6.f * Ui, S, S); Txt(E.Key, Rx + (S - TextW(E.Key, 0.75f)) * 0.5f, Y + S - 4.f * Ui, GoldDim, 0.75f); Rx += S + 10.f * Ui; }
}

static FString IconForFamily(const FString& F)
{
	const FString L = F.ToLower();
	auto Has = [&](const TCHAR* A) { return L.Contains(A); };
	if (Has(TEXT("feu")) || Has(TEXT("phénix")) || Has(TEXT("phenix")) || Has(TEXT("flamme"))) return TEXT("icone_feu");
	if (Has(TEXT("glace")) || Has(TEXT("givre")) || Has(TEXT("léviathan")) || Has(TEXT("leviathan"))) return TEXT("icone_glace");
	if (Has(TEXT("foudre")) || Has(TEXT("éclair")) || Has(TEXT("tonnerre"))) return TEXT("icone_foudre");
	if (Has(TEXT("ombre")) || Has(TEXT("ténèbre")) || Has(TEXT("tenebre")) || Has(TEXT("nyx"))) return TEXT("icone_ombre");
	if (Has(TEXT("lumière")) || Has(TEXT("lumiere")) || Has(TEXT("aube"))) return TEXT("icone_lumiere");
	if (Has(TEXT("vent")) || Has(TEXT("tempête")) || Has(TEXT("tempete"))) return TEXT("icone_vent");
	if (Has(TEXT("nature")) || Has(TEXT("terre")) || Has(TEXT("titan"))) return TEXT("icone_nature");
	return TEXT("icone_arcane");
}

void AVelorneHUD::DrawSkillBar(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	if (!C) return;
	const float Sz = 56.f * Ui, Gap = 6.f * Ui;
	const float Total = 10.f * Sz + 9.f * Gap;
	const float X0 = (Canvas->ClipX - Total) * 0.5f, Y0 = Canvas->ClipY - Sz - 40.f * Ui;
	// socle sombre sous la barre, bordé d'or fin
	DrawRect(FLinearColor(Ink.R, Ink.G, Ink.B, 0.55f), X0 - 12.f * Ui, Y0 - 8.f * Ui, Total + 24.f * Ui, Sz + 34.f * Ui);
	Frame(X0 - 12.f * Ui, Y0 - 8.f * Ui, Total + 24.f * Ui, Sz + 34.f * Ui, GoldDim, FMath::Max(1.f, Ui));
	Corners(X0 - 12.f * Ui, Y0 - 8.f * Ui, Total + 24.f * Ui, Sz + 34.f * Ui);
	if (C->ArsenalEquipped()) Txt(UTF8_TO_TCHAR(C->GetArsenal()->HudLine().c_str()), X0, Y0 - 38.f * Ui, FLinearColor(0.75f, 0.9f, 1.f, 0.9f), 0.85f);
	Txt(FString::Printf(TEXT("Arme : %s"), *C->CurrentStyleName()), X0, Y0 - 22.f * Ui, Mist, 0.9f);
	const FString MagicIcon = H->Magic.IsEmpty() ? FString() : IconForFamily(C->FamilyName(H->Magic));
	if (!H->Magic.IsEmpty()) { const FString M = FString::Printf(TEXT("Magie : %s"), *C->FamilyName(H->Magic)); Txt(M, X0 + Total - TextW(M, 0.9f), Y0 - 22.f * Ui, ArcaneBlue, 0.9f); }
	for (int32 i = 1; i <= 10; ++i)
	{
		const float X = X0 + (i - 1) * (Sz + Gap);
		const FString Id = H->MagicSlots.IsValidIndex(i - 1) ? H->MagicSlots[i - 1] : FString::Printf(TEXT("F%d"), i);
		const float Cd = C->GetCooldown(Id);
		const bool bSel = H->GetSelectedSlot() == i;
		Pic(MagicIcon.IsEmpty() ? TEXT("icone_epee") : *MagicIcon, X, Y0, Sz, Sz);   // icône provisoire : celle de la famille de magie active
		const FString Lbl = Id.Len() > 6 ? Id.Left(6) : Id;
		Txt(Lbl, X + (Sz - TextW(Lbl, 0.75f)) * 0.5f, Y0 + Sz - 15.f * Ui, Mist, 0.75f);
		if (Cd > 0.f)
		{
			DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.65f), X + 2.f, Y0 + 2.f, Sz - 4.f, Sz - 4.f);
			const FString Cs = Cd >= 10.f ? FString::Printf(TEXT("%.0f"), Cd) : FString::Printf(TEXT("%.1f"), Cd);
			Txt(Cs, X + (Sz - TextW(Cs, 1.2f, true)) * 0.5f, Y0 + Sz * 0.3f, FLinearColor(1.f, 0.85f, 0.5f), 1.2f, true);
		}
		if (bSel) Frame(X - 2.f, Y0 - 2.f, Sz + 4.f, Sz + 4.f, HudGold, FMath::Max(2.f, 2.f * Ui));
		// touche sous l'emplacement, dans un petit médaillon (image 4)
		const FString Key = i == 10 ? FString(TEXT("0")) : FString::Printf(TEXT("%d"), i);
		DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.8f), X + Sz * 0.5f - 9.f * Ui, Y0 + Sz + 6.f * Ui, 18.f * Ui, 16.f * Ui);
		Frame(X + Sz * 0.5f - 9.f * Ui, Y0 + Sz + 6.f * Ui, 18.f * Ui, 16.f * Ui, bSel ? HudGold : GoldDim, 1.f);
		Txt(Key, X + (Sz - TextW(Key, 0.8f)) * 0.5f, Y0 + Sz + 7.f * Ui, bSel ? HudGold : Mist, 0.8f);
	}
}

void AVelorneHUD::DrawTarget(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	AVelorneDummy* T = H->GetLockTarget();
	if (!T || !C) return;
	const double Hp = FMath::Max(0.0, C->GetHp(T->CombatIndex)), MaxHpV = FMath::Max(1.0, C->GetMaxHp(T->CombatIndex));
	FString Name = T->DisplayNameText();
	if (Name.IsEmpty()) Name = TEXT("Cible");
	const AVelorneBoss* BossPtr = Cast<AVelorneBoss>(T);
	const bool B = BossPtr != nullptr;
	const float W = (B ? 660.f : 380.f) * Ui, H2 = (B ? 74.f : 50.f) * Ui;
	const float X = (Canvas->ClipX - W) * 0.5f, Y = 62.f * Ui;
	Panel(X, Y, W, H2);
	Corners(X, Y, W, H2);
	Txt(Name, X + (W - TextW(Name, B ? 1.3f : 1.05f, B)) * 0.5f, Y + 6.f * Ui, B ? HudGold : Mist, B ? 1.3f : 1.05f, B);
	const float By = Y + (B ? 34.f : 26.f) * Ui;
	Bar(X + 12.f * Ui, By, W - 24.f * Ui, (B ? 22.f : 16.f) * Ui, static_cast<float>(Hp / MaxHpV), B ? FLinearColor(0.62f, 0.08f, 0.14f) : FLinearColor(0.7f, 0.15f, 0.1f), FString::Printf(TEXT("%.0f / %.0f"), Hp, MaxHpV));
	if (B && BossPtr->CurrentPhase() > 0) Txt(FString::Printf(TEXT("Phase %d"), BossPtr->CurrentPhase()), X + 14.f * Ui, Y + H2 - 18.f * Ui, GoldDim, 0.9f);   // seulement les phases réelles du boss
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
	Txt(N->DialogWho(), Px + 22.f * Ui, Py + 12.f * Ui, HudGold, 1.15f, true);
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

// ─────────────────────────── Écrans plein cadre (lots 2 à 4) ───────────────────────────
// Règle du dossier : aucune donnée fictive. Là où un système n'existe pas encore (objets, économie, serveur), l'écran le dit.

bool AVelorneHUD::Button(const FString& Label, float X, float Y, float W, float H, bool bActive)
{
	const bool bHover = Mx >= X && Mx <= X + W && My >= Y && My <= Y + H;
	DrawRect(bActive ? FLinearColor(0.20f, 0.15f, 0.06f, 0.95f) : FLinearColor(Ink.R, Ink.G, Ink.B, bHover ? 0.98f : 0.85f), X, Y, W, H);
	Frame(X, Y, W, H, (bActive || bHover) ? HudGold : GoldDim, FMath::Max(1.f, Ui));
	Txt(Label, X + (W - TextW(Label, 0.95f)) * 0.5f, Y + (H - 14.f * Tx) * 0.5f, bActive ? HudGold : Mist, 0.95f);
	return bClick && bHover;
}

void AVelorneHUD::OpenScreen(AVelorneCharacter* H, EScreen S)
{
	APlayerController* PC = GetOwningPlayerController();
	if (S == Screen) S = EScreen::None;   // même touche : fermeture
	Screen = S;
	H->bUiOpen = S != EScreen::None;
	if (PC)
	{
		PC->bShowMouseCursor = H->bUiOpen;
		if (H->bUiOpen) { PC->SetInputMode(FInputModeGameAndUI()); } else { PC->SetInputMode(FInputModeGameOnly()); }
	}
}

bool AVelorneHUD::BindPressed(APlayerController* PC, AVelorneCharacter* H, const char* Id) const
{
	for (int32 Dev = 0; Dev < 2; ++Dev)
		for (const std::string& N : H->Binds.Keys(Id, Dev)) { const FKey K(FName(UTF8_TO_TCHAR(N.c_str()))); if (K.IsValid() && PC->WasInputKeyJustPressed(K)) return true; }
	return false;
}

FString AVelorneHUD::BindLabel(AVelorneCharacter* H, const char* Id, int32 Dev) const
{
	const std::string K = H->Binds.Primary(Id, Dev);
	if (K.empty()) return TEXT("—");
	const FKey Key(FName(UTF8_TO_TCHAR(K.c_str())));
	return Key.IsValid() ? Key.GetDisplayName().ToString() : FString(UTF8_TO_TCHAR(K.c_str()));
}

void AVelorneHUD::DrawScreens(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	APlayerController* PC = GetOwningPlayerController();
	if (!PC) return;
	// ouverture par les touches réglées dans Paramètres > Commandes (par défaut Échap, C, U, F3, K, F4, F10 ; manette : Options)
	if (H->PendingScreen != 0)
	{
		const int32 P = H->PendingScreen; H->PendingScreen = 0;
		if (Screen != EScreen::None) OpenScreen(H, Screen);   // referme l'écran ouvert avant d'ouvrir celui demandé
		if (P == 1) { CraftStation = H->PendingStation; CraftSel = 0; bCraftUpgrade = false; OpenScreen(H, EScreen::Craft); }
		else if (P == 2) { SocialTab = 5; OpenScreen(H, EScreen::Social); }
		else if (P == 3) { bCreaInit = false; OpenScreen(H, EScreen::Creation); }
		else if (P == 4) OpenScreen(H, EScreen::Menu);   // lancement du jeu : on arrive sur le menu
	}
	const bool bCapturing = !RemapId.IsEmpty();
	const bool bForcedCreation = Screen == EScreen::Creation && !H->bCreated;   // la création initiale ne se ferme pas avant d'être terminée
	if (!bCapturing && !bForcedCreation && Screen != EScreen::Creation)
	{
		struct FKeyScreen { const char* Id; EScreen S; };
		static const FKeyScreen Keys[] = {{"ecran_menu", EScreen::Menu}, {"ecran_perso", EScreen::Sheet}, {"ecran_sac", EScreen::Inventory}, {"ecran_magie", EScreen::Magic},
			{"ecran_social", EScreen::Social}, {"ecran_reglages", EScreen::Settings}, {"ecran_quetes", EScreen::Quests}};
		if (BindPressed(PC, H, "ecran_menu") && Screen != EScreen::None && Screen != EScreen::Menu) { OpenScreen(H, Screen); return; }   // la touche du menu ferme l'écran ouvert
		if (!H->GetHeroState().Dead())
			for (const FKeyScreen& K : Keys) if (BindPressed(PC, H, K.Id)) { OpenScreen(H, K.S); break; }
	}
	if (Screen == EScreen::None) return;
	// onglets au clavier/manette
	static const EScreen Order[] = {EScreen::Sheet, EScreen::Inventory, EScreen::Magic, EScreen::Quests, EScreen::Social, EScreen::Settings, EScreen::Menu};
	int32 Cur = 0; for (int32 i = 0; i < UE_ARRAY_COUNT(Order); ++i) if (Order[i] == Screen) Cur = i;
	if (!bCapturing && !bForcedCreation && Screen != EScreen::Craft && (PC->WasInputKeyJustPressed(EKeys::PageDown) || PC->WasInputKeyJustPressed(EKeys::Gamepad_RightShoulder))) { Screen = Order[(Cur + 1) % UE_ARRAY_COUNT(Order)]; }
	if (!bCapturing && !bForcedCreation && Screen != EScreen::Craft && (PC->WasInputKeyJustPressed(EKeys::PageUp) || PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftShoulder))) { Screen = Order[(Cur + UE_ARRAY_COUNT(Order) - 1) % UE_ARRAY_COUNT(Order)]; }
	if (!bCapturing && !bForcedCreation && PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Right)) { OpenScreen(H, Screen); return; }   // Rond : fermer
	PC->GetMousePosition(Mx, My);
	bClick = PC->WasInputKeyJustPressed(EKeys::LeftMouseButton) || PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Bottom);

	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.62f), 0.f, 0.f, Canvas->ClipX, Canvas->ClipY);
	const float W = FMath::Min(Canvas->ClipX - 60.f * Ui, 1180.f * Ui), Hh = Canvas->ClipY - 80.f * Ui;
	const float X = (Canvas->ClipX - W) * 0.5f, Y = 40.f * Ui;
	Panel(X, Y, W, Hh, 0.94f);
	struct FTab { const TCHAR* Name; EScreen S; };
	static const FTab Tabs[] = {{TEXT("Personnage"), EScreen::Sheet}, {TEXT("Inventaire"), EScreen::Inventory}, {TEXT("Magies"), EScreen::Magic}, {TEXT("Quêtes"), EScreen::Quests},
		{TEXT("Social"), EScreen::Social}, {TEXT("Paramètres"), EScreen::Settings}, {TEXT("Menu"), EScreen::Menu}};
	const float Tw = (W - 24.f * Ui) / UE_ARRAY_COUNT(Tabs);
	const EScreen Entry = Screen;   // écran affiché au début de l'image : si un bouton l'a fermé ou changé, on ne le rouvre pas
	EScreen Next = Screen;
	for (int32 i = 0; i < UE_ARRAY_COUNT(Tabs); ++i)
		if (Button(Tabs[i].Name, X + 12.f * Ui + i * Tw, Y + 10.f * Ui, Tw - 6.f * Ui, 30.f * Ui, Screen == Tabs[i].S || (Screen == EScreen::Creation && Tabs[i].S == EScreen::Menu))) { if (!bForcedCreation) Next = Tabs[i].S; }
	DrawRect(GoldDim, X + 12.f * Ui, Y + 48.f * Ui, W - 24.f * Ui, 1.f);
	const float Cx = X + 24.f * Ui, Cy = Y + 62.f * Ui, Cw = W - 48.f * Ui;
	switch (Screen)
	{
	case EScreen::Sheet: ScreenSheet(H, Cx, Cy, Cw); break;
	case EScreen::Inventory: ScreenInventory(H, C, Cx, Cy, Cw); break;
	case EScreen::Magic: ScreenMagic(H, C, Cx, Cy, Cw); break;
	case EScreen::Quests: ScreenQuests(H, Cx, Cy, Cw); break;
	case EScreen::Social: ScreenSocial(H, Cx, Cy, Cw); break;
	case EScreen::Settings: ScreenSettings(H, Cx, Cy, Cw); break;
	case EScreen::Menu: ScreenMenu(H, Cx, Cy, Cw); break;
	case EScreen::Creation: ScreenCreation(H, Cx, Cy, Cw); break;
	case EScreen::Craft: ScreenCraft(H, Cx, Cy, Cw); break;
	default: break;
	}
	Txt(FString::Printf(TEXT("%s : fermer   ·   PageHaut/PageBas ou L1/R1 : changer d'onglet   ·   clic ou Croix : choisir"), *BindLabel(H, "ecran_menu", 0)), X + 16.f * Ui, Y + Hh - 22.f * Ui, GoldDim, 0.8f);
	if (Screen == Entry && Next != Entry) Screen = Next;
}

void AVelorneHUD::ScreenSheet(AVelorneCharacter* H, float X, float Y, float W)
{
	velorne::Progression& P = H->GetHeroStateMutable().Prog;
	Txt(FString::Printf(TEXT("Niveau %d / %d"), P.Level, velorne::Progression::MaxLevel), X, Y, HudGold, 1.6f, true);
	const double Need = static_cast<double>(velorne::Progression::XpToNext(P.Level));
	Bar(X, Y + 34.f * Ui, 420.f * Ui, 16.f * Ui, Need > 0.0 ? static_cast<float>(static_cast<double>(P.XpInLevel) / Need) : 1.f, HudGold, FString::Printf(TEXT("XP %lld / %.0f"), P.XpInLevel, Need));
	Txt(FString::Printf(TEXT("Points d'attribut : %d"), P.AttrPoints), X, Y + 62.f * Ui, P.AttrPoints > 0 ? HudGold : Mist, 1.1f);
	Txt(FString::Printf(TEXT("Points de compétence : %d  (aucun n'est encore accordé : rythme à définir)"), P.SkillPoints), X, Y + 84.f * Ui, GoldDim, 0.95f);
	const TCHAR* Names[5] = {TEXT("Force"), TEXT("Magie"), TEXT("Intelligence"), TEXT("Vitalité"), TEXT("Agilité")};
	float Ry = Y + 126.f * Ui;
	for (int32 A = 0; A < 5; ++A)
	{
		const velorne::Attr At = static_cast<velorne::Attr>(A);
		Panel(X, Ry, W * 0.62f, 52.f * Ui, 0.7f);
		Txt(FString::Printf(TEXT("%s   %d"), Names[A], P.Value(At)), X + 14.f * Ui, Ry + 6.f * Ui, Mist, 1.1f, true);
		Txt(FString::Printf(TEXT("%d point(s) investi(s)"), P.Invested[A]), X + 14.f * Ui, Ry + 28.f * Ui, GoldDim, 0.85f);
		if (P.AttrPoints > 0 && P.Invested[A] < velorne::Progression::MaxInvest && Button(TEXT("+ 1"), X + W * 0.62f - 74.f * Ui, Ry + 10.f * Ui, 60.f * Ui, 32.f * Ui))
			H->InvestAttribute(A);
		Ry += 60.f * Ui;
	}
	// statistiques dérivées (réelles, calculées par la progression)
	const float Sx = X + W * 0.66f;
	Panel(Sx, Y + 126.f * Ui, W * 0.34f, 300.f * Ui, 0.7f);
	float Sy = Y + 136.f * Ui;
	auto Line = [&](const FString& S) { Txt(S, Sx + 12.f * Ui, Sy, Mist, 0.95f); Sy += 22.f * Ui; };
	Txt(TEXT("Statistiques"), Sx + 12.f * Ui, Sy, HudGold, 1.1f, true); Sy += 30.f * Ui;
	Line(FString::Printf(TEXT("Vie maximale : %.0f"), P.MaxHp()));
	Line(FString::Printf(TEXT("Endurance maximale : %.0f"), P.MaxStamina()));
	Line(FString::Printf(TEXT("Mana maximal : %.0f"), P.MaxMana()));
	Line(FString::Printf(TEXT("Lévitation maximale : %.0f"), P.MaxLevitation()));
	Line(FString::Printf(TEXT("Dégâts physiques : +%.1f %%"), P.PhysBonus() * 100.0));
	Line(FString::Printf(TEXT("Puissance magique : +%.1f %%"), P.MagBonus() * 100.0));
	Line(FString::Printf(TEXT("Vitesse : +%.1f %%"), P.SpeedBonus() * 100.0));
	Line(FString::Printf(TEXT("Coût d'esquive : −%.1f %%"), P.DodgeCostReduction() * 100.0));
	Line(FString::Printf(TEXT("Parade : +%.1f %%"), P.ParryBonus() * 100.0));
	Line(FString::Printf(TEXT("XP totale reçue : %lld"), P.TotalXp));
}

void AVelorneHUD::ScreenInventory(AVelorneCharacter* H, UVelorneCombatSubsystem* C, float X, float Y, float W)
{
	velorne::Inventory& P = H->Pack;
	auto U = [](const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); };
	auto RarityColor = [](int32 R) {
		static const FLinearColor Col[] = {FLinearColor(0.75f, 0.75f, 0.75f), FLinearColor(0.45f, 0.85f, 0.45f), FLinearColor(0.4f, 0.65f, 1.f), FLinearColor(0.75f, 0.5f, 1.f), FLinearColor(1.f, 0.65f, 0.2f), FLinearColor(1.f, 0.4f, 0.4f)};
		return Col[FMath::Clamp(R - 1, 0, 5)];
	};
	auto Describe = [&](const velorne::Inst& In) {
		const velorne::ItemDef* D = velorne::FindItem(In.Id);
		if (!D) return FString();
		FString T = U(D->Name);
		if (In.Lvl > 0) T += FString::Printf(TEXT(" +%d"), In.Lvl);
		T += FString::Printf(TEXT("  ·  %s"), UTF8_TO_TCHAR(velorne::RarityName(D->Rarity)));
		const double K = 1.0 + 0.1 * In.Lvl;
		if (D->Equipable())
		{
			if (D->BaseDamage > 0) T += FString::Printf(TEXT("  ·  dégâts %.0f"), D->BaseDamage * K);
			if (D->Def > 0) T += FString::Printf(TEXT("  ·  DEF %.0f"), D->Def * K);
			if (D->Mdef > 0) T += FString::Printf(TEXT("  ·  DEF mag. %.0f"), D->Mdef * K);
			if (D->Hp > 0) T += FString::Printf(TEXT("  ·  +%.0f PV"), D->Hp * K);
			if (D->Mp > 0) T += FString::Printf(TEXT("  ·  +%.0f mana"), D->Mp * K);
			if (D->RegenHp > 0) T += FString::Printf(TEXT("  ·  régén. %.1f PV/s"), D->RegenHp * K);
			if (D->RegenMp > 0) T += FString::Printf(TEXT("  ·  régén. %.1f mana/s"), D->RegenMp * K);
		}
		velorne::UseEffect E;
		if (velorne::ConsumableEffect(D->Id, E))
		{
			if (E.HealHpPct > 0) T += FString::Printf(TEXT("  ·  rend %.0f %% des PV"), E.HealHpPct);
			if (E.HealMpPct > 0) T += FString::Printf(TEXT("  ·  rend %.0f %% du mana"), E.HealMpPct);
			if (E.InfStaSec > 0) T += FString::Printf(TEXT("  ·  endurance infinie %.0f s"), E.InfStaSec);
			if (E.AtkSec > 0) T += FString::Printf(TEXT("  ·  attaque +%.0f %% pendant %.0f s"), E.AtkPct * 100.0, E.AtkSec);
			if (E.DefSec > 0) T += FString::Printf(TEXT("  ·  défense +%.0f %% pendant %.0f s"), E.DefPct * 100.0, E.DefSec);
			if (E.CurePoison) T += TEXT("  ·  soigne brûlure, ralentissement, entrave");
		}
		T += FString::Printf(TEXT("  ·  vaut %d or"), velorne::SellPrice(*D));
		return T;
	};
	Txt(TEXT("Inventaire et équipement"), X, Y, HudGold, 1.5f, true);
	Txt(FString::Printf(TEXT("Or : %d   ·   places libres : %d / %d   ·   clic sur un objet du sac : équiper ou utiliser   ·   clic sur un emplacement : retirer"), H->GetHeroState().Gold, P.FreeSlots(), velorne::Inventory::Capacity), X, Y + 32.f * Ui, GoldDim, 0.9f);
	FString Tip;
	float Ry = Y + 64.f * Ui;
	Txt(TEXT("Équipement"), X, Ry, HudGold, 1.f);
	for (int32 i = 0; i < velorne::SlotCount; ++i)
	{
		const float Bx = X + (i % 5) * 150.f * Ui, By = Ry + 26.f * Ui + (i / 5) * 62.f * Ui;
		const velorne::Inst& In = P.Worn[static_cast<size_t>(i)];
		const velorne::ItemDef* D = In.N > 0 ? velorne::FindItem(In.Id) : nullptr;
		const bool bHover = Mx >= Bx && Mx <= Bx + 140.f * Ui && My >= By && My <= By + 54.f * Ui;
		Panel(Bx, By, 140.f * Ui, 54.f * Ui, bHover ? 0.95f : 0.7f);
		if (D) Frame(Bx, By, 140.f * Ui, 54.f * Ui, RarityColor(D->Rarity), FMath::Max(1.f, Ui));
		Txt(U(velorne::SlotName(static_cast<velorne::Slot>(i + 1))), Bx + 8.f * Ui, By + 4.f * Ui, GoldDim, 0.8f);
		Txt(D ? (U(D->Name).Left(16) + (In.Lvl > 0 ? FString::Printf(TEXT(" +%d"), In.Lvl) : FString())) : FString(TEXT("vide")), Bx + 8.f * Ui, By + 26.f * Ui, D ? Mist : GoldDim, 0.85f);
		if (D && bHover) { Tip = Describe(In); if (bClick && P.Unequip(static_cast<velorne::Slot>(i + 1))) H->RefreshEquipment(); }
	}
	const float Rx = X + 5.f * 150.f * Ui + 20.f * Ui;
	Txt(FString::Printf(TEXT("Arme : %s"), C ? *C->CurrentStyleName() : TEXT("—")), Rx, Ry + 26.f * Ui, Mist, 0.95f);
	Txt(H->Magic.IsEmpty() ? FString(TEXT("Magie : aucune")) : FString::Printf(TEXT("Magie : %s"), C ? *C->FamilyName(H->Magic) : TEXT("")), Rx, Ry + 48.f * Ui, ArcaneBlue, 0.95f);
	const velorne::Bonus B = P.Total();
	Txt(FString::Printf(TEXT("Équipement : +%.0f PV · +%.0f mana · DEF %.0f / %.0f · +%.1f %% dégâts"), B.Hp, B.Mp, B.Def, B.Mdef, B.PhysPct), Rx, Ry + 70.f * Ui, GoldDim, 0.85f);
	if (H->Buff.AtkT > 0 || H->Buff.DefT > 0 || H->Buff.InfStaT > 0)
		Txt(FString::Printf(TEXT("Effets actifs : %s%s%s"), H->Buff.AtkT > 0 ? *FString::Printf(TEXT("force %.0f s  "), H->Buff.AtkT) : TEXT(""), H->Buff.DefT > 0 ? *FString::Printf(TEXT("garde %.0f s  "), H->Buff.DefT) : TEXT(""), H->Buff.InfStaT > 0 ? *FString::Printf(TEXT("endurance %.0f s"), H->Buff.InfStaT) : TEXT("")), Rx, Ry + 92.f * Ui, FLinearColor(0.6f, 1.f, 0.7f), 0.85f);
	// sac
	Ry += 160.f * Ui;
	Txt(TEXT("Sac"), X, Ry, HudGold, 1.f);
	const int32 Cols = FMath::Max(8, static_cast<int32>((W - 4.f * Ui) / (66.f * Ui)));
	for (int32 i = 0; i < velorne::Inventory::Capacity; ++i)
	{
		const float Bx = X + (i % Cols) * 66.f * Ui, By = Ry + 26.f * Ui + (i / Cols) * 56.f * Ui;
		if (By > Canvas->ClipY - 150.f * Ui) break;
		const velorne::Inst& St = P.Bag[static_cast<size_t>(i)];
		const bool bHover = Mx >= Bx && Mx <= Bx + 60.f * Ui && My >= By && My <= By + 50.f * Ui;
		Panel(Bx, By, 60.f * Ui, 50.f * Ui, bHover ? 0.95f : 0.55f);
		if (St.N <= 0) continue;
		const velorne::ItemDef* D = velorne::FindItem(St.Id);
		if (!D) continue;
		Frame(Bx, By, 60.f * Ui, 50.f * Ui, RarityColor(D->Rarity), 1.f);
		Txt(U(D->Name).Left(8), Bx + 4.f * Ui, By + 5.f * Ui, Mist, 0.72f);
		if (St.N > 1) Txt(FString::Printf(TEXT("x%d"), St.N), Bx + 4.f * Ui, By + 30.f * Ui, HudGold, 0.85f);
		else if (St.Lvl > 0) Txt(FString::Printf(TEXT("+%d"), St.Lvl), Bx + 4.f * Ui, By + 30.f * Ui, HudGold, 0.85f);
		if (bHover)
		{
			Tip = Describe(St);
			if (bClick)
			{
				velorne::UseEffect E;
				if (D->Equipable()) { if (P.Equip(i)) { H->RefreshEquipment(); if (D->Where == velorne::Slot::Weapon && !D->Style.empty() && C) C->EquipStyle(U(D->Style)); } }
				else if (velorne::ConsumableEffect(D->Id, E)) H->UseItem(U(D->Id));
				else H->AddMessage(TEXT("Matériau ou objet de quête : rien à faire ici (forge et artisanat l'utilisent)"), 2.5f);
			}
		}
	}
	const float Ty = Canvas->ClipY - 130.f * Ui;
	if (!Tip.IsEmpty()) Txt(Tip, X, Ty, FLinearColor(1.f, 0.95f, 0.65f), 0.95f);
	Txt(TEXT("Valeurs de conversion (dégâts d'arme en %, défense en réduction, +10 % par niveau d'amélioration) : propositions, à valider par le créateur."), X, Ty + 24.f * Ui, GoldDim, 0.8f);
}

void AVelorneHUD::ScreenMagic(AVelorneCharacter* H, UVelorneCombatSubsystem* C, float X, float Y, float W)
{
	Txt(TEXT("Magies"), X, Y, HudGold, 1.5f, true);
	const FString Fam = H->Magic.IsEmpty() ? FString(TEXT("aucune")) : (C ? C->FamilyName(H->Magic) : H->Magic);
	Txt(FString::Printf(TEXT("Magie active : %s   ·   palier %d"), *Fam, H->MagicTier), X, Y + 34.f * Ui, ArcaneBlue, 1.15f);
	Txt(TEXT("Une seule magie à la fois. Les Pierres de Nyx : 10 = relance garantie épique, 50 = relance garantie légendaire (accepter ou refuser, jamais de remplacement automatique)."), X, Y + 62.f * Ui, GoldDim, 0.9f);
	Txt(TEXT("Raccourcis des compétences (touches 1 à 0)"), X, Y + 100.f * Ui, HudGold, 1.1f);
	for (int32 i = 1; i <= 10; ++i)
	{
		const FString Id = H->MagicSlots.IsValidIndex(i - 1) ? H->MagicSlots[i - 1] : FString::Printf(TEXT("F%d"), i);
		const float Cd = C ? C->GetCooldown(Id) : 0.f;
		const float Bx = X + ((i - 1) % 5) * (W * 0.19f), By = Y + 132.f * Ui + ((i - 1) / 5) * 70.f * Ui;
		Panel(Bx, By, W * 0.18f, 60.f * Ui, 0.7f);
		Txt(FString::Printf(TEXT("%d  ·  %s"), i % 10, *Id), Bx + 10.f * Ui, By + 8.f * Ui, H->GetSelectedSlot() == i ? HudGold : Mist, 1.f);
		Txt(Cd > 0.f ? FString::Printf(TEXT("recharge %.1f s"), Cd) : FString(TEXT("prête")), Bx + 10.f * Ui, By + 32.f * Ui, Cd > 0.f ? FLinearColor(1.f, 0.85f, 0.5f) : GoldDim, 0.85f);
	}
	Txt(TEXT("Les noms d'affichage des compétences sont à valider par le créateur ; les identifiants ci-dessus sont ceux du jeu."), X, Y + 290.f * Ui, GoldDim, 0.85f);
}

void AVelorneHUD::ScreenQuests(AVelorneCharacter* H, float X, float Y, float W)
{
	Txt(TEXT("Quêtes et journal"), X, Y, HudGold, 1.5f, true);
	AVelorneMonde* M = H->GetMonde();
	if (!M || !M->Life.Data.IsObject()) { Txt(TEXT("Rien à noter pour l'instant."), X, Y + 40.f * Ui, Mist, 1.f); return; }
	float Ry = Y + 40.f * Ui;
	bool bFirst = true;
	for (const std::string& Ln : M->Life.Journal())
	{
		if (Ry > Canvas->ClipY - 130.f * Ui) { Txt(TEXT("…"), X, Ry, GoldDim, 1.f); break; }
		Txt(UTF8_TO_TCHAR(Ln.c_str()), X, Ry, bFirst ? HudGold : Mist, bFirst ? 1.15f : 0.95f);
		Ry += bFirst ? 30.f * Ui : 20.f * Ui; bFirst = false;
	}
}

void AVelorneHUD::ScreenSocial(AVelorneCharacter* H, float X, float Y, float W)
{
	Txt(TEXT("Social et échanges"), X, Y, HudGold, 1.5f, true);
	const TCHAR* Names[] = {TEXT("Groupe"), TEXT("Raid"), TEXT("Guilde"), TEXT("Chat"), TEXT("Échanges"), TEXT("Marchands"), TEXT("Compagnons")};
	const TCHAR* Info[] = {
		TEXT("Aucun groupe : le jeu n'a pas encore de serveur ni de joueurs en ligne. Ce panneau montrera les membres, leur vie et leur rôle."),
		TEXT("Aucun raid : même raison. Ce panneau montrera les groupes du raid, les rôles et les marqueurs."),
		TEXT("Aucune guilde : même raison. Ce panneau montrera le registre, les rangs et le canal de guilde."),
		TEXT(""),
		TEXT("Aucun échange en cours : il faut un autre joueur (serveur). Le sac et l'équipement, eux, fonctionnent (onglet Inventaire)."),
		TEXT(""), TEXT("")};
	const float Bw = (W - 6.f * 8.f * Ui) / 7.f;
	for (int32 i = 0; i < 7; ++i) if (Button(Names[i], X + i * (Bw + 8.f * Ui), Y + 40.f * Ui, Bw, 30.f * Ui, SocialTab == i)) SocialTab = i;
	float Ry = Y + 90.f * Ui;
	if (SocialTab == 5) { ScreenMerchant(H, X, Ry, W); return; }
	if (SocialTab == 6) { ScreenCamp(H, X, Ry, W); return; }
	if (SocialTab != 3) { Txt(Info[SocialTab], X, Ry, Mist, 1.f); return; }
	// chat : seul le journal des messages du jeu est réel (aucun autre joueur)
	Txt(TEXT("Journal des messages du jeu (aucun autre joueur connecté)"), X, Ry, GoldDim, 0.95f);
	Ry += 28.f * Ui;
	const TArray<TPair<FString, float>>& Ms = H->GetMessages();
	if (Ms.Num() == 0) Txt(TEXT("Aucun message récent."), X, Ry, Mist, 1.f);
	for (int32 i = Ms.Num() - 1; i >= 0; --i) { Txt(Ms[i].Key, X, Ry, Mist, 0.95f); Ry += 20.f * Ui; }
}

void AVelorneHUD::ScreenMerchant(AVelorneCharacter* H, float X, float Y, float W)
{
	velorne::Inventory& P = H->Pack;
	auto U = [](const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); };
	int& Gld = H->GetHeroStateMutable().Gold;
	Txt(FString::Printf(TEXT("Boutique de Maëlle   ·   Or : %d   ·   places libres : %d"), Gld, P.FreeSlots()), X, Y, GoldDim, 0.95f);
	float Ry = Y + 28.f * Ui;
	Txt(TEXT("Acheter"), X, Ry, HudGold, 1.1f, true); Txt(TEXT("Vendre (moitié du prix)"), X + W * 0.5f, Ry, HudGold, 1.1f, true);
	float Ay = Ry + 30.f * Ui;
	for (const std::string& Id : H->Shop.Stock)
	{
		const velorne::ItemDef* D = velorne::FindItem(Id);
		if (!D) continue;
		if (Ay > Canvas->ClipY - 130.f * Ui) break;
		Txt(FString::Printf(TEXT("%s  —  %d or"), *U(D->Name), velorne::BasePrice(*D)), X, Ay + 4.f * Ui, Mist, 0.88f);
		if (Button(TEXT("Acheter"), X + W * 0.36f, Ay, 90.f * Ui, 24.f * Ui)) { if (H->Shop.Buy(P, Gld, Id, 1)) H->AddMessage(FString::Printf(TEXT("Acheté : %s"), *U(D->Name)), 2.f); else H->AddMessage(TEXT("Achat impossible (or ou place insuffisants)"), 2.f); }
		Ay += 26.f * Ui;
	}
	float Sy = Ry + 30.f * Ui;
	for (int32 i = 0; i < velorne::Inventory::Capacity; ++i)
	{
		const velorne::Inst& St = P.Bag[static_cast<size_t>(i)];
		if (St.N <= 0) continue;
		const velorne::ItemDef* D = velorne::FindItem(St.Id);
		if (!D) continue;
		if (Sy > Canvas->ClipY - 130.f * Ui) { Txt(TEXT("…"), X + W * 0.5f, Sy, GoldDim, 1.f); break; }
		Txt(FString::Printf(TEXT("%s%s x%d  —  %d or"), *U(D->Name), St.Lvl > 0 ? *FString::Printf(TEXT(" +%d"), St.Lvl) : TEXT(""), St.N, velorne::SellPrice(*D)), X + W * 0.5f, Sy + 4.f * Ui, Mist, 0.88f);
		if (Button(TEXT("Vendre 1"), X + W * 0.5f + W * 0.36f, Sy, 90.f * Ui, 24.f * Ui)) { velorne::Merchant::Sell(P, Gld, i, 1); H->RefreshEquipment(); break; }
		Sy += 26.f * Ui;
	}
}

void AVelorneHUD::ScreenCraft(AVelorneCharacter* H, float X, float Y, float W)
{
	velorne::Inventory& P = H->Pack;
	auto U = [](const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); };
	int& Gld = H->GetHeroStateMutable().Gold;
	const int32 St = FMath::Clamp(CraftStation, 0, 2);
	Txt(FString::Printf(TEXT("%s"), UTF8_TO_TCHAR(velorne::StationName(St))), X, Y, HudGold, 1.5f, true);
	const int32 Lv = H->Craft.Lvl[static_cast<size_t>(St)];
	const double Need = static_cast<double>(velorne::CraftXpForLevel(Lv));
	Bar(X + 380.f * Ui, Y + 6.f * Ui, 300.f * Ui, 16.f * Ui, static_cast<float>(H->Craft.Xp[static_cast<size_t>(St)] / Need), HudGold, FString::Printf(TEXT("Métier niveau %d  ·  XP %d / %.0f"), Lv, H->Craft.Xp[static_cast<size_t>(St)], Need));
	Txt(FString::Printf(TEXT("Or : %d"), Gld), X + W - 120.f * Ui, Y + 4.f * Ui, GoldDim, 1.f);
	const TCHAR* Names[] = {TEXT("Forgeron"), TEXT("Artisan"), TEXT("Alchimiste")};
	for (int32 i = 0; i < 3; ++i) if (Button(Names[i], X + i * 130.f * Ui, Y + 34.f * Ui, 120.f * Ui, 28.f * Ui, St == i)) { CraftStation = i; CraftSel = 0; }
	if (Button(TEXT("Fabriquer"), X + 400.f * Ui, Y + 34.f * Ui, 120.f * Ui, 28.f * Ui, !bCraftUpgrade)) bCraftUpgrade = false;
	if (St == 0 && Button(TEXT("Améliorer"), X + 530.f * Ui, Y + 34.f * Ui, 120.f * Ui, 28.f * Ui, bCraftUpgrade)) bCraftUpgrade = true;
	if (St != 0) bCraftUpgrade = false;
	float Ry = Y + 76.f * Ui;
	FString Msg;
	if (bCraftUpgrade)
	{
		const int32 Disc = 3 * (H->Craft.Lvl[0] - 1);
		Txt(FString::Printf(TEXT("Choisis un objet à améliorer (+1 à chaque palier, jusqu'à +10 selon la rareté). Remise du forgeron : %d %%."), Disc), X, Ry, GoldDim, 0.9f);
		Ry += 26.f * Ui;
		auto Row = [&](int32 Index, const velorne::Inst& In, const FString& Where) {
			const velorne::ItemDef* D = In.N > 0 ? velorne::FindItem(In.Id) : nullptr;
			if (!D || !D->Equipable() || Ry > Canvas->ClipY - 130.f * Ui) return;
			const velorne::UpgradeCost Cst = velorne::UpgradeCostFor(*D, In.Lvl);
			const bool bMax = In.Lvl >= velorne::MaxUp(*D);
			FString L = FString::Printf(TEXT("%s%s  (%s)  +%d / +%d"), *U(D->Name), TEXT(""), *Where, In.Lvl, velorne::MaxUp(*D));
			if (!bMax) { L += FString::Printf(TEXT("   coût : %d or"), Cst.Gold * (100 - Disc) / 100); for (const auto& M : Cst.Mats) { const velorne::ItemDef* Md = velorne::FindItem(M.first); L += FString::Printf(TEXT(" + %s x%d"), Md ? *U(Md->Name) : *U(M.first), M.second); } }
			Txt(L, X, Ry + 4.f * Ui, bMax ? GoldDim : Mist, 0.88f);
			if (!bMax && Button(TEXT("Améliorer"), X + W - 130.f * Ui, Ry, 120.f * Ui, 24.f * Ui)) { FString M2; if (H->UpgradeItem(Index, M2)) H->AddMessage(M2, 2.f); else H->AddMessage(M2, 3.f); }
			Ry += 28.f * Ui;
		};
		for (int32 i = 0; i < velorne::SlotCount; ++i) Row(-1 - i, P.Worn[static_cast<size_t>(i)], TEXT("porté"));
		for (int32 i = 0; i < velorne::Inventory::Capacity; ++i) Row(i, P.Bag[static_cast<size_t>(i)], TEXT("sac"));
		return;
	}
	// liste des recettes du poste
	const float Lw = W * 0.46f;
	TArray<const velorne::Recipe*> List;
	for (const velorne::Recipe& R : velorne::Recipes()) if (R.Station == St) List.Add(&R);
	CraftSel = FMath::Clamp(CraftSel, 0, FMath::Max(0, List.Num() - 1));
	float Ly = Ry;
	for (int32 i = 0; i < List.Num(); ++i)
	{
		const velorne::Recipe& R = *List[i];
		const bool bKnown = H->Craft.Knows(R), bLvl = Lv >= R.Lvl;
		if (Ly > Canvas->ClipY - 130.f * Ui) { Txt(TEXT("…"), X, Ly, GoldDim, 1.f); break; }
		const FLinearColor Col = !bKnown ? GoldDim : (bLvl ? Mist : FLinearColor(0.9f, 0.55f, 0.45f));
		if (Button(FString::Printf(TEXT("%s%s"), *U(R.Name), bKnown ? (bLvl ? TEXT("") : *FString::Printf(TEXT("   (niv. %d)"), R.Lvl)) : TEXT("   (inconnue)")), X, Ly, Lw, 24.f * Ui, CraftSel == i)) CraftSel = i;
		(void)Col;
		Ly += 27.f * Ui;
	}
	if (List.Num() == 0) return;
	const velorne::Recipe& R = *List[CraftSel];
	const float Dx = X + Lw + 24.f * Ui;
	const velorne::ItemDef* Res = velorne::FindItem(R.Result);
	Panel(Dx, Ry, W - Lw - 24.f * Ui, 330.f * Ui, 0.7f);
	float Dy = Ry + 10.f * Ui;
	Txt(FString::Printf(TEXT("%s  x%d"), Res ? *U(Res->Name) : *U(R.Result), R.ResultN), Dx + 12.f * Ui, Dy, HudGold, 1.2f, true); Dy += 30.f * Ui;
	if (Res) { Txt(U(Res->Desc).Left(110), Dx + 12.f * Ui, Dy, Mist, 0.85f); Dy += 24.f * Ui; }
	Txt(FString::Printf(TEXT("Niveau de métier requis : %d   ·   coût : %d or"), R.Lvl, R.Gold), Dx + 12.f * Ui, Dy, Mist, 0.9f); Dy += 24.f * Ui;
	Txt(TEXT("Matériaux :"), Dx + 12.f * Ui, Dy, GoldDim, 0.9f); Dy += 22.f * Ui;
	bool bAll = true;
	for (const auto& M : R.Mats)
	{
		const velorne::ItemDef* Md = velorne::FindItem(M.first);
		const int32 Have = P.Count(M.first), Needn = M.second;
		if (Have < Needn) bAll = false;
		Txt(FString::Printf(TEXT("  %s : %d / %d"), Md ? *U(Md->Name) : *U(M.first), Have, Needn), Dx + 12.f * Ui, Dy, Have >= Needn ? FLinearColor(0.6f, 1.f, 0.7f) : FLinearColor(1.f, 0.55f, 0.5f), 0.9f); Dy += 20.f * Ui;
	}
	if (!H->Craft.Knows(R) && !R.Discover.empty()) { Txt(FString::Printf(TEXT("Recette à découvrir : %s"), *U(R.Discover)), Dx + 12.f * Ui, Dy + 6.f * Ui, GoldDim, 0.85f); Dy += 26.f * Ui; }
	if (Button(TEXT("Fabriquer"), Dx + 12.f * Ui, Ry + 330.f * Ui - 46.f * Ui, 180.f * Ui, 34.f * Ui, bAll && H->Craft.Knows(R) && Lv >= R.Lvl && Gld >= R.Gold)) { FString M2; if (H->CraftRecipe(U(R.Id), M2)) H->AddMessage(M2, 3.f); else H->AddMessage(M2, 3.f); }
	Txt(TEXT("Recettes, niveaux et coûts repris du jeu 3D d'origine ; quelques recettes se découvrent en jeu."), X, Canvas->ClipY - 130.f * Ui, GoldDim, 0.8f);
}

void AVelorneHUD::ScreenCamp(AVelorneCharacter* H, float X, float Y, float W)
{
	auto U = [](const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); };
	Txt(TEXT("Compagnons et camp : en solo, les compagnons ne sont jamais obligatoires. Un seul peut t'accompagner."), X, Y, GoldDim, 0.95f);
	float Ry = Y + 32.f * Ui;
	float Cx = X;
	for (const velorne::CompanionDef& D : velorne::Companions())
	{
		const bool bUnl = H->CompanionUnlocked(U(D.Id));
		const bool bOn = H->Camp.Comp == D.Id;
		Panel(Cx, Ry, W * 0.48f, 150.f * Ui, 0.7f);
		Txt(U(D.Name) + (bOn ? TEXT("  (avec toi)") : TEXT("")), Cx + 12.f * Ui, Ry + 8.f * Ui, bOn ? HudGold : Mist, 1.1f, true);
		Txt(FString::Printf(TEXT("%s  ·  lien : %s (niveau %d / 6)  ·  victoires ensemble : %d"), *U(D.Role), UTF8_TO_TCHAR(velorne::CampState::BondName(H->Camp.Bond(D.Id))), H->Camp.Bond(D.Id), H->Camp.BondXp.count(D.Id) ? H->Camp.BondXp[D.Id] : 0), Cx + 12.f * Ui, Ry + 36.f * Ui, GoldDim, 0.82f);
		Txt(U(D.Desc).Left(120), Cx + 12.f * Ui, Ry + 58.f * Ui, Mist, 0.82f);
		if (!bUnl) Txt(FString::Printf(TEXT("Verrouillé : %s"), *U(D.How)), Cx + 12.f * Ui, Ry + 84.f * Ui, FLinearColor(1.f, 0.7f, 0.5f), 0.82f);
		else if (Button(bOn ? TEXT("Laisser au camp") : TEXT("Emmener"), Cx + 12.f * Ui, Ry + 108.f * Ui, 170.f * Ui, 30.f * Ui, bOn)) { H->Camp.Comp = bOn ? std::string() : D.Id; H->SyncCompanion(); }
		Cx += W * 0.5f;
	}
	Ry += 170.f * Ui;
	Txt(FString::Printf(TEXT("Ordre actuel : %s   ·   touche %s pour changer en jeu"), UTF8_TO_TCHAR(velorne::OrderName(H->Camp.Ord)), *BindLabel(H, "compagnon", 0)), X, Ry, Mist, 0.95f);
	for (int32 i = 0; i < 3; ++i) if (Button(UTF8_TO_TCHAR(velorne::OrderName(static_cast<velorne::Order>(i))), X + 420.f * Ui + i * 130.f * Ui, Ry - 4.f * Ui, 120.f * Ui, 28.f * Ui, static_cast<int32>(H->Camp.Ord) == i)) { H->Camp.Ord = static_cast<velorne::Order>(i); H->SyncCompanion(); }
	Ry += 44.f * Ui;
	Txt(TEXT("Camp"), X, Ry, HudGold, 1.2f, true);
	Ry += 30.f * Ui;
	const bool bDanger = H->DangerNear();
	if (Button(H->Camp.RestLeft > 0 ? *FString::Printf(TEXT("Repos (%.0f s)"), H->Camp.RestLeft) : TEXT("Se reposer (PV et mana au maximum)"), X, Ry, 330.f * Ui, 30.f * Ui)) H->RestAtCamp();
	Txt(bDanger ? TEXT("Des ennemis sont trop proches : repos et cuisine impossibles.") : TEXT("Aucun danger proche."), X + 350.f * Ui, Ry + 6.f * Ui, bDanger ? FLinearColor(1.f, 0.6f, 0.5f) : GoldDim, 0.85f);
	Ry += 44.f * Ui;
	Txt(FString::Printf(TEXT("Cuisine  ·  niveau %d (%d repas préparés)  ·  chaque niveau : durée +10 %%"), H->Camp.CookLevel(), H->Camp.Cooked), X, Ry, HudGold, 1.f);
	if (const velorne::Meal* M = H->Camp.ActiveMeal()) Txt(FString::Printf(TEXT("Repas actif : %s, encore %.0f s"), *U(M->Name), H->Camp.MealLeft), X + W * 0.55f, Ry, FLinearColor(0.6f, 1.f, 0.7f), 0.9f);
	Ry += 28.f * Ui;
	for (const velorne::Meal& M : velorne::Meals())
	{
		FString Need;
		bool bOk = true;
		for (const auto& N : M.Need) { const velorne::ItemDef* D = velorne::FindItem(N.first); const int32 Have = H->Pack.Count(N.first); if (Have < N.second) bOk = false; Need += FString::Printf(TEXT("%s %d/%d  "), D ? *U(D->Name) : *U(N.first), Have, N.second); }
		if (Ry > Canvas->ClipY - 130.f * Ui) break;
		if (Button(U(M.Name), X, Ry, 220.f * Ui, 26.f * Ui, bOk)) H->CookMeal(U(M.Id));
		Txt(U(M.Desc).Left(60) + TEXT("   —   ") + Need, X + 232.f * Ui, Ry + 4.f * Ui, bOk ? Mist : GoldDim, 0.8f);
		Ry += 30.f * Ui;
	}
}

void AVelorneHUD::ScreenControls(AVelorneCharacter* H, float X, float Y, float W)
{
	APlayerController* PC = GetOwningPlayerController();
	Txt(TEXT("Commandes : clique sur une touche, puis appuie sur la nouvelle (clavier, souris ou manette). Échap annule."), X, Y, GoldDim, 0.9f);
	if (!RemapMsg.IsEmpty()) Txt(RemapMsg, X, Y + 22.f * Ui, FLinearColor(1.f, 0.9f, 0.5f), 0.9f);
	// capture : la première touche pressée (hors axes analogiques) après le clic
	if (!RemapId.IsEmpty() && PC && GFrameCounter > RemapFrame)
	{
		if (PC->WasInputKeyJustPressed(EKeys::Escape)) { RemapId.Empty(); RemapMsg = TEXT("Annulé."); }
		else
		{
			TArray<FKey> All; EKeys::GetAllKeys(All);
			for (const FKey& K : All)
			{
				if (!K.IsValid() || K.IsAxis1D() || K.IsAxis2D()) continue;
				if (K == EKeys::AnyKey) continue;
				if (!PC->WasInputKeyJustPressed(K)) continue;
				const int32 Dev = K.IsGamepadKey() ? 1 : 0;
				const std::string Id = TCHAR_TO_UTF8(*RemapId);
				if (Dev != RemapDev) { RemapMsg = Dev ? TEXT("Cette colonne attend une touche de clavier ou de souris.") : TEXT("Cette colonne attend un bouton de manette."); RemapId.Empty(); break; }
				const std::string Swapped = H->Binds.Rebind(Id, Dev, std::string(TCHAR_TO_UTF8(*K.GetFName().ToString())));
				RemapMsg = Swapped.empty() ? FString::Printf(TEXT("%s : %s"), UTF8_TO_TCHAR(velorne::Bindings::Find(Id)->Label.c_str()), *K.GetDisplayName().ToString())
					: FString::Printf(TEXT("%s : %s (échangée avec « %s »)"), UTF8_TO_TCHAR(velorne::Bindings::Find(Id)->Label.c_str()), *K.GetDisplayName().ToString(), UTF8_TO_TCHAR(Swapped.c_str()));
				RemapId.Empty(); H->SaveBindings(); H->ApplyBindings();
				break;
			}
		}
	}
	float Ry = Y + 52.f * Ui;
	if (Button(TEXT("Tout remettre par défaut"), X + W - 260.f * Ui, Y + 40.f * Ui, 250.f * Ui, 28.f * Ui)) { H->Binds.ResetAll(); H->SaveBindings(); H->ApplyBindings(); RemapMsg = TEXT("Commandes par défaut rétablies."); }
	Txt(TEXT("Action"), X, Ry + 16.f * Ui, HudGold, 0.95f); Txt(TEXT("Clavier / souris"), X + W * 0.38f, Ry + 16.f * Ui, HudGold, 0.95f); Txt(TEXT("Manette"), X + W * 0.62f, Ry + 16.f * Ui, HudGold, 0.95f);
	Ry += 44.f * Ui;
	const float RowH = 26.f * Ui;
	const int32 Visible = FMath::Max(4, static_cast<int32>((Canvas->ClipY - 150.f * Ui - Ry) / RowH));
	const TArray<FString> Dummy;
	const auto& Defs = velorne::Bindings::Defaults();
	const int32 Total = static_cast<int32>(Defs.size());
	if (PC) { float Wheel = 0.f; if (PC->WasInputKeyJustPressed(EKeys::MouseScrollDown)) Wheel = 3.f; if (PC->WasInputKeyJustPressed(EKeys::MouseScrollUp)) Wheel = -3.f; ControlsScroll = FMath::Clamp(ControlsScroll + static_cast<int32>(Wheel), 0, FMath::Max(0, Total - Visible)); }
	if (Button(TEXT("▲"), X + W - 44.f * Ui, Ry, 40.f * Ui, 24.f * Ui)) ControlsScroll = FMath::Max(0, ControlsScroll - 5);
	if (Button(TEXT("▼"), X + W - 44.f * Ui, Ry + 28.f * Ui, 40.f * Ui, 24.f * Ui)) ControlsScroll = FMath::Min(FMath::Max(0, Total - Visible), ControlsScroll + 5);
	FString LastGroup;
	for (int32 i = ControlsScroll; i < Total && i < ControlsScroll + Visible; ++i)
	{
		const velorne::BindEntry& E = Defs[static_cast<size_t>(i)];
		const FString G = UTF8_TO_TCHAR(E.Group.c_str());
		Txt(FString::Printf(TEXT("%s  ·  %s"), *G, UTF8_TO_TCHAR(E.Label.c_str())), X, Ry + 4.f * Ui, Mist, 0.85f);
		for (int32 Dev = 0; Dev < 2; ++Dev)
		{
			const bool bSel = RemapId == UTF8_TO_TCHAR(E.Id.c_str()) && RemapDev == Dev;
			const FString L = bSel ? FString(TEXT("… appuie …")) : BindLabel(H, E.Id.c_str(), Dev);
			if (Button(L, X + W * (Dev ? 0.62f : 0.38f), Ry, W * 0.2f, RowH - 2.f * Ui, bSel)) { RemapId = UTF8_TO_TCHAR(E.Id.c_str()); RemapDev = Dev; RemapFrame = GFrameCounter; RemapMsg.Empty(); }
		}
		if (Button(TEXT("↺"), X + W * 0.62f + W * 0.21f, Ry, 36.f * Ui, RowH - 2.f * Ui)) { H->Binds.Reset(E.Id, 0); H->Binds.Reset(E.Id, 1); H->SaveBindings(); H->ApplyBindings(); }
		Ry += RowH;
	}
	Txt(TEXT("Les touches 1 à 0 (sorts), la souris (visée) et le stick gauche/droit ne sont pas modifiables ici."), X, Canvas->ClipY - 125.f * Ui, GoldDim, 0.8f);
}

void AVelorneHUD::ScreenSettings(AVelorneCharacter* H, float X, float Y, float W)
{
	Txt(TEXT("Paramètres"), X, Y, HudGold, 1.5f, true);
	if (Button(TEXT("Interface"), X + 200.f * Ui, Y, 150.f * Ui, 28.f * Ui, SettingsTab == 0)) { SettingsTab = 0; RemapId.Empty(); }
	if (Button(TEXT("Commandes"), X + 360.f * Ui, Y, 150.f * Ui, 28.f * Ui, SettingsTab == 1)) SettingsTab = 1;
	if (SettingsTab == 1) { ScreenControls(H, X, Y + 40.f * Ui, W); return; }
	Txt(TEXT("Interface et accessibilité (valables pour la session ; jamais d'information critique par la seule couleur)"), X, Y + 44.f * Ui, GoldDim, 0.9f);
	struct FRow { const TCHAR* Name; IConsoleVariable* Var; float Step, Min, Max; };
	IConsoleVariable* Vs = IConsoleManager::Get().FindConsoleVariable(TEXT("velorne.HudEchelle"));
	IConsoleVariable* Vt = IConsoleManager::Get().FindConsoleVariable(TEXT("velorne.HudTexte"));
	IConsoleVariable* Vo = IConsoleManager::Get().FindConsoleVariable(TEXT("velorne.HudOpacite"));
	const FRow Rows[] = {{TEXT("Taille de l'interface"), Vs, 0.1f, 0.6f, 2.f}, {TEXT("Taille du texte"), Vt, 0.1f, 0.7f, 2.f}, {TEXT("Opacité des panneaux"), Vo, 0.05f, 0.3f, 1.f}};
	float Ry = Y + 90.f * Ui;
	for (const FRow& R : Rows)
	{
		if (!R.Var) continue;
		const float V = R.Var->GetFloat();
		Txt(R.Name, X, Ry + 6.f * Ui, Mist, 1.f);
		if (Button(TEXT("−"), X + 300.f * Ui, Ry, 40.f * Ui, 30.f * Ui)) R.Var->Set(FMath::Max(R.Min, V - R.Step), ECVF_SetByConsole);
		Txt(FString::Printf(TEXT("%.2f"), V), X + 352.f * Ui, Ry + 6.f * Ui, HudGold, 1.f);
		if (Button(TEXT("+"), X + 420.f * Ui, Ry, 40.f * Ui, 30.f * Ui)) R.Var->Set(FMath::Min(R.Max, V + R.Step), ECVF_SetByConsole);
		Ry += 50.f * Ui;
	}
	Txt(TEXT("Les touches se changent dans l'onglet Commandes (clavier et manette)."), X, Ry + 10.f * Ui, GoldDim, 0.9f);
}

void AVelorneHUD::ScreenMenu(AVelorneCharacter* H, float X, float Y, float W)
{
	Txt(TEXT("Menu"), X, Y, HudGold, 1.5f, true);
	const float Bw = 360.f * Ui, Bh = 40.f * Ui;
	float Ry = Y + 50.f * Ui;
	if (Button(H->GetHeroState().Kills == 0 && H->GetHeroState().Level() <= 1 ? TEXT("Jouer") : TEXT("Reprendre"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Sauvegarder (F5)"), X, Ry, Bw, Bh)) { H->SaveGame(); H->AddMessage(TEXT("Partie sauvegardée"), 3.f); }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Charger la sauvegarde (F9)"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); H->LoadGame(); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Nouvelle partie (F8)"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); H->NewGame(); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Commandes (clavier et manette)"), X, Ry, Bw, Bh)) { SettingsTab = 1; Screen = EScreen::Settings; return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Quitter le jeu"), X, Ry, Bw, Bh)) { if (APlayerController* PC = GetOwningPlayerController()) PC->ConsoleCommand(TEXT("quit")); }
	Txt(TEXT("Sélection de personnage : une seule sauvegarde pour l'instant (pas de comptes ni de serveur). Le personnage se crée au début d'une nouvelle partie."), X, Ry + Bh + 20.f * Ui, GoldDim, 0.9f);
}

void AVelorneHUD::ScreenCreation(AVelorneCharacter* H, float X, float Y, float W)
{
	auto U = [](const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); };
	APlayerController* PC = GetOwningPlayerController();
	if (!bCreaInit) { bCreaInit = true; CreaRace = U(H->RaceSt.Id); bCreaName = false; if (H->HeroName.IsEmpty()) H->HeroName = TEXT("Voyageur"); }
	Txt(TEXT("Création du personnage"), X, Y, HudGold, 1.5f, true);
	// nom : saisie au clavier (lettres, chiffres, espace, retour arrière) ; pas d'accents ni de caractères spéciaux pour l'instant
	Txt(TEXT("Nom :"), X, Y + 44.f * Ui, Mist, 1.f);
	if (Button(H->HeroName.IsEmpty() ? FString(TEXT("(vide)")) : H->HeroName + (bCreaName ? TEXT("|") : TEXT("")), X + 70.f * Ui, Y + 38.f * Ui, 320.f * Ui, 30.f * Ui, bCreaName)) bCreaName = true;
	if (bCreaName && PC)
	{
		if (PC->WasInputKeyJustPressed(EKeys::BackSpace) && H->HeroName.Len() > 0) H->HeroName.LeftChopInline(1, false);
		if (PC->WasInputKeyJustPressed(EKeys::Enter) || PC->WasInputKeyJustPressed(EKeys::Escape)) bCreaName = false;
		if (PC->WasInputKeyJustPressed(EKeys::SpaceBar) && H->HeroName.Len() < 20) H->HeroName += TEXT(" ");
		const bool bShift = PC->IsInputKeyDown(EKeys::LeftShift) || PC->IsInputKeyDown(EKeys::RightShift);
		static const FKey Letters[] = {EKeys::A, EKeys::B, EKeys::C, EKeys::D, EKeys::E, EKeys::F, EKeys::G, EKeys::H, EKeys::I, EKeys::J, EKeys::K, EKeys::L, EKeys::M, EKeys::N, EKeys::O, EKeys::P, EKeys::Q, EKeys::R, EKeys::S, EKeys::T, EKeys::U, EKeys::V, EKeys::W, EKeys::X, EKeys::Y, EKeys::Z};
		for (int32 i = 0; i < 26; ++i)
			if (PC->WasInputKeyJustPressed(Letters[i]) && H->HeroName.Len() < 20)
			{
				const bool bUp = bShift || H->HeroName.IsEmpty() || H->HeroName.EndsWith(TEXT(" "));
				H->HeroName += FString::Chr(static_cast<TCHAR>((bUp ? 'A' : 'a') + i));
			}
	}
	// races
	float Ry = Y + 84.f * Ui;
	const float Cw = W / 5.f;
	const auto& Races = velorne::Races();
	for (int32 i = 0; i < static_cast<int32>(Races.size()); ++i)
		if (Button(U(Races[static_cast<size_t>(i)].Name), X + i * Cw, Ry, Cw - 8.f * Ui, 34.f * Ui, CreaRace == U(Races[static_cast<size_t>(i)].Id))) { CreaRace = U(Races[static_cast<size_t>(i)].Id); H->ChooseRace(CreaRace); }
	Ry += 46.f * Ui;
	const velorne::RaceDef* R = velorne::FindRace(TCHAR_TO_UTF8(*CreaRace));
	if (!R) { Txt(TEXT("Aucune race disponible (races.json introuvable)."), X, Ry, FLinearColor(1.f, 0.6f, 0.5f), 1.f); return; }
	const float Lw = W * 0.55f;
	Panel(X, Ry, Lw, 330.f * Ui, 0.7f);
	float Ly = Ry + 10.f * Ui;
	Txt(U(R->Name), X + 12.f * Ui, Ly, HudGold, 1.3f, true); Ly += 30.f * Ui;
	Txt(U(R->Origin).Left(150), X + 12.f * Ui, Ly, Mist, 0.82f); Ly += 24.f * Ui;
	Txt(TEXT("Traits :"), X + 12.f * Ui, Ly, GoldDim, 0.9f); Ly += 20.f * Ui;
	for (const std::string& T : R->Traits) { Txt(TEXT("•  ") + U(T), X + 20.f * Ui, Ly, FLinearColor(0.6f, 1.f, 0.7f), 0.85f); Ly += 19.f * Ui; }
	for (const std::string& T : R->Weaknesses) { Txt(TEXT("•  ") + U(T), X + 20.f * Ui, Ly, FLinearColor(1.f, 0.6f, 0.5f), 0.85f); Ly += 19.f * Ui; }
	Ly += 6.f * Ui;
	Txt(FString::Printf(TEXT("Capacité active (%s) : %s  ·  recharge %.0f s"), *BindLabel(H, "race", 0), *U(R->ActiveName), R->Cd), X + 12.f * Ui, Ly, HudGold, 0.88f); Ly += 20.f * Ui;
	Txt(U(R->ActiveDesc).Left(130), X + 20.f * Ui, Ly, Mist, 0.82f); Ly += 24.f * Ui;
	FString Res = TEXT("Résistances : ");
	for (const auto& Kv : R->Resist) Res += FString::Printf(TEXT("%s %+.0f %%  "), UTF8_TO_TCHAR(Kv.first.c_str()), Kv.second * 100.0);
	Txt(Res, X + 12.f * Ui, Ly, Mist, 0.82f);
	// apparence (curseurs réels : Genre, Âge, Muscle, Poids, Taille)
	const float Ax = X + Lw + 24.f * Ui;
	Txt(TEXT("Apparence"), Ax, Ry, HudGold, 1.1f, true);
	struct FSl { const TCHAR* Name; float* V; float Lo, Hi; };
	FSl Sl[] = {{TEXT("Genre"), &H->Genre, 0.f, 1.f}, {TEXT("Âge"), &H->Age, 0.f, 1.f}, {TEXT("Muscle"), &H->Muscle, 0.f, 1.f}, {TEXT("Poids"), &H->Poids, 0.f, 1.f}, {TEXT("Taille"), &H->Taille, 0.f, 1.f}};
	float Sy = Ry + 34.f * Ui; bool bChanged = false;
	for (FSl& S : Sl)
	{
		Txt(S.Name, Ax, Sy + 4.f * Ui, Mist, 0.95f);
		if (Button(TEXT("−"), Ax + 90.f * Ui, Sy, 34.f * Ui, 26.f * Ui)) { *S.V = FMath::Max(S.Lo, *S.V - 0.1f); bChanged = true; }
		Bar(Ax + 130.f * Ui, Sy + 5.f * Ui, 160.f * Ui, 16.f * Ui, (*S.V - S.Lo) / (S.Hi - S.Lo), HudGold, FString::Printf(TEXT("%.1f"), *S.V));
		if (Button(TEXT("+"), Ax + 296.f * Ui, Sy, 34.f * Ui, 26.f * Ui)) { *S.V = FMath::Min(S.Hi, *S.V + 0.1f); bChanged = true; }
		Sy += 34.f * Ui;
	}
	if (bChanged) H->ApplyAppearance();
	Txt(TEXT("Le corps est provisoire : l'apparence réelle viendra des modèles de Blender."), Ax, Sy + 6.f * Ui, GoldDim, 0.8f);
	// confirmation
	const float By = Ry + 346.f * Ui;
	Txt(TEXT("La race change vraiment : PV, mana, dégâts, vitesse, défense, XP et capacité active. Choix définitif pour cette partie."), X, By - 4.f * Ui, GoldDim, 0.85f);
	if (Button(H->bCreated ? TEXT("Fermer") : TEXT("Commencer l'aventure"), X, By + 22.f * Ui, 300.f * Ui, 40.f * Ui, true))
	{
		if (H->HeroName.TrimStartAndEnd().IsEmpty()) H->HeroName = TEXT("Voyageur");
		H->ChooseRace(CreaRace); H->FinishCreation(); OpenScreen(H, Screen); return;
	}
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
	DrawTracker(H);
	DrawCompass(H);
	DrawMinimap(H, C);
	DrawShortcuts(H);
	DrawQuickUse(H);
	DrawTarget(H, C);
	DrawSkillBar(H, C);
	DrawNotifications(H);
	DrawPrompt(H);
	DrawDialogue();
	DrawDeath(H);
	DrawScreens(H, C);
}
