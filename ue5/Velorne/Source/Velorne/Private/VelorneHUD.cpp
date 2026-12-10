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
		DrawRect(Gold, Sx > 0 ? Cx - T : Cx - L, Sy > 0 ? Cy - T : Cy, L + T, T);
		DrawRect(Gold, Sx > 0 ? Cx - T : Cx, Sy > 0 ? Cy - T : Cy - L, T, L + T);
		DrawRect(Gold, Cx - 2.f * T + (Sx > 0 ? 2.f * T : 0.f) - T, Cy - 2.f * T + (Sy > 0 ? 2.f * T : 0.f) - T, 3.f * T, 3.f * T);   // petit losange d'angle (carré)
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
	DrawRect(Gold, Bx, Cy + 2.f * Ui, Bw * FMath::Clamp(XpR, 0.f, 1.f), 3.f * Ui);
	Cy += 10.f * Ui;
	if (S.Prog.AttrPoints > 0) { Txt(FString::Printf(TEXT("+%d point(s) d'attribut  (C)"), S.Prog.AttrPoints), Bx, Cy, Gold, 0.85f); Cy += 15.f * Ui; }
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
	DrawRect(Gold, X, Y + 5.f * Ui, 9.f * Ui, 9.f * Ui);   // losange doré de la référence (carré)
	Txt(UTF8_TO_TCHAR(J[0].c_str()), X + 18.f * Ui, Y, Gold, 1.f);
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
			Txt(L, Px - TextW(L, 1.f, true) * 0.5f, Y + 2.f * Ui, D == 0 ? Gold : Mist, 1.f, true);
		}
		else DrawRect(GoldDim, Px, Y + Hh - 7.f * Ui, 1.f, 5.f * Ui);
	}
	DrawRect(Gold, X + W * 0.5f - 1.f, Y - 3.f * Ui, 2.f, 5.f * Ui);   // repère central
	// repère vers le lieu connu le plus proche, avec sa distance
	AVelorneMonde* Mo = H->GetMonde();
	if (!Mo) return;
	const FVector P = H->GetActorLocation();
	float Best = 1e12f; const AVelorneMonde::FTravel* Near = nullptr;
	for (const AVelorneMonde::FTravel& T : Mo->Travels()) { const float D = FVector::Dist2D(T.At, P); if (D < Best) { Best = D; Near = &T; } }
	if (!Near) return;
	const float B = FMath::Fmod(FMath::RadiansToDegrees(FMath::Atan2(Near->At.X - P.X, -(Near->At.Y - P.Y))) + 360.f, 360.f);
	const float Px = FMath::Clamp(At(B), X + 8.f, X + W - 8.f);
	DrawRect(Gold, Px - 4.f * Ui, Y + Hh * 0.5f - 4.f * Ui, 8.f * Ui, 8.f * Ui);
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
		if (bSquare) Frame(Cx + Dx - Size * 0.5f - 1.f, Cy + Dy - Size * 0.5f - 1.f, Size + 2.f, Size + 2.f, Gold, 1.f);
	};
	if (Mo) for (const AVelorneMonde::FTravel& T : Mo->Travels()) Dot(T.At, Gold, 6.f * Ui, true);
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
	Txt(TEXT("N"), Cx - TextW(TEXT("N"), 0.9f) * 0.5f, Y + 3.f * Ui, Gold, 0.9f);
	// heure du jeu, sous la minicarte
	if (Mo) { const int32 Hh = static_cast<int32>(Mo->Hour) % 24, Mm = static_cast<int32>((Mo->Hour - FMath::FloorToFloat(Mo->Hour)) * 60.f); const FString Tm = FString::Printf(TEXT("%02d:%02d"), Hh, Mm); DrawRect(Gold, X + Sz - TextW(Tm, 0.95f) - 18.f * Ui, Y + Sz + 9.f * Ui, 8.f * Ui, 8.f * Ui); Txt(Tm, X + Sz - TextW(Tm, 0.95f), Y + Sz + 5.f * Ui, Mist, 0.95f); }
}

void AVelorneHUD::DrawShortcuts(AVelorneCharacter* H)
{
	// bas gauche : Menu, Carte, Quêtes ; bas droite : accès réels (Personnage, Inventaire, Social, Paramètres). Les icônes sont provisoires.
	const float Y = Canvas->ClipY - 36.f * Ui, S = 26.f * Ui;
	struct FS { const TCHAR* Icon; const TCHAR* Key; const TCHAR* Label; };
	static const FS Left[] = {{TEXT("icone_menu"), TEXT("Échap"), TEXT("Menu")}, {TEXT("icone_carte"), TEXT("N"), TEXT("Carte")}, {TEXT("icone_quetes"), TEXT("K"), TEXT("Quêtes")}};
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
		if (bSel) Frame(X - 2.f, Y0 - 2.f, Sz + 4.f, Sz + 4.f, Gold, FMath::Max(2.f, 2.f * Ui));
		// touche sous l'emplacement, dans un petit médaillon (image 4)
		const FString Key = i == 10 ? FString(TEXT("0")) : FString::Printf(TEXT("%d"), i);
		DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.8f), X + Sz * 0.5f - 9.f * Ui, Y0 + Sz + 6.f * Ui, 18.f * Ui, 16.f * Ui);
		Frame(X + Sz * 0.5f - 9.f * Ui, Y0 + Sz + 6.f * Ui, 18.f * Ui, 16.f * Ui, bSel ? Gold : GoldDim, 1.f);
		Txt(Key, X + (Sz - TextW(Key, 0.8f)) * 0.5f, Y0 + Sz + 7.f * Ui, bSel ? Gold : Mist, 0.8f);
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
	const float X = (Canvas->ClipX - W) * 0.5f, Y = 62.f * Ui;
	Panel(X, Y, W, H2);
	Corners(X, Y, W, H2);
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

// ─────────────────────────── Écrans plein cadre (lots 2 à 4) ───────────────────────────
// Règle du dossier : aucune donnée fictive. Là où un système n'existe pas encore (objets, économie, serveur), l'écran le dit.

bool AVelorneHUD::Button(const FString& Label, float X, float Y, float W, float H, bool bActive)
{
	const bool bHover = Mx >= X && Mx <= X + W && My >= Y && My <= Y + H;
	DrawRect(bActive ? FLinearColor(0.20f, 0.15f, 0.06f, 0.95f) : FLinearColor(Ink.R, Ink.G, Ink.B, bHover ? 0.98f : 0.85f), X, Y, W, H);
	Frame(X, Y, W, H, (bActive || bHover) ? Gold : GoldDim, FMath::Max(1.f, Ui));
	Txt(Label, X + (W - TextW(Label, 0.95f)) * 0.5f, Y + (H - 14.f * Tx) * 0.5f, bActive ? Gold : Mist, 0.95f);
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

void AVelorneHUD::DrawScreens(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	APlayerController* PC = GetOwningPlayerController();
	if (!PC) return;
	// ouverture par touches ; les manettes utilisent Options (menu), L1/R1 (onglets)
	struct FKeyScreen { FKey Key; EScreen S; };
	static const FKeyScreen Keys[] = {
		{EKeys::Escape, EScreen::Menu}, {EKeys::Gamepad_Special_Right, EScreen::Menu},
		{EKeys::C, EScreen::Sheet}, {EKeys::U, EScreen::Inventory}, {EKeys::F3, EScreen::Magic},
		{EKeys::F4, EScreen::Social}, {EKeys::F10, EScreen::Settings}};
	if ((PC->WasInputKeyJustPressed(EKeys::Escape) || PC->WasInputKeyJustPressed(EKeys::Gamepad_Special_Right)) && Screen != EScreen::None && Screen != EScreen::Menu) { OpenScreen(H, Screen); return; }   // Échap ferme l'écran ouvert
	if (!H->GetHeroState().Dead())
		for (const FKeyScreen& K : Keys) if (PC->WasInputKeyJustPressed(K.Key)) { OpenScreen(H, K.S); break; }
	if (PC->WasInputKeyJustPressed(EKeys::K)) { OpenScreen(H, EScreen::Quests); }
	if (Screen == EScreen::None) return;
	// onglets au clavier/manette
	static const EScreen Order[] = {EScreen::Sheet, EScreen::Inventory, EScreen::Magic, EScreen::Quests, EScreen::Social, EScreen::Settings, EScreen::Menu};
	int32 Cur = 0; for (int32 i = 0; i < UE_ARRAY_COUNT(Order); ++i) if (Order[i] == Screen) Cur = i;
	if (PC->WasInputKeyJustPressed(EKeys::PageDown) || PC->WasInputKeyJustPressed(EKeys::Gamepad_RightShoulder)) { Screen = Order[(Cur + 1) % UE_ARRAY_COUNT(Order)]; }
	if (PC->WasInputKeyJustPressed(EKeys::PageUp) || PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftShoulder)) { Screen = Order[(Cur + UE_ARRAY_COUNT(Order) - 1) % UE_ARRAY_COUNT(Order)]; }
	if (PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Right)) { OpenScreen(H, Screen); return; }   // Rond : fermer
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
	EScreen Next = Screen;
	for (int32 i = 0; i < UE_ARRAY_COUNT(Tabs); ++i)
		if (Button(Tabs[i].Name, X + 12.f * Ui + i * Tw, Y + 10.f * Ui, Tw - 6.f * Ui, 30.f * Ui, Screen == Tabs[i].S || (Screen == EScreen::Creation && Tabs[i].S == EScreen::Menu))) Next = Tabs[i].S;
	DrawRect(GoldDim, X + 12.f * Ui, Y + 48.f * Ui, W - 24.f * Ui, 1.f);
	const float Cx = X + 24.f * Ui, Cy = Y + 62.f * Ui, Cw = W - 48.f * Ui;
	switch (Screen)
	{
	case EScreen::Sheet: ScreenSheet(H, Cx, Cy, Cw); break;
	case EScreen::Inventory: ScreenInventory(H, C, Cx, Cy, Cw); break;
	case EScreen::Magic: ScreenMagic(H, C, Cx, Cy, Cw); break;
	case EScreen::Quests: ScreenQuests(H, Cx, Cy, Cw); break;
	case EScreen::Social: ScreenSocial(H, Cx, Cy, Cw); break;
	case EScreen::Settings: ScreenSettings(Cx, Cy, Cw); break;
	case EScreen::Menu: ScreenMenu(H, Cx, Cy, Cw); break;
	case EScreen::Creation: ScreenCreation(Cx, Cy, Cw); break;
	default: break;
	}
	Txt(TEXT("Échap ou touche de l'écran : fermer   ·   PageHaut/PageBas ou L1/R1 : changer d'onglet   ·   clic ou Croix : choisir"), X + 16.f * Ui, Y + Hh - 22.f * Ui, GoldDim, 0.8f);
	if (Next != Screen) Screen = Next;
}

void AVelorneHUD::ScreenSheet(AVelorneCharacter* H, float X, float Y, float W)
{
	velorne::Progression& P = H->GetHeroStateMutable().Prog;
	Txt(FString::Printf(TEXT("Niveau %d / %d"), P.Level, velorne::Progression::MaxLevel), X, Y, Gold, 1.6f, true);
	const double Need = static_cast<double>(velorne::Progression::XpToNext(P.Level));
	Bar(X, Y + 34.f * Ui, 420.f * Ui, 16.f * Ui, Need > 0.0 ? static_cast<float>(static_cast<double>(P.XpInLevel) / Need) : 1.f, Gold, FString::Printf(TEXT("XP %lld / %.0f"), P.XpInLevel, Need));
	Txt(FString::Printf(TEXT("Points d'attribut : %d"), P.AttrPoints), X, Y + 62.f * Ui, P.AttrPoints > 0 ? Gold : Mist, 1.1f);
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
	Txt(TEXT("Statistiques"), Sx + 12.f * Ui, Sy, Gold, 1.1f, true); Sy += 30.f * Ui;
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
	auto Stats = [&](const velorne::ItemDef& D) {
		FString T;
		if (D.Hp > 0) T += FString::Printf(TEXT("+%.0f PV  "), D.Hp);
		if (D.PhysPct > 0) T += FString::Printf(TEXT("+%.1f %% dégâts  "), D.PhysPct);
		if (D.MagPct > 0) T += FString::Printf(TEXT("+%.1f %% magie  "), D.MagPct);
		return T.IsEmpty() ? FString(TEXT("matériau")) : T;
	};
	Txt(TEXT("Inventaire et équipement"), X, Y, Gold, 1.5f, true);
	Txt(FString::Printf(TEXT("Or : %d   ·   places libres : %d / %d   ·   clic sur un objet du sac : équiper   ·   clic sur un emplacement : retirer"), H->GetHeroState().Gold, P.FreeSlots(), velorne::Inventory::Capacity), X, Y + 32.f * Ui, GoldDim, 0.9f);
	FString Tip;
	float Ry = Y + 64.f * Ui;
	// équipé
	Txt(TEXT("Équipement"), X, Ry, Gold, 1.f);
	for (int32 i = 0; i < velorne::SlotCount; ++i)
	{
		const float Bx = X + (i % 4) * 150.f * Ui, By = Ry + 26.f * Ui + (i / 4) * 62.f * Ui;
		const std::string& Id = P.Worn[static_cast<size_t>(i)];
		const velorne::ItemDef* D = Id.empty() ? nullptr : velorne::FindItem(Id);
		const bool bHover = Mx >= Bx && Mx <= Bx + 140.f * Ui && My >= By && My <= By + 54.f * Ui;
		Panel(Bx, By, 140.f * Ui, 54.f * Ui, bHover ? 0.95f : 0.7f);
		Txt(U(velorne::SlotName(static_cast<velorne::Slot>(i + 1))), Bx + 8.f * Ui, By + 4.f * Ui, GoldDim, 0.8f);
		Txt(D ? U(D->Name) : FString(TEXT("vide")), Bx + 8.f * Ui, By + 26.f * Ui, D ? Mist : GoldDim, 0.9f);
		if (D && bHover) { Tip = U(D->Name) + TEXT(" : ") + Stats(*D); if (bClick && P.Unequip(static_cast<velorne::Slot>(i + 1))) H->RefreshEquipment(); }
	}
	// arme et magie réelles, et bonus total
	const float Rx = X + 4.f * 150.f * Ui + 20.f * Ui;
	Txt(FString::Printf(TEXT("Arme : %s"), C ? *C->CurrentStyleName() : TEXT("—")), Rx, Ry + 26.f * Ui, Mist, 0.95f);
	Txt(H->Magic.IsEmpty() ? FString(TEXT("Magie : aucune")) : FString::Printf(TEXT("Magie : %s"), C ? *C->FamilyName(H->Magic) : TEXT("")), Rx, Ry + 48.f * Ui, ArcaneBlue, 0.95f);
	const velorne::Bonus B = P.Total();
	Txt(FString::Printf(TEXT("Bonus d'équipement : +%.0f PV, +%.1f %% dégâts, +%.1f %% magie"), B.Hp, B.PhysPct, B.MagPct), Rx, Ry + 70.f * Ui, GoldDim, 0.9f);
	// sac
	Ry += 170.f * Ui;
	Txt(TEXT("Sac"), X, Ry, Gold, 1.f);
	for (int32 i = 0; i < velorne::Inventory::Capacity; ++i)
	{
		const float Bx = X + (i % 12) * 66.f * Ui, By = Ry + 26.f * Ui + (i / 12) * 60.f * Ui;
		const velorne::Inventory::Stack& St = P.Bag[static_cast<size_t>(i)];
		const bool bHover = Mx >= Bx && Mx <= Bx + 60.f * Ui && My >= By && My <= By + 54.f * Ui;
		Panel(Bx, By, 60.f * Ui, 54.f * Ui, bHover ? 0.95f : 0.55f);
		if (St.N <= 0) continue;
		const velorne::ItemDef* D = velorne::FindItem(St.Id);
		if (!D) continue;
		const FString Nm = U(D->Name);
		Txt(Nm.Left(8), Bx + 4.f * Ui, By + 6.f * Ui, Mist, 0.75f);
		if (St.N > 1) Txt(FString::Printf(TEXT("x%d"), St.N), Bx + 4.f * Ui, By + 32.f * Ui, Gold, 0.85f);
		if (bHover) { Tip = Nm + TEXT(" : ") + Stats(*D) + FString::Printf(TEXT("  ·  valeur %d or"), D->Value); if (bClick && P.Equip(i)) H->RefreshEquipment(); }
	}
	if (!Tip.IsEmpty()) Txt(Tip, X, Ry + 26.f * Ui + 3.f * 60.f * Ui + 8.f * Ui, FLinearColor(1.f, 0.95f, 0.65f), 1.f);
	Txt(TEXT("Objets et valeurs provisoires, à valider par le créateur."), X, Ry + 26.f * Ui + 3.f * 60.f * Ui + 34.f * Ui, GoldDim, 0.8f);
}

void AVelorneHUD::ScreenMagic(AVelorneCharacter* H, UVelorneCombatSubsystem* C, float X, float Y, float W)
{
	Txt(TEXT("Magies"), X, Y, Gold, 1.5f, true);
	const FString Fam = H->Magic.IsEmpty() ? FString(TEXT("aucune")) : (C ? C->FamilyName(H->Magic) : H->Magic);
	Txt(FString::Printf(TEXT("Magie active : %s   ·   palier %d"), *Fam, H->MagicTier), X, Y + 34.f * Ui, ArcaneBlue, 1.15f);
	Txt(TEXT("Une seule magie à la fois. Les Pierres de Nyx : 10 = relance garantie épique, 50 = relance garantie légendaire (accepter ou refuser, jamais de remplacement automatique)."), X, Y + 62.f * Ui, GoldDim, 0.9f);
	Txt(TEXT("Raccourcis des compétences (touches 1 à 0)"), X, Y + 100.f * Ui, Gold, 1.1f);
	for (int32 i = 1; i <= 10; ++i)
	{
		const FString Id = H->MagicSlots.IsValidIndex(i - 1) ? H->MagicSlots[i - 1] : FString::Printf(TEXT("F%d"), i);
		const float Cd = C ? C->GetCooldown(Id) : 0.f;
		const float Bx = X + ((i - 1) % 5) * (W * 0.19f), By = Y + 132.f * Ui + ((i - 1) / 5) * 70.f * Ui;
		Panel(Bx, By, W * 0.18f, 60.f * Ui, 0.7f);
		Txt(FString::Printf(TEXT("%d  ·  %s"), i % 10, *Id), Bx + 10.f * Ui, By + 8.f * Ui, H->GetSelectedSlot() == i ? Gold : Mist, 1.f);
		Txt(Cd > 0.f ? FString::Printf(TEXT("recharge %.1f s"), Cd) : FString(TEXT("prête")), Bx + 10.f * Ui, By + 32.f * Ui, Cd > 0.f ? FLinearColor(1.f, 0.85f, 0.5f) : GoldDim, 0.85f);
	}
	Txt(TEXT("Les noms d'affichage des compétences sont à valider par le créateur ; les identifiants ci-dessus sont ceux du jeu."), X, Y + 290.f * Ui, GoldDim, 0.85f);
}

void AVelorneHUD::ScreenQuests(AVelorneCharacter* H, float X, float Y, float W)
{
	Txt(TEXT("Quêtes et journal"), X, Y, Gold, 1.5f, true);
	AVelorneMonde* M = H->GetMonde();
	if (!M || !M->Life.Data.IsObject()) { Txt(TEXT("Rien à noter pour l'instant."), X, Y + 40.f * Ui, Mist, 1.f); return; }
	float Ry = Y + 40.f * Ui;
	bool bFirst = true;
	for (const std::string& Ln : M->Life.Journal())
	{
		if (Ry > Canvas->ClipY - 130.f * Ui) { Txt(TEXT("…"), X, Ry, GoldDim, 1.f); break; }
		Txt(UTF8_TO_TCHAR(Ln.c_str()), X, Ry, bFirst ? Gold : Mist, bFirst ? 1.15f : 0.95f);
		Ry += bFirst ? 30.f * Ui : 20.f * Ui; bFirst = false;
	}
}

void AVelorneHUD::ScreenSocial(AVelorneCharacter* H, float X, float Y, float W)
{
	Txt(TEXT("Social et échanges"), X, Y, Gold, 1.5f, true);
	const TCHAR* Names[] = {TEXT("Groupe"), TEXT("Raid"), TEXT("Guilde"), TEXT("Chat"), TEXT("Échanges"), TEXT("Marchands")};
	const TCHAR* Info[] = {
		TEXT("Aucun groupe : le jeu n'a pas encore de serveur ni de joueurs en ligne. Ce panneau montrera les membres, leur vie et leur rôle."),
		TEXT("Aucun raid : même raison. Ce panneau montrera les groupes du raid, les rôles et les marqueurs."),
		TEXT("Aucune guilde : même raison. Ce panneau montrera le registre, les rangs et le canal de guilde."),
		TEXT(""),
		TEXT("Aucun échange en cours : il faut un autre joueur (serveur). Le sac et l'équipement, eux, fonctionnent (onglet Inventaire)."),
		TEXT("")};
	const float Bw = (W - 5.f * 8.f * Ui) / 6.f;
	for (int32 i = 0; i < 6; ++i) if (Button(Names[i], X + i * (Bw + 8.f * Ui), Y + 40.f * Ui, Bw, 30.f * Ui, SocialTab == i)) SocialTab = i;
	float Ry = Y + 90.f * Ui;
	if (SocialTab == 5)
	{
		velorne::Inventory& P = H->Pack;
		int& Gld = H->GetHeroStateMutable().Gold;
		Txt(FString::Printf(TEXT("Marchand de démonstration (emplacement des vrais marchands à valider)   ·   Or : %d"), Gld), X, Ry, GoldDim, 0.95f);
		Ry += 28.f * Ui;
		Txt(TEXT("Acheter"), X, Ry, Gold, 1.1f, true); Txt(TEXT("Vendre (40 % de la valeur)"), X + W * 0.5f, Ry, Gold, 1.1f, true);
		float Ay = Ry + 30.f * Ui;
		for (const std::string& Id : H->Shop.Stock)
		{
			const velorne::ItemDef* D = velorne::FindItem(Id);
			if (!D) continue;
			Txt(FString::Printf(TEXT("%s  —  %d or"), UTF8_TO_TCHAR(D->Name.c_str()), D->Value), X, Ay + 4.f * Ui, Mist, 0.9f);
			if (Button(TEXT("Acheter"), X + W * 0.36f, Ay, 90.f * Ui, 24.f * Ui)) { if (H->Shop.Buy(P, Gld, Id, 1)) H->RefreshEquipment(); else H->AddMessage(TEXT("Achat impossible (or ou place insuffisants)"), 2.f); }
			Ay += 28.f * Ui;
		}
		float Sy = Ry + 30.f * Ui;
		for (const velorne::Inventory::Stack& St : P.Bag)
		{
			if (St.N <= 0) continue;
			const velorne::ItemDef* D = velorne::FindItem(St.Id);
			if (!D) continue;
			Txt(FString::Printf(TEXT("%s x%d  —  %d or"), UTF8_TO_TCHAR(D->Name.c_str()), St.N, velorne::Merchant::SellPrice(*D, 1)), X + W * 0.5f, Sy + 4.f * Ui, Mist, 0.9f);
			if (Button(TEXT("Vendre 1"), X + W * 0.5f + W * 0.36f, Sy, 90.f * Ui, 24.f * Ui)) { velorne::Merchant::Sell(P, Gld, St.Id, 1); break; }
			Sy += 28.f * Ui;
			if (Sy > Canvas->ClipY - 120.f * Ui) break;
		}
		return;
	}
	if (SocialTab != 3) { Txt(Info[SocialTab], X, Ry, Mist, 1.f); return; }
	// chat : seul le journal des messages du jeu est réel (aucun autre joueur)
	Txt(TEXT("Journal des messages du jeu (aucun autre joueur connecté)"), X, Ry, GoldDim, 0.95f);
	Ry += 28.f * Ui;
	const TArray<TPair<FString, float>>& Ms = H->GetMessages();
	if (Ms.Num() == 0) Txt(TEXT("Aucun message récent."), X, Ry, Mist, 1.f);
	for (int32 i = Ms.Num() - 1; i >= 0; --i) { Txt(Ms[i].Key, X, Ry, Mist, 0.95f); Ry += 20.f * Ui; }
}

void AVelorneHUD::ScreenSettings(float X, float Y, float W)
{
	Txt(TEXT("Paramètres"), X, Y, Gold, 1.5f, true);
	Txt(TEXT("Interface et accessibilité (valables pour la session ; jamais d'information critique par la seule couleur)"), X, Y + 34.f * Ui, GoldDim, 0.9f);
	struct FRow { const TCHAR* Name; IConsoleVariable* Var; float Step, Min, Max; };
	IConsoleVariable* Vs = IConsoleManager::Get().FindConsoleVariable(TEXT("velorne.HudEchelle"));
	IConsoleVariable* Vt = IConsoleManager::Get().FindConsoleVariable(TEXT("velorne.HudTexte"));
	IConsoleVariable* Vo = IConsoleManager::Get().FindConsoleVariable(TEXT("velorne.HudOpacite"));
	const FRow Rows[] = {{TEXT("Taille de l'interface"), Vs, 0.1f, 0.6f, 2.f}, {TEXT("Taille du texte"), Vt, 0.1f, 0.7f, 2.f}, {TEXT("Opacité des panneaux"), Vo, 0.05f, 0.3f, 1.f}};
	float Ry = Y + 80.f * Ui;
	for (const FRow& R : Rows)
	{
		if (!R.Var) continue;
		const float V = R.Var->GetFloat();
		Txt(R.Name, X, Ry + 6.f * Ui, Mist, 1.f);
		if (Button(TEXT("−"), X + 300.f * Ui, Ry, 40.f * Ui, 30.f * Ui)) R.Var->Set(FMath::Max(R.Min, V - R.Step), ECVF_SetByConsole);
		Txt(FString::Printf(TEXT("%.2f"), V), X + 352.f * Ui, Ry + 6.f * Ui, Gold, 1.f);
		if (Button(TEXT("+"), X + 420.f * Ui, Ry, 40.f * Ui, 30.f * Ui)) R.Var->Set(FMath::Min(R.Max, V + R.Step), ECVF_SetByConsole);
		Ry += 50.f * Ui;
	}
	Txt(TEXT("Commandes (clavier / manette) : voir le dossier des commandes. Le remappage des touches n'est pas encore programmé."), X, Ry + 10.f * Ui, GoldDim, 0.9f);
}

void AVelorneHUD::ScreenMenu(AVelorneCharacter* H, float X, float Y, float W)
{
	Txt(TEXT("Menu"), X, Y, Gold, 1.5f, true);
	const float Bw = 360.f * Ui, Bh = 40.f * Ui;
	float Ry = Y + 50.f * Ui;
	if (Button(TEXT("Reprendre"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Sauvegarder (F5)"), X, Ry, Bw, Bh)) { H->SaveGame(); H->AddMessage(TEXT("Partie sauvegardée"), 3.f); }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Charger la sauvegarde (F9)"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); H->LoadGame(); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Nouvelle partie (F8)"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); H->NewGame(); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Création du personnage (aperçu)"), X, Ry, Bw, Bh)) { Screen = EScreen::Creation; return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Quitter le jeu"), X, Ry, Bw, Bh)) { if (APlayerController* PC = GetOwningPlayerController()) PC->ConsoleCommand(TEXT("quit")); }
	Txt(TEXT("Sélection de personnage : une seule sauvegarde pour l'instant (pas de comptes ni de serveur)."), X, Ry + Bh + 20.f * Ui, GoldDim, 0.9f);
}

void AVelorneHUD::ScreenCreation(float X, float Y, float W)
{
	Txt(TEXT("Création du personnage (aperçu)"), X, Y, Gold, 1.5f, true);
	Txt(TEXT("Cinq races : Humain, Elfe, Orc, Homme-lézard, Demi-démon. Cinq attributs : Force, Magie, Intelligence, Vitalité, Agilité. Niveau maximal 200."), X, Y + 34.f * Ui, Mist, 0.95f);
	const TCHAR* Races[] = {TEXT("Humain"), TEXT("Elfe"), TEXT("Orc"), TEXT("Homme-lézard"), TEXT("Demi-démon")};
	for (int32 i = 0; i < 5; ++i)
	{
		Panel(X + i * (W / 5.f), Y + 80.f * Ui, W / 5.f - 10.f * Ui, 90.f * Ui, 0.7f);
		Txt(Races[i], X + i * (W / 5.f) + 12.f * Ui, Y + 100.f * Ui, Gold, 1.2f, true);
	}
	Txt(TEXT("Le choix de race, d'apparence et de nom n'est pas encore relié au jeu : ses effets et ses valeurs ne sont pas définis, donc aucun chiffre n'est affiché."), X, Y + 190.f * Ui, GoldDim, 0.95f);
	if (Button(TEXT("Retour au menu"), X, Y + 230.f * Ui, 260.f * Ui, 38.f * Ui)) Screen = EScreen::Menu;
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
	DrawTarget(H, C);
	DrawSkillBar(H, C);
	DrawNotifications(H);
	DrawPrompt(H);
	DrawDialogue();
	DrawDeath(H);
	DrawScreens(H, C);
}
