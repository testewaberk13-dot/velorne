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
#include "VelorneEnemy.h"
#include "Fonts/CompositeFont.h"
#include "Engine/SceneCapture2D.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/GameViewportClient.h"
#include "Misc/App.h"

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
	const FLinearColor Ivory(0.93f, 0.90f, 0.82f, 1.f);
}

static FString HudU(const std::string& S) { return FString(UTF8_TO_TCHAR(S.c_str())); }

static FLinearColor HudRarity(int32 R)
{
	static const FLinearColor Col[] = {FLinearColor(0.75f, 0.75f, 0.75f), FLinearColor(0.45f, 0.85f, 0.45f), FLinearColor(0.4f, 0.65f, 1.f), FLinearColor(0.75f, 0.5f, 1.f), FLinearColor(1.f, 0.65f, 0.2f), FLinearColor(1.f, 0.4f, 0.4f)};
	return Col[FMath::Clamp(R - 1, 0, 5)];
}

static const TCHAR* HudSlotIcon(int32 I)
{
	static const TCHAR* N[] = {TEXT("slot_arme"), TEXT("slot_tete"), TEXT("slot_torse"), TEXT("slot_gants"), TEXT("slot_jambes"), TEXT("slot_bottes"), TEXT("slot_acc1"), TEXT("slot_acc2"), TEXT("slot_acc3"), TEXT("slot_acc4")};
	return N[FMath::Clamp(I, 0, 9)];
}

static FString HudItemIcon(const velorne::ItemDef* D)
{
	if (!D) return FString();
	if (D->Equipable() && D->Where != velorne::Slot::None) return HudSlotIcon(static_cast<int32>(D->Where) - 1);
	velorne::UseEffect E;
	if (velorne::ConsumableEffect(D->Id, E)) return (E.HealMpPct > 0 && E.HealHpPct <= 0) ? FString(TEXT("conso_mana")) : (E.HealHpPct > 0 ? FString(TEXT("conso_vie")) : FString(TEXT("conso_autre")));
	return D->Kind == "quest" ? FString(TEXT("item_quete")) : FString(TEXT("item_materiau"));
}

static FString HudDescribe(const velorne::Inst& In)
{
	const velorne::ItemDef* D = velorne::FindItem(In.Id);
	if (!D) return FString();
	FString T = HudU(D->Name);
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
}

static FString HudThousands(int64 V)
{
	FString S = FString::Printf(TEXT("%lld"), V), Out;
	const int32 L = S.Len();
	for (int32 i = 0; i < L; ++i) { if (i > 0 && (L - i) % 3 == 0) Out += TEXT(" "); Out.AppendChar(S[i]); }
	return Out;
}

void AVelorneHUD::Fill(float X, float Y, float W, float H, const FLinearColor& Top, const FLinearColor& Bot)
{
	if (W <= 0.f || H <= 0.f) return;
	const int32 Steps = FMath::Clamp(FMath::CeilToInt(H / 5.f), 1, 48);
	const float Sh = H / Steps;
	for (int32 i = 0; i < Steps; ++i)
	{
		const float T = Steps > 1 ? static_cast<float>(i) / (Steps - 1) : 0.f;
		DrawRect(FMath::Lerp(Top, Bot, T), X, Y + i * Sh, W, Sh + 0.6f);
	}
}

void AVelorneHUD::Tex(const FString& Name, float X, float Y, float W, float H, const FLinearColor& Tint, bool bFlipU, bool bFlipV, EBlendMode Blend)
{
	if (UTexture2D* T = Icon(Name))
		DrawTexture(T, X, Y, W, H, bFlipU ? 1.f : 0.f, bFlipV ? 1.f : 0.f, bFlipU ? -1.f : 1.f, bFlipV ? -1.f : 1.f, Tint, Blend);
}

void AVelorneHUD::Coins(float X, float Y, float W, float H, float Sz)
{
	if (Sz <= 0.f) Sz = FMath::Clamp(FMath::Min(W, H) * 0.22f, 12.f * Ui, 30.f * Ui);
	Tex(TEXT("ui_coin"), X - 2.f, Y - 2.f, Sz, Sz);
	Tex(TEXT("ui_coin"), X + W - Sz + 2.f, Y - 2.f, Sz, Sz, FLinearColor::White, true, false);
	Tex(TEXT("ui_coin"), X - 2.f, Y + H - Sz + 2.f, Sz, Sz, FLinearColor::White, false, true);
	Tex(TEXT("ui_coin"), X + W - Sz + 2.f, Y + H - Sz + 2.f, Sz, Sz, FLinearColor::White, true, true);
}

void AVelorneHUD::Disc(float Cx, float Cy, float R, const FLinearColor& Col)
{
	const int32 Rows = FMath::Max(2, FMath::CeilToInt(R * 2.f));
	for (int32 i = 0; i < Rows; ++i)
	{
		const float Dy = (i + 0.5f) - R;
		const float Hw = FMath::Sqrt(FMath::Max(0.f, R * R - Dy * Dy));
		DrawRect(Col, Cx - Hw, Cy + Dy, Hw * 2.f, 1.3f);
	}
}

void AVelorneHUD::Diamond(float Cx, float Cy, float R, const FLinearColor& Col)
{
	const int32 Rows = FMath::Max(2, FMath::CeilToInt(R * 2.f));
	for (int32 i = 0; i < Rows; ++i)
	{
		const float Dy = (i + 0.5f) - R;
		const float Hw = FMath::Max(0.f, R - FMath::Abs(Dy));
		DrawRect(Col, Cx - Hw, Cy + Dy, Hw * 2.f, 1.3f);
	}
}

void AVelorneHUD::Medal(const FString& Key, float Cx, float Cy, float D, bool bSel)
{
	Tex(TEXT("ui_medaillon"), Cx - D * 0.5f, Cy - D * 0.5f, D, D, bSel ? FLinearColor(1.f, 0.92f, 0.65f, 1.f) : FLinearColor::White);
	const float Fs = Key.Len() > 2 ? 0.6f : 0.8f;
	Txt(Key, Cx - TextW(Key, Fs) * 0.5f, Cy - 5.5f * Tx * Fs, bSel ? HudGold : Mist, Fs);
}

void AVelorneHUD::Round(const FString& PicName, float X, float Y, float D)
{
	Disc(X + D * 0.5f, Y + D * 0.5f, D * 0.46f, FLinearColor(0.03f, 0.03f, 0.05f, 1.f));
	Tex(PicName, X + D * 0.06f, Y + D * 0.06f, D * 0.88f, D * 0.88f);
	Tex(TEXT("ui_anneau"), X, Y, D, D);
}

void AVelorneHUD::Slice(const FString& Name, float X, float Y, float W, float H, float BorderTex, float BorderScr, const FLinearColor& Tint)
{
	UTexture2D* T = Icon(Name);
	if (!T || W <= 0.f || H <= 0.f) return;
	const float Tw = static_cast<float>(FMath::Max(1, T->GetSizeX())), Th = static_cast<float>(FMath::Max(1, T->GetSizeY()));
	const float Bs = FMath::Min(BorderScr, FMath::Min(W, H) * 0.5f);
	const float Bu = BorderTex / Tw, Bv = BorderTex / Th;
	const float Xs[4] = {X, X + Bs, X + W - Bs, X + W}, Ys[4] = {Y, Y + Bs, Y + H - Bs, Y + H};
	const float Us[4] = {0.f, Bu, 1.f - Bu, 1.f}, Vs[4] = {0.f, Bv, 1.f - Bv, 1.f};
	for (int32 j = 0; j < 3; ++j)
		for (int32 i = 0; i < 3; ++i)
		{
			const float Dw = Xs[i + 1] - Xs[i], Dh = Ys[j + 1] - Ys[j];
			if (Dw <= 0.f || Dh <= 0.f) continue;
			DrawTexture(T, Xs[i], Ys[j], Dw, Dh, Us[i], Vs[j], Us[i + 1] - Us[i], Vs[j + 1] - Vs[j], Tint, BLEND_Translucent);
		}
}

void AVelorneHUD::Cell(float X, float Y, float S, const FLinearColor& Edge, bool bLit)
{
	// case ornée (texture ui_case), liseré de rareté ou de sélection par-dessus
	const bool bEmpty = Edge.A <= 0.f && !bLit;
	if (Icon(TEXT("ui_case"))) Slice(TEXT("ui_case"), X, Y, S, S, 32.f, FMath::Clamp(S * 0.24f, 10.f, 20.f * Ui), bEmpty ? FLinearColor(0.62f, 0.62f, 0.66f, 0.85f) : FLinearColor::White);
	else { Fill(X, Y, S, S, FLinearColor(0.12f, 0.125f, 0.155f, 0.95f), FLinearColor(0.03f, 0.03f, 0.045f, 0.95f)); Frame(X, Y, S, S, GoldDim, 1.f); }
	if (Edge.A > 0.f) Frame(X + S * 0.07f, Y + S * 0.07f, S * 0.86f, S * 0.86f, Edge, bLit ? FMath::Max(2.f, 2.f * Ui) : FMath::Max(1.f, Ui));
	if (bLit) Tex(TEXT("ui_halo"), X - S * 0.25f, Y - S * 0.25f, S * 1.5f, S * 1.5f, FLinearColor(1.f, 0.85f, 0.5f, 0.55f), false, false, BLEND_Additive);
}

void AVelorneHUD::Panel(float X, float Y, float W, float H, float Alpha)
{
	if (Alpha < 0.f) Alpha = Opacity;
	if (Icon(TEXT("ui_cadre")))
	{
		Slice(TEXT("ui_cadre"), X, Y, W, H, 64.f, FMath::Clamp(FMath::Min(W, H) * 0.25f, 16.f * Ui, 44.f * Ui), FLinearColor(1.f, 1.f, 1.f, FMath::Clamp(Alpha + 0.1f, 0.f, 1.f)));
		return;
	}
	Fill(X, Y, W, H, FLinearColor(0.085f, 0.09f, 0.11f, Alpha), FLinearColor(0.03f, 0.032f, 0.045f, Alpha));
	Frame(X, Y, W, H, GoldDim, FMath::Max(1.f, Ui));
}

void AVelorneHUD::Frame(float X, float Y, float W, float H, const FLinearColor& Color, float Thick)
{
	DrawRect(Color, X, Y, W, Thick);
	DrawRect(Color, X, Y + H - Thick, W, Thick);
	DrawRect(Color, X, Y, Thick, H);
	DrawRect(Color, X + W - Thick, Y, Thick, H);
}

UFont* AVelorneHUD::LoadFont(const TCHAR* File, int32 Size)
{
	// polices libres (OFL) chargées depuis Interface/Polices au premier usage ; nullptr si absente (repli sur la police d'Unreal)
	const FString Key = FString::Printf(TEXT("%s@%d"), File, Size);
	if (UFont** Found = Fonts.Find(Key)) return *Found;
	UFont* F = nullptr;
	const FString Path = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("Interface/Polices") / File);
	if (FPaths::FileExists(Path))
	{
		F = NewObject<UFont>(this);
		F->FontCacheType = EFontCacheType::Runtime;
		F->LegacyFontSize = Size;
		FTypefaceEntry& E = F->CompositeFont.DefaultTypeface.Fonts.AddDefaulted_GetRef();
		E.Name = TEXT("Regular");
		PRAGMA_DISABLE_DEPRECATION_WARNINGS
		E.Font = FFontData(Path, EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		PRAGMA_ENABLE_DEPRECATION_WARNINGS
	}
	Fonts.Add(Key, F);
	return F;
}

UFont* AVelorneHUD::PickFont(bool bMedium)
{
	if (UFont* F = bMedium ? LoadFont(TEXT("EBGaramond-SemiBold.ttf"), 13) : LoadFont(TEXT("EBGaramond-Medium.ttf"), 12)) return F;
	return bMedium ? GEngine->GetMediumFont() : GEngine->GetSmallFont();
}

float AVelorneHUD::TextW(const FString& S, float Scale, bool bMedium)
{
	float Tw = 0.f, Th = 0.f;
	GetTextSize(S, Tw, Th, PickFont(bMedium), Scale * Tx);
	return Tw;
}

void AVelorneHUD::Logo(const FString& S, float X, float Y, const FLinearColor& Color, float Scale)
{
	UFont* F = LoadFont(TEXT("Cinzel-SemiBold.ttf"), 16);
	if (!F) { Txt(S, X, Y, Color, Scale, true); return; }
	DrawText(S, FLinearColor(0.f, 0.f, 0.f, 0.85f), X + 1.f, Y + 1.f, F, Scale * Tx);
	DrawText(S, Color, X, Y, F, Scale * Tx);
}

void AVelorneHUD::Txt(const FString& S, float X, float Y, const FLinearColor& Color, float Scale, bool bMedium)
{
	UFont* F = PickFont(bMedium);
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
	const float R = FMath::Clamp(Ratio, 0.f, 1.f);
	const float P = FMath::Clamp(H * 0.16f, 1.f, 3.f * Ui);
	if (Icon(TEXT("ui_barre_cadre"))) Slice(TEXT("ui_barre_cadre"), X - P, Y - P, W + 2.f * P, H + 2.f * P, 12.f, FMath::Min(8.f * Ui, (H + 2.f * P) * 0.5f));
	else { Frame(X - 1.f, Y - 1.f, W + 2.f, H + 2.f, FLinearColor(0.f, 0.f, 0.f, 0.9f), 1.f); DrawRect(FLinearColor(0.02f, 0.02f, 0.03f, 0.92f), X, Y, W, H); Frame(X, Y, W, H, GoldDim, 1.f); }
	if (R > 0.f)
	{
		const FLinearColor Lit(FMath::Min(1.f, Color.R * 1.45f + 0.06f), FMath::Min(1.f, Color.G * 1.45f + 0.06f), FMath::Min(1.f, Color.B * 1.45f + 0.06f), 1.f);
		if (UTexture2D* G = Icon(TEXT("ui_barre_eclat"))) DrawTexture(G, X, Y, W * R, H, 0.f, 0.f, R, 1.f, Lit, BLEND_Translucent);
		else Fill(X, Y, W * R, H, Lit, FLinearColor(Color.R * 0.55f, Color.G * 0.55f, Color.B * 0.55f, 1.f));
		if (R < 1.f) DrawRect(FLinearColor(1.f, 0.95f, 0.8f, 0.55f), X + W * R - 1.f, Y, FMath::Max(1.f, Ui), H);   // tête de barre lumineuse
	}
	if (!Label.IsEmpty())
	{
		const float Fs = H >= 14.f * Ui ? 0.9f : 0.75f;
		Txt(Label, X + (W - TextW(Label, Fs)) * 0.5f, Y + (H - 11.f * Tx * Fs) * 0.5f - 1.f, Ivory, Fs);
	}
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

void AVelorneHUD::Corners(float, float, float, float)
{
	// les ornements d'angle font partie de Panel() depuis la refonte des interfaces
}

void AVelorneHUD::DrawPlayerFrame(AVelorneCharacter* H, UVelorneCombatSubsystem* C)
{
	const velorne::HeroState& S = H->GetHeroState();
	// portrait rond à anneau doré, puis nom, niveau et barres (image 4)
	const float X = 18.f * Ui, Y = 12.f * Ui, Pd = 92.f * Ui;
	Round(TEXT("portrait_rond"), X, Y, Pd);
	const float Bx = X + Pd + 6.f * Ui, Bw = 262.f * Ui;
	const FString Lv = FString::Printf(TEXT("Nv. %d   %s"), S.Level(), *H->HeroName);
	Txt(Lv, Bx, Y + 6.f * Ui, Ivory, 1.0f, true);
	Bar(Bx, Y + 30.f * Ui, Bw, 20.f * Ui, static_cast<float>(S.Health.Value / FMath::Max(1.0, S.Health.Max)), FLinearColor(0.80f, 0.10f, 0.10f), FString::Printf(TEXT("%.0f / %.0f"), S.Health.Value, S.Health.Max));
	float Cy = Y + 54.f * Ui;
	if (C) { Bar(Bx, Cy, Bw, 16.f * Ui, C->GetMana() / FMath::Max(1.f, C->GetMaxMana()), FLinearColor(0.14f, 0.55f, 0.97f), FString::Printf(TEXT("%.0f / %.0f"), C->GetMana(), C->GetMaxMana())); Cy += 20.f * Ui; }
	Cy = FMath::Max(Cy, Y + 76.f * Ui);
	Bar(Bx, Cy, Bw, 8.f * Ui, static_cast<float>(S.Stamina.Value / FMath::Max(1.0, S.Stamina.Max)), S.Stamina.Exhausted ? FLinearColor(0.4f, 0.4f, 0.4f) : FLinearColor(0.88f, 0.68f, 0.16f), FString());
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
	// XP : mince filet doré ; points à dépenser
	const double XpMax = static_cast<double>(velorne::Progression::XpToNext(S.Level()));
	const float XpR = XpMax > 0.0 ? static_cast<float>(static_cast<double>(S.Prog.XpInLevel) / XpMax) : 0.f;
	DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.7f), Bx, Cy + 2.f * Ui, Bw, 3.f * Ui);
	DrawRect(HudGold, Bx, Cy + 2.f * Ui, Bw * FMath::Clamp(XpR, 0.f, 1.f), 3.f * Ui);
	Cy += 10.f * Ui;
	if (S.Prog.AttrPoints > 0) { Txt(FString::Printf(TEXT("+%d point(s) d'attribut  (C)"), S.Prog.AttrPoints), Bx, Cy, HudGold, 0.85f); Cy += 15.f * Ui; }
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
	// consommables à gauche de la barre de compétences, capacité de race à droite (image 4) ; touches lues dans les commandes réglées
	const float Sz = 54.f * Ui, Gap = 8.f * Ui, Total = 10.f * Sz + 9.f * Gap;
	const float X0 = (Canvas->ClipX - Total) * 0.5f, Y0 = Canvas->ClipY - Sz - 46.f * Ui;
	const float S = 46.f * Ui, Y = Y0 + (Sz - S) * 0.5f;
	struct FQ { const char* Id; const TCHAR* Icon; int32 Count; };
	const velorne::RaceDef* R = velorne::FindRace(H->RaceSt.Id);
	const int32 Other = H->Pack.Count("tonique") + H->Pack.Count("antidote") + H->Pack.Count("elixir_force") + H->Pack.Count("elixir_garde");
	const FQ Q[] = {{"potion", TEXT("conso_vie"), H->Pack.Count("potion")}, {"ether", TEXT("conso_mana"), H->Pack.Count("ether")}, {"autre_conso", TEXT("conso_autre"), Other}};
	float X = X0 - 3.f * (S + Gap) - 14.f * Ui;
	for (const FQ& E : Q)
	{
		Cell(X, Y, S, FLinearColor(0.f, 0.f, 0.f, 0.f), false);
		Tex(E.Icon, X + S * 0.12f, Y + S * 0.10f, S * 0.76f, S * 0.76f, E.Count > 0 ? FLinearColor::White : FLinearColor(0.5f, 0.5f, 0.5f, 0.55f));
		const FString Cnt = FString::Printf(TEXT("%d"), E.Count);
		Txt(Cnt, X + S - TextW(Cnt, 0.85f) - 4.f * Ui, Y + S - 15.f * Ui * Tx, E.Count > 0 ? Ivory : GoldDim, 0.85f);
		Medal(BindLabel(H, E.Id, 0).Left(4), X + S * 0.5f, Y + S + 13.f * Ui, 22.f * Ui);
		X += S + Gap;
	}
	X = X0 + Total + 14.f * Ui;
	if (R)
	{
		const bool bAct = H->RaceSt.Active(), bCd = H->RaceSt.CdT > 0;
		const float Rw = S * 1.7f;
		Slice(TEXT("ui_case"), X, Y, Rw, S, 32.f, S * 0.24f);
		if (bAct) Frame(X + 3.f * Ui, Y + 3.f * Ui, Rw - 6.f * Ui, S - 6.f * Ui, FLinearColor(0.6f, 1.f, 0.7f), FMath::Max(1.f, Ui));
		Txt(UTF8_TO_TCHAR(R->ActiveName.c_str()), X + 5.f * Ui, Y + 5.f * Ui, Mist, 0.65f);
		Txt(bAct ? FString::Printf(TEXT("actif %.0f s"), H->RaceSt.ActiveT) : (bCd ? FString::Printf(TEXT("%.0f s"), H->RaceSt.CdT) : FString(TEXT("prête"))), X + 5.f * Ui, Y + 24.f * Ui, bAct ? FLinearColor(0.6f, 1.f, 0.7f) : (bCd ? GoldDim : HudGold), 0.85f);
		Medal(BindLabel(H, "race", 0).Left(4), X + Rw * 0.5f, Y + S + 13.f * Ui, 22.f * Ui);
	}
	FString Fx;
	if (H->Buff.AtkT > 0) Fx += FString::Printf(TEXT("Force %.0f s   "), H->Buff.AtkT);
	if (H->Buff.DefT > 0) Fx += FString::Printf(TEXT("Garde %.0f s   "), H->Buff.DefT);
	if (H->Buff.InfStaT > 0) Fx += FString::Printf(TEXT("Endurance %.0f s   "), H->Buff.InfStaT);
	if (const velorne::Meal* M = H->Camp.ActiveMeal()) Fx += FString::Printf(TEXT("%s %.0f s   "), UTF8_TO_TCHAR(M->Name.c_str()), H->Camp.MealLeft);
	if (!H->Camp.Comp.empty()) Fx += FString::Printf(TEXT("Compagnon : %s (%s)"), UTF8_TO_TCHAR(H->Camp.Comp.c_str()), UTF8_TO_TCHAR(velorne::OrderName(H->Camp.Ord)));
	if (!Fx.IsEmpty()) Txt(Fx, Canvas->ClipX * 0.5f - TextW(Fx, 0.8f) * 0.5f, Y0 - 62.f * Ui, FLinearColor(0.6f, 1.f, 0.7f), 0.8f);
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
	const float Sz = 54.f * Ui, Gap = 8.f * Ui;
	const float Total = 10.f * Sz + 9.f * Gap;
	const float X0 = (Canvas->ClipX - Total) * 0.5f, Y0 = Canvas->ClipY - Sz - 46.f * Ui;
	if (C->ArsenalEquipped()) Txt(UTF8_TO_TCHAR(C->GetArsenal()->HudLine().c_str()), X0, Y0 - 44.f * Ui, FLinearColor(0.75f, 0.9f, 1.f, 0.9f), 0.85f);
	Txt(FString::Printf(TEXT("Arme : %s"), *C->CurrentStyleName()), X0, Y0 - 24.f * Ui, Mist, 0.9f);
	const FString MagicIcon = H->Magic.IsEmpty() ? FString() : IconForFamily(C->FamilyName(H->Magic));
	if (!H->Magic.IsEmpty()) { const FString M = FString::Printf(TEXT("Magie : %s"), *C->FamilyName(H->Magic)); Txt(M, X0 + Total - TextW(M, 0.9f), Y0 - 24.f * Ui, ArcaneBlue, 0.9f); }
	for (int32 i = 1; i <= 10; ++i)
	{
		const float X = X0 + (i - 1) * (Sz + Gap);
		const FString Id = H->MagicSlots.IsValidIndex(i - 1) ? H->MagicSlots[i - 1] : FString::Printf(TEXT("F%d"), i);
		const float Cd = C->GetCooldown(Id);
		const bool bSel = H->GetSelectedSlot() == i;
		Cell(X, Y0, Sz, FLinearColor(0.f, 0.f, 0.f, 0.f), bSel);
		Tex(MagicIcon.IsEmpty() ? FString(TEXT("icone_epee")) : MagicIcon, X + Sz * 0.12f, Y0 + Sz * 0.10f, Sz * 0.76f, Sz * 0.76f);   // icône provisoire : celle de la famille de magie active
		const FString Lbl = Id.Len() > 6 ? Id.Left(6) : Id;
		Txt(Lbl, X + (Sz - TextW(Lbl, 0.7f)) * 0.5f, Y0 + Sz - 15.f * Ui, Mist, 0.7f);
		if (Cd > 0.f)
		{
			DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.65f), X + 2.f, Y0 + 2.f, Sz - 4.f, Sz - 4.f);
			const FString Cs = Cd >= 10.f ? FString::Printf(TEXT("%.0f"), Cd) : FString::Printf(TEXT("%.1f"), Cd);
			Txt(Cs, X + (Sz - TextW(Cs, 1.2f, true)) * 0.5f, Y0 + Sz * 0.3f, FLinearColor(1.f, 0.85f, 0.5f), 1.2f, true);
		}
		if (bSel) Frame(X + Sz * 0.07f, Y0 + Sz * 0.07f, Sz * 0.86f, Sz * 0.86f, HudGold, FMath::Max(2.f, 2.f * Ui));
		const FString Key = i == 10 ? FString(TEXT("0")) : FString::Printf(TEXT("%d"), i);
		Medal(Key, X + Sz * 0.5f, Y0 + Sz + 14.f * Ui, 22.f * Ui, bSel);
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
	const float Ratio = static_cast<float>(Hp / MaxHpV);
	if (B)
	{
		// présentation de boss (image 2) : nom doré centré, grande barre aux embouts dorés, pourcentage, phase réelle
		const float W = FMath::Min(Canvas->ClipX * 0.46f, 820.f * Ui), X = (Canvas->ClipX - W) * 0.5f, Y = 46.f * Ui;
		const float Nw = TextW(Name, 1.5f, true);
		Txt(Name, X + (W - Nw) * 0.5f, Y, HudGold, 1.5f, true);
		const float By = Y + 30.f * Ui, Bh = 22.f * Ui;
		Bar(X + 20.f * Ui, By, W - 40.f * Ui, Bh, Ratio, FLinearColor(0.66f, 0.07f, 0.12f), FString());
		Tex(TEXT("ui_embout"), X - 30.f * Ui, By + Bh * 0.5f - 24.f * Ui, 96.f * Ui, 48.f * Ui);
		Tex(TEXT("ui_embout"), X + W - 66.f * Ui, By + Bh * 0.5f - 24.f * Ui, 96.f * Ui, 48.f * Ui, FLinearColor::White, true, false);
		const FString Pc = FString::Printf(TEXT("%.0f %%"), Ratio * 100.f);
		Txt(Pc, X + W - 78.f * Ui - TextW(Pc, 0.95f), By + (Bh - 12.f * Tx) * 0.5f - 1.f, Ivory, 0.95f);
		Txt(FString::Printf(TEXT("%.0f / %.0f"), Hp, MaxHpV), X + 34.f * Ui, By + (Bh - 12.f * Tx) * 0.5f - 1.f, Ivory, 0.85f);
		if (BossPtr->CurrentPhase() > 0)   // seulement les phases réelles du boss
		{
			const FString Ph = FString::Printf(TEXT("Phase %d"), BossPtr->CurrentPhase());
			Diamond(X + W * 0.5f - TextW(Ph, 0.9f) * 0.5f - 14.f * Ui, By + Bh + 14.f * Ui, 5.f * Ui, HudGold);
			Txt(Ph, X + (W - TextW(Ph, 0.9f)) * 0.5f, By + Bh + 6.f * Ui, GoldDim, 0.9f);
		}
		return;
	}
	// ennemi ordinaire (image 3) : pastille ronde, nom, barre rouge
	const float W = 380.f * Ui, X = (Canvas->ClipX - W) * 0.5f, Y = 50.f * Ui, D = 50.f * Ui;
	Disc(X + D * 0.5f, Y + D * 0.5f, D * 0.44f, FLinearColor(0.16f, 0.03f, 0.03f, 1.f));
	Diamond(X + D * 0.5f, Y + D * 0.5f, D * 0.18f, FLinearColor(0.85f, 0.2f, 0.15f));
	Tex(TEXT("ui_anneau"), X, Y, D, D);
	Txt(Name, X + D + 10.f * Ui, Y + 3.f * Ui, Ivory, 1.05f);
	Bar(X + D + 10.f * Ui, Y + 26.f * Ui, W - D - 10.f * Ui, 16.f * Ui, Ratio, FLinearColor(0.72f, 0.14f, 0.10f), FString::Printf(TEXT("%.0f / %.0f"), Hp, MaxHpV));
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
	const FString Tn = bActive ? TEXT("ui_bouton_actif") : TEXT("ui_bouton");
	if (Icon(Tn)) Slice(Tn, X, Y, W, H, 32.f, FMath::Min(10.f * Ui, H * 0.5f), bHover && !bActive ? FLinearColor(1.35f, 1.3f, 1.2f, 1.f) : FLinearColor::White);
	else
	{
		Fill(X, Y, W, H, FLinearColor(0.10f, 0.105f, 0.125f, 0.93f), FLinearColor(0.04f, 0.04f, 0.05f, 0.93f));
		Frame(X, Y, W, H, (bActive || bHover) ? HudGold : GoldDim, FMath::Max(1.f, Ui));
	}
	Txt(Label, X + (W - TextW(Label, 0.95f)) * 0.5f, Y + (H - 14.f * Tx) * 0.5f, bActive ? FLinearColor(1.f, 0.9f, 0.62f) : (bHover ? Ivory : Mist), 0.95f);
	return bClick && bHover;
}

void AVelorneHUD::OpenScreen(AVelorneCharacter* H, EScreen S)
{
	APlayerController* PC = GetOwningPlayerController();
	if (S == Screen) S = (bFromTitle && Screen != EScreen::Title) ? EScreen::Title : EScreen::None;   // même touche : fermeture (retour à l'écran titre si on en vient)
	if (S == EScreen::None || S == EScreen::Title) bFromTitle = false;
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
	UpdateTitleState(Screen == EScreen::Title);
	// la touche de carte (N) ouvre l'écran Carte, qui se ferme avec la même touche
	if (H->bMapOpen) { H->bMapOpen = false; OpenScreen(H, EScreen::Map); }
	// ouverture par les touches réglées dans Paramètres > Commandes (par défaut Échap, C, U, F3, K, F4, F10 ; manette : Options)
	if (H->PendingScreen != 0)
	{
		const int32 P = H->PendingScreen; H->PendingScreen = 0;
		if (Screen != EScreen::None) OpenScreen(H, Screen);   // referme l'écran ouvert avant d'ouvrir celui demandé
		if (!bTitleShown && (P == 3 || P == 4))   // lancement du jeu : on arrive sur l'écran titre (la création du personnage suit « Jouer »)
		{
			bTitleShown = true; bTitleAutoDone = false; bFromTitle = false; TitleAfter = P; TitleSel = 0; TitleConfirm = 0; TitleHlY = 367.f; TitleStart = GetWorld()->GetRealTimeSeconds();
			OpenScreen(H, EScreen::Title);
		}
		else if (P == 1) { CraftStation = H->PendingStation; CraftSel = 0; bCraftUpgrade = false; OpenScreen(H, EScreen::Craft); }
		else if (P == 2) { SocialTab = 5; OpenScreen(H, EScreen::Social); }
		else if (P == 3) { bCreaInit = false; OpenScreen(H, EScreen::Creation); }
		else if (P == 4) OpenScreen(H, EScreen::Menu);   // lancement du jeu : on arrive sur le menu
	}
	const bool bCapturing = !RemapId.IsEmpty();
	const bool bForcedCreation = Screen == EScreen::Creation && !H->bCreated;   // la création initiale ne se ferme pas avant d'être terminée
	if (!bCapturing && !bForcedCreation && Screen != EScreen::Creation && Screen != EScreen::Title)
	{
		struct FKeyScreen { const char* Id; EScreen S; };
		static const FKeyScreen Keys[] = {{"ecran_menu", EScreen::Menu}, {"ecran_perso", EScreen::Sheet}, {"ecran_sac", EScreen::Inventory}, {"ecran_magie", EScreen::Magic},
			{"ecran_social", EScreen::Social}, {"ecran_reglages", EScreen::Settings}, {"ecran_quetes", EScreen::Quests}};
		if (BindPressed(PC, H, "ecran_menu") && Screen != EScreen::None && Screen != EScreen::Menu) { OpenScreen(H, Screen); return; }   // la touche du menu ferme l'écran ouvert
		if (!H->GetHeroState().Dead())
			for (const FKeyScreen& K : Keys) if (BindPressed(PC, H, K.Id)) { OpenScreen(H, K.S); break; }
	}
	if (Screen == EScreen::None)
	{
		if (ModelCap) { ModelCap->Destroy(); ModelCap = nullptr; }
		return;
	}
	if (Screen == EScreen::Title)   // écran titre : plein cadre, sans barres ni onglets
	{
		if (ModelCap) { ModelCap->Destroy(); ModelCap = nullptr; }
		ScreenTitle(H, PC);
		return;
	}
	// onglets au clavier/manette
	static const EScreen Order[] = {EScreen::Sheet, EScreen::Inventory, EScreen::Magic, EScreen::Quests, EScreen::Map, EScreen::Social, EScreen::Settings, EScreen::Menu};
	constexpr int32 NOrder = UE_ARRAY_COUNT(Order);
	int32 Cur = 0; for (int32 i = 0; i < NOrder; ++i) if (Order[i] == Screen) Cur = i;
	if (!bCapturing && !bForcedCreation && Screen != EScreen::Craft && (PC->WasInputKeyJustPressed(EKeys::PageDown) || PC->WasInputKeyJustPressed(EKeys::Gamepad_RightShoulder))) { Screen = Order[(Cur + 1) % NOrder]; }
	if (!bCapturing && !bForcedCreation && Screen != EScreen::Craft && (PC->WasInputKeyJustPressed(EKeys::PageUp) || PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftShoulder))) { Screen = Order[(Cur + NOrder - 1) % NOrder]; }
	if (!bCapturing && !bForcedCreation && PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Right)) { OpenScreen(H, Screen); return; }   // Rond : fermer
	PC->GetMousePosition(Mx, My);
	bClick = PC->WasInputKeyJustPressed(EKeys::LeftMouseButton) || PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Bottom);
	if (Screen != EScreen::Sheet && Screen != EScreen::Inventory && ModelCap) { ModelCap->Destroy(); ModelCap = nullptr; }

	const float Cw0 = Canvas->ClipX, Ch0 = Canvas->ClipY;
	const float Tb = 58.f * Ui, Bb = 44.f * Ui;
	if (Screen == EScreen::Sheet) DrawModel(H, 0.f, 0.f, Cw0, Ch0);
	else if (Icon(TEXT("ui_fond"))) Tex(TEXT("ui_fond"), 0.f, 0.f, Cw0, Ch0, FLinearColor(0.62f, 0.64f, 0.70f, 1.f));   // fond peint assombri : les panneaux restent lisibles
	else Fill(0.f, 0.f, Cw0, Ch0, FLinearColor(0.045f, 0.05f, 0.068f, 0.97f), FLinearColor(0.012f, 0.014f, 0.02f, 0.98f));
	// barre du haut : logo, onglets, accès au menu
	Fill(0.f, 0.f, Cw0, Tb, FLinearColor(0.05f, 0.055f, 0.075f, 0.92f), FLinearColor(0.02f, 0.022f, 0.03f, 0.80f));
	DrawRect(GoldDim, 0.f, Tb - 1.f, Cw0, 1.f);
	DrawRect(FLinearColor(HudGold.R, HudGold.G, HudGold.B, 0.22f), 0.f, Tb + 3.f * Ui, Cw0, 1.f);
	Diamond(34.f * Ui, Tb * 0.5f, 13.f * Ui, HudGold); Diamond(34.f * Ui, Tb * 0.5f, 9.f * Ui, FLinearColor(0.03f, 0.03f, 0.04f, 1.f)); Diamond(34.f * Ui, Tb * 0.5f, 4.f * Ui, HudGold);
	Logo(TEXT("VÉLORNE"), 60.f * Ui, Tb * 0.5f - 14.f * Tx, HudGold, 1.25f);
	struct FTab { const TCHAR* Name; EScreen S; };
	static const FTab Tabs[] = {{TEXT("Personnage"), EScreen::Sheet}, {TEXT("Inventaire"), EScreen::Inventory}, {TEXT("Magies"), EScreen::Magic}, {TEXT("Quêtes"), EScreen::Quests},
		{TEXT("Carte"), EScreen::Map}, {TEXT("Social"), EScreen::Social}, {TEXT("Système"), EScreen::Settings}};
	constexpr int32 NTabs = UE_ARRAY_COUNT(Tabs);
	const float Gx = 38.f * Ui;
	float Total = Gx * static_cast<float>(NTabs - 1);
	for (const FTab& T : Tabs) Total += TextW(T.Name, 1.15f, true);
	float Tx0 = (Cw0 - Total) * 0.5f + 60.f * Ui;
	const EScreen Entry = Screen;   // écran affiché au début de l'image : si un bouton l'a fermé ou changé, on ne le rouvre pas
	EScreen Next = Screen;
	for (int32 i = 0; i < NTabs; ++i)
	{
		const float Tw = TextW(Tabs[i].Name, 1.15f, true);
		const bool bAct = Screen == Tabs[i].S, bHov = Mx >= Tx0 - 14.f * Ui && Mx <= Tx0 + Tw + 14.f * Ui && My <= Tb;
		Txt(Tabs[i].Name, Tx0, Tb * 0.5f - 8.f * Tx, bAct ? HudGold : (bHov ? Ivory : FLinearColor(0.68f, 0.70f, 0.74f)), 1.15f, true);
		if (bAct) { Tex(TEXT("ui_halo"), Tx0 - 20.f * Ui, Tb - 40.f * Ui, Tw + 40.f * Ui, 60.f * Ui, FLinearColor(1.f, 0.8f, 0.45f, 0.45f), false, false, BLEND_Additive); DrawRect(HudGold, Tx0 - 8.f * Ui, Tb - 5.f * Ui, Tw + 16.f * Ui, 2.f * Ui); Diamond(Tx0 + Tw * 0.5f, Tb - 4.f * Ui, 4.f * Ui, HudGold); }
		if (i + 1 < NTabs) DrawRect(FLinearColor(GoldDim.R, GoldDim.G, GoldDim.B, 0.6f), Tx0 + Tw + Gx * 0.5f, Tb * 0.5f - 10.f * Ui, 1.f, 20.f * Ui);
		if (bClick && bHov && !bForcedCreation && Screen != EScreen::Creation && Screen != EScreen::Craft) Next = Tabs[i].S;
		Tx0 += Tw + Gx;
	}
	{
		const float Gs = 34.f * Ui, Gx0 = Cw0 - 64.f * Ui, Gy0 = (Tb - Gs) * 0.5f;
		const bool bHov = Mx >= Gx0 && Mx <= Gx0 + Gs && My >= Gy0 && My <= Gy0 + Gs;
		Tex(TEXT("icone_reglages"), Gx0, Gy0, Gs, Gs, bHov ? FLinearColor::White : FLinearColor(0.8f, 0.8f, 0.8f, 1.f));
		if (bClick && bHov && !bForcedCreation) Next = EScreen::Menu;
	}
	// barre du bas : aide contextuelle à gauche, touches à droite
	Fill(0.f, Ch0 - Bb, Cw0, Bb, FLinearColor(0.02f, 0.022f, 0.03f, 0.80f), FLinearColor(0.05f, 0.055f, 0.075f, 0.92f));
	DrawRect(GoldDim, 0.f, Ch0 - Bb, Cw0, 1.f);
	{
		struct FHint { FString Key, Label; };
		const FHint Hints[] = {{BindLabel(H, "ecran_menu", 0), TEXT("Fermer")}, {TEXT("PgHaut/PgBas"), TEXT("Onglets")}, {TEXT("Clic"), TEXT("Choisir")}};
		float Rx = Cw0 - 40.f * Ui;
		for (int32 i = 2; i >= 0; --i)
		{
			const float Lw = TextW(Hints[i].Label, 0.95f);
			Rx -= Lw; Txt(Hints[i].Label, Rx, Ch0 - Bb * 0.5f - 7.f * Tx, Ivory, 0.95f);
			const float Kw = FMath::Max(28.f * Ui, TextW(Hints[i].Key, 0.85f) + 16.f * Ui), Kh = 26.f * Ui;
			Rx -= Kw + 8.f * Ui;
			Slice(TEXT("ui_bouton"), Rx, Ch0 - Bb * 0.5f - Kh * 0.5f, Kw, Kh, 32.f, 8.f * Ui);
			Txt(Hints[i].Key, Rx + (Kw - TextW(Hints[i].Key, 0.85f)) * 0.5f, Ch0 - Bb * 0.5f - 9.f * Tx, HudGold, 0.85f);
			Rx -= 30.f * Ui;
		}
	}
	ScreenHint.Empty();
	ContentH = Ch0 - Tb - Bb - 30.f * Ui;
	const float Cx = 44.f * Ui, Cy = Tb + 16.f * Ui, Cw = Cw0 - 88.f * Ui;
	switch (Screen)
	{
	case EScreen::Sheet: ScreenSheet(H, Cx, Cy, Cw); break;
	case EScreen::Inventory: ScreenInventory(H, C, Cx, Cy, Cw); break;
	case EScreen::Magic: ScreenMagic(H, C, Cx, Cy, Cw); break;
	case EScreen::Quests: ScreenQuests(H, Cx, Cy, Cw); break;
	case EScreen::Map: DrawWorldMapIn(H, Cx, Cy, Cw, ContentH); break;
	case EScreen::Social: ScreenSocial(H, Cx, Cy, Cw); break;
	case EScreen::Settings: ScreenSettings(H, Cx, Cy, Cw); break;
	case EScreen::Menu: ScreenMenu(H, Cx, Cy, Cw); break;
	case EScreen::Creation: ScreenCreation(H, Cx, Cy, Cw); break;
	case EScreen::Craft: ScreenCraft(H, Cx, Cy, Cw); break;
	default: break;
	}
	if (!ScreenHint.IsEmpty()) Txt(ScreenHint, 44.f * Ui, Ch0 - Bb * 0.5f - 7.f * Tx, GoldDim, 0.9f);
	if (Screen == Entry && Next != Entry) Screen = Next;
}

void AVelorneHUD::DrawAlerts(AVelorneCharacter* H, UVelorneCombatSubsystem*)
{
	// « Attaque ennemie ! » : un ennemi proche arme réellement une attaque (télégraphe de son cerveau), jamais inventé
	bool bAlert = false;
	const FVector P = H->GetActorLocation();
	for (TActorIterator<AVelorneEnemy> It(GetWorld()); It; ++It)
		if (It->IsTelegraphing() && FVector::Dist2D(It->GetActorLocation(), P) < 2500.f) { bAlert = true; break; }
	if (!bAlert) return;
	const float X = 22.f * Ui, Y = Canvas->ClipY * 0.42f, W = 250.f * Ui, Hh = 38.f * Ui;
	Fill(X, Y, W, Hh, FLinearColor(0.28f, 0.04f, 0.04f, 0.88f), FLinearColor(0.12f, 0.02f, 0.02f, 0.88f));
	Frame(X, Y, W, Hh, FLinearColor(0.85f, 0.2f, 0.15f, 1.f), FMath::Max(1.f, Ui));
	Diamond(X + 22.f * Ui, Y + Hh * 0.5f, 11.f * Ui, FLinearColor(0.9f, 0.18f, 0.12f));
	Txt(TEXT("!"), X + 22.f * Ui - TextW(TEXT("!"), 1.0f, true) * 0.5f, Y + Hh * 0.5f - 7.f * Tx, FLinearColor::White, 1.0f, true);
	Txt(TEXT("Attaque ennemie !"), X + 44.f * Ui, Y + Hh * 0.5f - 7.f * Tx, FLinearColor(1.f, 0.82f, 0.75f), 1.05f);
}

void AVelorneHUD::EquipSlot(AVelorneCharacter* H, int32 I, float X, float Y, float Sz, FString& Tip)
{
	velorne::Inventory& P = H->Pack;
	const velorne::Inst& In = P.Worn[static_cast<size_t>(I)];
	const velorne::ItemDef* D = In.N > 0 ? velorne::FindItem(In.Id) : nullptr;
	const bool bHover = Mx >= X && Mx <= X + Sz && My >= Y && My <= Y + Sz;
	const FLinearColor Rc = D ? HudRarity(D->Rarity) : GoldDim;
	Cell(X, Y, Sz, D ? Rc : (bHover ? HudGold : FLinearColor(0.f, 0.f, 0.f, 0.f)), bHover);
	Tex(HudSlotIcon(I), X + Sz * 0.12f, Y + Sz * 0.12f, Sz * 0.76f, Sz * 0.76f, D ? FLinearColor::White : FLinearColor(0.7f, 0.7f, 0.7f, 0.45f));
	if (D && In.Lvl > 0) Txt(FString::Printf(TEXT("+%d"), In.Lvl), X + 4.f * Ui, Y + 3.f * Ui, HudGold, 0.7f);
	if (bHover)
	{
		Tip = D ? HudDescribe(In) : HudU(velorne::SlotName(static_cast<velorne::Slot>(I + 1))) + FString(TEXT("  ·  emplacement vide"));
		if (D && bClick && P.Unequip(static_cast<velorne::Slot>(I + 1))) H->RefreshEquipment();
	}
}

void AVelorneHUD::DrawModel(AVelorneCharacter* H, float X, float Y, float W, float Hh)
{
	// fiche personnage : le héros filmé dans son vrai décor, en plein écran (comme la référence), la caméra tourne autour de lui
	UWorld* Wd = GetWorld();
	APlayerController* PC = GetOwningPlayerController();
	if (!Wd || !PC) return;
	if (!ModelRT)
	{
		ModelRT = NewObject<UTextureRenderTarget2D>(this);
		ModelRT->InitCustomFormat(1600, 900, PF_B8G8R8A8, false);
		ModelRT->ClearColor = FLinearColor::Black;
		ModelRT->UpdateResourceImmediate(true);
	}
	if (!ModelCap)
	{
		FActorSpawnParameters Sp; Sp.ObjectFlags |= RF_Transient;
		ModelCap = Wd->SpawnActor<ASceneCapture2D>(FVector::ZeroVector, FRotator::ZeroRotator, Sp);
		if (ModelCap)
		{
			USceneCaptureComponent2D* Cc = ModelCap->GetCaptureComponent2D();
			Cc->bCaptureEveryFrame = false; Cc->bCaptureOnMovement = false;
			Cc->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_RenderScenePrimitives;
			Cc->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
			Cc->FOVAngle = 34.f;
			Cc->TextureTarget = ModelRT;
		}
	}
	if (!ModelCap) return;
	const float Dt = Wd->GetDeltaSeconds();
	const bool bOver = Mx >= X && Mx <= X + W && My >= Y && My <= Y + Hh;
	if (bOver && PC->IsInputKeyDown(EKeys::LeftMouseButton)) ModelYaw += (Mx - PrevMx) * 0.4f;
	PrevMx = Mx;
	if (PC->IsInputKeyDown(EKeys::Left)) ModelYaw -= 100.f * Dt;
	if (PC->IsInputKeyDown(EKeys::Right)) ModelYaw += 100.f * Dt;
	if (PC->IsInputKeyDown(EKeys::R)) ModelYaw += 60.f * Dt;
	ModelYaw += PC->GetInputAnalogKeyState(EKeys::Gamepad_RightX) * 110.f * Dt;
	ModelZoom = FMath::Clamp(ModelZoom + PC->GetInputAnalogKeyState(EKeys::Gamepad_RightY) * 0.8f * Dt, 0.7f, 1.8f);
	if (bOver && PC->WasInputKeyJustPressed(EKeys::MouseScrollUp)) ModelZoom = FMath::Min(1.8f, ModelZoom + 0.1f);
	if (bOver && PC->WasInputKeyJustPressed(EKeys::MouseScrollDown)) ModelZoom = FMath::Max(0.7f, ModelZoom - 0.1f);
	USceneCaptureComponent2D* Cc = ModelCap->GetCaptureComponent2D();
	const FVector Ctr = H->GetActorLocation() + FVector(0.f, 0.f, 15.f);
	const FRotator Around(0.f, H->GetActorRotation().Yaw + 180.f + ModelYaw, 0.f);   // de face par défaut
	const float Dist = 520.f / ModelZoom;
	const FVector Back = -Around.Vector();
	const FVector Cam = Ctr - Back * 0.f + Around.Vector() * Dist + FVector(0.f, 0.f, 40.f);
	// le héros est cadré un peu à gauche du centre (44 % de la largeur, comme la référence)
	const FVector Right = FRotationMatrix((Ctr - Cam).Rotation()).GetUnitAxis(EAxis::Y);
	const FVector Look = Ctr + Right * (Dist * 0.035f);
	ModelCap->SetActorLocationAndRotation(Cam, (Look - Cam).Rotation());
	Cc->CaptureScene();
	// recadrage par coordonnées de texture (le Canvas ne découpe pas) : l'image couvre exactement la boîte, centrée sur le héros
	const float Ar = 16.f / 9.f, Ab = W / FMath::Max(1.f, Hh);
	float Uw = 1.f, Vh = 1.f;
	if (Ab < Ar) Uw = Ab / Ar; else Vh = Ar / Ab;
	const float U0 = FMath::Clamp(0.44f - Uw * 0.5f, 0.f, 1.f - Uw), V0 = (1.f - Vh) * 0.5f;
	DrawTexture(ModelRT, X, Y, W, Hh, U0, V0, Uw, Vh, FLinearColor::White, BLEND_Opaque);
	// assombrissement des bords pour la lisibilité des panneaux (fiche plein écran)
	if (Screen == EScreen::Sheet && Icon(TEXT("ui_vignette"))) Tex(TEXT("ui_vignette"), X, Y, W, Hh);
}

void AVelorneHUD::Wrap(const FString& S, float Wd, float Scale, TArray<FString>& Out)
{
	FString Line;
	TArray<FString> Words; S.ParseIntoArray(Words, TEXT(" "), true);
	for (const FString& Wo : Words)
	{
		const FString Try = Line.IsEmpty() ? Wo : Line + TEXT(" ") + Wo;
		if (!Line.IsEmpty() && TextW(Try, Scale) > Wd) { Out.Add(Line); Line = Wo; }
		else Line = Try;
	}
	if (!Line.IsEmpty()) Out.Add(Line);
}

void AVelorneHUD::DrawWorldMapIn(AVelorneCharacter* H, float X, float Y, float W, float Hh)
{
	AVelorneMonde* M = H->GetMonde();
	if (!M || M->Geo.MapW <= 0.0) { Txt(TEXT("La carte du monde n'est pas encore chargée."), X, Y, Mist, 1.f); return; }
	const float Lw = W * 0.22f, Mw = W - Lw - 14.f * Ui;
	Panel(X, Y, Mw, Hh, 0.9f);
	const float Pad = 14.f * Ui;
	const float K = FMath::Min((Mw - 2.f * Pad) / static_cast<float>(M->Geo.MapW), (Hh - 2.f * Pad) / static_cast<float>(M->Geo.MapH));
	const float Ox = X + (Mw - static_cast<float>(M->Geo.MapW) * K) * 0.5f, Oy = Y + (Hh - static_cast<float>(M->Geo.MapH) * K) * 0.5f;
	const FVector HP = H->GetActorLocation();
	const FString Here(UTF8_TO_TCHAR(M->Geo.RegionAt(velorne::P2{HP.X / 100.0, HP.Y / 100.0}).c_str()));
	FString HereName;
	for (const velorne::GeoRegion& R : M->Geo.Regions)
	{
		const bool bHere = UTF8_TO_TCHAR(R.Id.c_str()) == Here;
		if (bHere) HereName = HudU(R.Name);
		const float Rx = Ox + static_cast<float>(R.X0) * K, Ry = Oy + static_cast<float>(R.Y0) * K, Rw = static_cast<float>(R.X1 - R.X0) * K, Rh = static_cast<float>(R.Y1 - R.Y0) * K;
		Fill(Rx, Ry, Rw, Rh, bHere ? FLinearColor(0.34f, 0.46f, 0.30f, 0.97f) : FLinearColor(0.23f, 0.30f, 0.24f, 0.95f), bHere ? FLinearColor(0.20f, 0.30f, 0.19f, 0.97f) : FLinearColor(0.13f, 0.18f, 0.15f, 0.95f));
		Frame(Rx, Ry, Rw, Rh, bHere ? HudGold : FLinearColor(0.05f, 0.06f, 0.05f, 0.9f), bHere ? FMath::Max(2.f, 2.f * Ui) : 1.f);
		Txt(HudU(R.Name), Rx + 5.f * Ui, Ry + 4.f * Ui, FLinearColor(1.f, 1.f, 0.9f), 0.85f);
	}
	auto Pt = [&](double Px, double Py) { return FVector2D(Ox + Px * K, Oy + Py * K); };
	for (const velorne::RoadNet::Road& Rd : M->Net.Roads)
		for (size_t i = 0; i + 1 < Rd.Pts.size(); ++i)
		{ const FVector2D A = Pt(Rd.Pts[i].X, Rd.Pts[i].Y), B = Pt(Rd.Pts[i + 1].X, Rd.Pts[i + 1].Y); DrawLine(A.X, A.Y, B.X, B.Y, FLinearColor(0.78f, 0.66f, 0.45f), FMath::Max(1.5f, static_cast<float>(Rd.W) * K)); }
	const FLinearColor Cols[5] = {FLinearColor(1.f, 0.82f, 0.3f), FLinearColor(1.f, 0.55f, 0.25f), FLinearColor(0.75f, 0.75f, 0.82f), FLinearColor(0.95f, 0.95f, 0.95f), FLinearColor(0.6f, 0.45f, 0.85f)};
	int32 Ci = 0;
	for (const velorne::NamedRoute& NR : M->Named.Built)
	{
		const FLinearColor Cc = Cols[Ci++ % 5];
		for (const velorne::NamedLeg& L : NR.Legs)
			for (size_t i = 0; i + 1 < L.Path.size(); ++i)
			{ if (!L.Road && (i % 2)) continue; const FVector2D A = Pt(L.Path[i].X, L.Path[i].Y), B = Pt(L.Path[i + 1].X, L.Path[i + 1].Y); DrawLine(A.X, A.Y, B.X, B.Y, Cc, 3.f); }
	}
	for (const velorne::GeoPassage& Pa : M->Geo.Passages)
	{
		const FVector2D A = Pa.Axis == "x" ? Pt(Pa.At, Pa.From) : Pt(Pa.From, Pa.At), B = Pa.Axis == "x" ? Pt(Pa.At, Pa.To) : Pt(Pa.To, Pa.At);
		DrawLine(A.X, A.Y, B.X, B.Y, Pa.Gate ? FLinearColor(1.f, 0.4f, 0.3f) : FLinearColor(1.f, 0.85f, 0.4f), 3.f);
	}
	for (const velorne::GeoTravel& T : M->Geo.Travel) { const FVector2D A = Pt(T.X, T.Y); Diamond(A.X, A.Y, 5.f * Ui, FLinearColor(0.55f, 0.8f, 1.f)); }
	const FVector2D Me = Pt(HP.X / 100.0, HP.Y / 100.0);
	Diamond(Me.X, Me.Y, 8.f * Ui, FLinearColor::White); Diamond(Me.X, Me.Y, 5.f * Ui, FLinearColor(0.35f, 0.85f, 1.f));
	// légende réelle
	const float Lx = X + Mw + 14.f * Ui;
	Panel(Lx, Y, Lw, Hh, 0.9f);
	float Ty = Y + 14.f * Ui;
	Txt(TEXT("Légende"), Lx + 14.f * Ui, Ty, Ivory, 1.1f, true); Ty += 34.f * Ui;
	auto Leg = [&](const FLinearColor& Col, const TCHAR* L, bool bDiamond)
	{
		if (bDiamond) Diamond(Lx + 22.f * Ui, Ty + 8.f * Ui, 6.f * Ui, Col); else DrawRect(Col, Lx + 14.f * Ui, Ty + 6.f * Ui, 16.f * Ui, 4.f * Ui);
		Txt(L, Lx + 40.f * Ui, Ty, Mist, 0.85f); Ty += 22.f * Ui;
	};
	Leg(FLinearColor(0.35f, 0.85f, 1.f), TEXT("Toi"), true);
	Leg(FLinearColor(0.55f, 0.8f, 1.f), TEXT("Destination de voyage"), true);
	Leg(FLinearColor(1.f, 0.85f, 0.4f), TEXT("Passage"), false);
	Leg(FLinearColor(1.f, 0.4f, 0.3f), TEXT("Porte"), false);
	Leg(FLinearColor(0.78f, 0.66f, 0.45f), TEXT("Chemin"), false);
	Ty += 8.f * Ui;
	Txt(TEXT("Routes"), Lx + 14.f * Ui, Ty, Ivory, 0.95f); Ty += 22.f * Ui;
	Leg(Cols[0], TEXT("Royale"), false); Leg(Cols[1], TEXT("Caravanes d'Arkhan"), false); Leg(Cols[2], TEXT("Métaux"), false); Leg(Cols[3], TEXT("Sel"), false); Leg(Cols[4], TEXT("Souterrains"), false);
	Txt(TEXT("pointillés : piste"), Lx + 14.f * Ui, Ty, GoldDim, 0.8f); Ty += 30.f * Ui;
	if (!HereName.IsEmpty()) { Txt(TEXT("Position"), Lx + 14.f * Ui, Ty, Ivory, 0.95f); Ty += 22.f * Ui; Txt(HereName, Lx + 14.f * Ui, Ty, HudGold, 0.95f); }
	ScreenHint = TEXT("Carte : la fermeture se fait avec la touche de carte ou le bouton de retour");
}

void AVelorneHUD::ScreenSheet(AVelorneCharacter* H, float X, float Y, float W)
{
	const float Hh = ContentH;
	velorne::Progression& P = H->GetHeroStateMutable().Prog;
	const velorne::HeroState& S = H->GetHeroState();
	UVelorneCombatSubsystem* C = GetWorld()->GetSubsystem<UVelorneCombatSubsystem>();
	FString Tip;
	// identité : bannière, nom, niveau, expérience, race
	Tex(TEXT("ui_embleme"), X + 4.f * Ui, Y + 4.f * Ui, 104.f * Ui, 130.f * Ui);
	const float Ix = X + 130.f * Ui;
	Txt(H->HeroName, Ix, Y + 6.f * Ui, Ivory, 2.1f, true);
	Txt(FString::Printf(TEXT("Niveau %d"), P.Level), Ix, Y + 50.f * Ui, Ivory, 1.35f);
	const double Need = static_cast<double>(velorne::Progression::XpToNext(P.Level));
	Bar(Ix, Y + 84.f * Ui, 300.f * Ui, 9.f * Ui, Need > 0.0 ? static_cast<float>(static_cast<double>(P.XpInLevel) / Need) : 1.f, HudGold, FString());
	const FString Ex = FString::Printf(TEXT("EXP : %s / %s"), *HudThousands(P.XpInLevel), *HudThousands(static_cast<int64>(Need)));
	Txt(Ex, Ix + (300.f * Ui - TextW(Ex, 1.0f)) * 0.5f, Y + 100.f * Ui, Mist, 1.0f);
	DrawRect(FLinearColor(GoldDim.R, GoldDim.G, GoldDim.B, 0.5f), Ix, Y + 128.f * Ui, 300.f * Ui, 1.f);
	Diamond(Ix + 150.f * Ui, Y + 128.f * Ui, 3.f * Ui, HudGold);
	if (const velorne::RaceDef* Rd = velorne::FindRace(H->RaceSt.Id))
	{
		Tex(TEXT("icone_perso"), Ix, Y + 140.f * Ui, 20.f * Ui, 20.f * Ui);
		Txt(FString::Printf(TEXT("Race : %s"), *HudU(Rd->Name)), Ix + 28.f * Ui, Y + 140.f * Ui, Ivory, 1.05f);
	}
	// emplacements d'équipement : deux colonnes de part et d'autre du héros (dix catégories réelles du jeu)
	const float Sl = FMath::Min(Hh * 0.094f, 88.f * Ui), Gp = 7.f * Ui;
	const float Ya = Y + Hh * 0.36f;
	for (int32 i = 0; i < 5; ++i) EquipSlot(H, i, X + 0.012f * W + 36.f * Ui, Ya + i * (Sl + Gp), Sl, Tip);
	for (int32 i = 0; i < 5; ++i) EquipSlot(H, 5 + i, X + 0.235f * W, Ya + i * (Sl + Gp), Sl, Tip);
	if (!Tip.IsEmpty())
	{
		TArray<FString> Parts; Tip.ParseIntoArray(Parts, TEXT("  ·  "), true);
		const float Tw2 = 340.f * Ui, Tx2 = X + 0.012f * W + 36.f * Ui + Sl + 14.f * Ui, Ty2 = Ya;
		Panel(Tx2, Ty2, Tw2, 40.f * Ui + Parts.Num() * 20.f * Ui, 0.95f);
		float Yy = Ty2 + 16.f * Ui;
		for (int32 i = 0; i < Parts.Num(); ++i) { Txt(Parts[i], Tx2 + 18.f * Ui, Yy, i == 0 ? HudGold : Mist, i == 0 ? 1.1f : 0.95f, i == 0); Yy += (i == 0 ? 26.f : 20.f) * Ui; }
	}
	// aide de rotation (bas gauche, comme la référence)
	Medal(TEXT("R"), X + 52.f * Ui, Y + Hh - 14.f * Ui, 26.f * Ui);
	Txt(TEXT("Faire tourner"), X + 72.f * Ui, Y + Hh - 23.f * Ui, Ivory, 1.0f);
	Txt(TEXT("Molette : zoom"), X + 220.f * Ui, Y + Hh - 23.f * Ui, Ivory, 1.0f);
	// colonne de droite : ressources (libellé, barre fine, valeur à droite)
	const float Rx = X + W * 0.665f, Rw = W - (Rx - X);
	{
		struct FRes { const TCHAR* Icon; const TCHAR* Name; float Ratio; FLinearColor Col; FString Val; };
		const FRes Rs[3] = {
			{TEXT("res_pv"), TEXT("PV"), static_cast<float>(S.Health.Value / FMath::Max(1.0, S.Health.Max)), FLinearColor(0.80f, 0.10f, 0.10f), FString::Printf(TEXT("%s / %s"), *HudThousands(static_cast<int64>(S.Health.Value)), *HudThousands(static_cast<int64>(S.Health.Max)))},
			{TEXT("res_pm"), TEXT("PM"), C ? C->GetMana() / FMath::Max(1.f, C->GetMaxMana()) : 0.f, FLinearColor(0.14f, 0.50f, 0.97f), C ? FString::Printf(TEXT("%s / %s"), *HudThousands(static_cast<int64>(C->GetMana())), *HudThousands(static_cast<int64>(C->GetMaxMana()))) : FString(TEXT("—"))},
			{TEXT("res_end"), TEXT("Endurance"), static_cast<float>(S.Stamina.Value / FMath::Max(1.0, S.Stamina.Max)), FLinearColor(0.90f, 0.66f, 0.12f), FString::Printf(TEXT("%.0f / %.0f"), S.Stamina.Value, S.Stamina.Max)}};
		for (int32 k = 0; k < 3; ++k)
		{
			const float Ry = Y + 8.f * Ui + k * 52.f * Ui, Bx = Rx + W * 0.04f + 44.f * Ui;
			Tex(Rs[k].Icon, Rx + W * 0.04f, Ry + 6.f * Ui, 34.f * Ui, 34.f * Ui);
			Txt(Rs[k].Name, Bx, Ry, Mist, 0.9f);
			const float Vw = TextW(Rs[k].Val, 1.15f);
			const float Bw = Rw - (Bx - Rx) - Vw - 30.f * Ui;
			Bar(Bx, Ry + 22.f * Ui, Bw, 9.f * Ui, Rs[k].Ratio, Rs[k].Col, FString());
			Txt(Rs[k].Val, X + W - Vw - 8.f * Ui, Ry + 12.f * Ui, Ivory, 1.15f);
		}
	}
	// attributs
	const float Ay = Y + Hh * 0.215f, Ah = Hh * 0.355f;
	Panel(Rx, Ay, Rw, Ah, 0.82f);
	Txt(TEXT("Attributs"), Rx + 26.f * Ui, Ay + 18.f * Ui, Ivory, 1.45f, true);
	{
		const FString Pr = FString::Printf(TEXT("Points restants :  %d"), P.AttrPoints);
		Txt(Pr, Rx + Rw - TextW(Pr, 1.1f) - 66.f * Ui, Ay + 22.f * Ui, P.AttrPoints > 0 ? Ivory : Mist, 1.1f);
		const float Dx = Rx + Rw - 38.f * Ui, Dy = Ay + 32.f * Ui;
		Diamond(Dx, Dy, 15.f * Ui, P.AttrPoints > 0 ? HudGold : GoldDim); Diamond(Dx, Dy, 12.f * Ui, FLinearColor(0.04f, 0.04f, 0.05f, 1.f));
		Txt(TEXT("+"), Dx - TextW(TEXT("+"), 1.3f, true) * 0.5f, Dy - 10.f * Tx, P.AttrPoints > 0 ? HudGold : GoldDim, 1.3f, true);
	}
	static const TCHAR* ANames[5] = {TEXT("Force"), TEXT("Magie"), TEXT("Intelligence"), TEXT("Vitalité"), TEXT("Agilité")};
	static const TCHAR* AIcons[5] = {TEXT("attr_force"), TEXT("attr_magie"), TEXT("attr_intelligence"), TEXT("attr_vitalite"), TEXT("attr_agilite")};
	const float RowH = (Ah - 76.f * Ui) / 5.f;
	for (int32 A = 0; A < 5; ++A)
	{
		const float Ry = Ay + 64.f * Ui + A * RowH;
		if (A < 4) DrawRect(FLinearColor(GoldDim.R, GoldDim.G, GoldDim.B, 0.25f), Rx + 26.f * Ui, Ry + RowH - 1.f, Rw - 52.f * Ui, 1.f);
		const float Is = FMath::Min(RowH - 8.f * Ui, 32.f * Ui);
		Tex(AIcons[A], Rx + 30.f * Ui, Ry + (RowH - Is) * 0.5f, Is, Is);
		Txt(ANames[A], Rx + 78.f * Ui, Ry + (RowH - 17.f * Tx) * 0.5f, Ivory, 1.25f);
		const FString V = FString::Printf(TEXT("%d"), P.Value(static_cast<velorne::Attr>(A)));
		Txt(V, Rx + Rw - 82.f * Ui - TextW(V, 1.3f), Ry + (RowH - 17.f * Tx) * 0.5f, Ivory, 1.3f);
		const float Bs = FMath::Min(RowH - 12.f * Ui, 26.f * Ui), Bx = Rx + Rw - Bs - 30.f * Ui, By = Ry + (RowH - Bs) * 0.5f;
		const bool bCan = P.AttrPoints > 0 && P.Invested[A] < velorne::Progression::MaxInvest;
		const bool bHov = bCan && Mx >= Bx && Mx <= Bx + Bs && My >= By && My <= By + Bs;
		Fill(Bx, By, Bs, Bs, bHov ? FLinearColor(0.30f, 0.22f, 0.08f, 1.f) : FLinearColor(0.08f, 0.08f, 0.10f, 0.9f), FLinearColor(0.03f, 0.03f, 0.04f, 0.9f));
		Frame(Bx, By, Bs, Bs, bCan ? Ivory : GoldDim, FMath::Max(1.f, Ui));
		Txt(TEXT("+"), Bx + (Bs - TextW(TEXT("+"), 1.2f)) * 0.5f, By + (Bs - 16.f * Tx) * 0.5f, bCan ? Ivory : GoldDim, 1.2f);
		if (bCan && bClick && bHov) H->InvestAttribute(A);
	}
	// statistiques secondaires (réelles)
	const velorne::Bonus Bn = H->Pack.Total();
	const float By2 = Ay + Ah + 12.f * Ui, Bh2 = Y + Hh - 44.f * Ui - By2, Sw = Rw * 0.54f;
	Panel(Rx - 12.f * Ui, By2, Sw, Bh2, 0.82f);
	float Sy = By2 + 18.f * Ui;
	const float Sx = Rx + 8.f * Ui, Sr = Rx - 12.f * Ui + Sw - 26.f * Ui;
	Txt(TEXT("Statistiques secondaires"), Sx, Sy, Ivory, 1.2f, true); Sy += 36.f * Ui;
	const float Lh = FMath::Min(26.f * Ui, (By2 + Bh2 - 16.f * Ui - Sy) / 12.f);
	auto Line = [&](const TCHAR* Icon, const FString& Lab, const FString& Val)
	{
		Tex(Icon ? Icon : TEXT("ui_puce"), Sx, Sy - 1.f * Ui, 20.f * Ui, 20.f * Ui);
		Txt(Lab, Sx + 30.f * Ui, Sy, Mist, 1.0f);
		Txt(Val, Sr - TextW(Val, 1.0f), Sy, Ivory, 1.0f);
		Sy += Lh;
	};
	Line(TEXT("stat_defphys"), TEXT("Défense physique"), FString::Printf(TEXT("%.0f"), Bn.Def));
	Line(TEXT("stat_defmag"), TEXT("Défense magique"), FString::Printf(TEXT("%.0f"), Bn.Mdef));
	Line(TEXT("attr_force"), TEXT("Dégâts physiques"), FString::Printf(TEXT("+%.1f %%"), P.PhysBonus() * 100.0));
	Line(TEXT("attr_magie"), TEXT("Puissance magique"), FString::Printf(TEXT("+%.1f %%"), P.MagBonus() * 100.0));
	Line(TEXT("attr_agilite"), TEXT("Vitesse"), FString::Printf(TEXT("+%.1f %%"), P.SpeedBonus() * 100.0));
	Line(TEXT("res_end"), TEXT("Coût d'esquive"), FString::Printf(TEXT("−%.1f %%"), P.DodgeCostReduction() * 100.0));
	Line(TEXT("slot_bouclier"), TEXT("Parade"), FString::Printf(TEXT("+%.1f %%"), P.ParryBonus() * 100.0));
	Line(TEXT("icone_vent"), TEXT("Lévitation maximale"), FString::Printf(TEXT("%.0f"), P.MaxLevitation()));
	Line(TEXT("res_pv"), TEXT("Régénération PV"), FString::Printf(TEXT("+%.1f /s"), Bn.RegenHp));
	Line(TEXT("res_pm"), TEXT("Régénération PM"), FString::Printf(TEXT("+%.1f /s"), Bn.RegenMp));
	Line(TEXT("slot_arme"), TEXT("Score d'équipement"), FString::Printf(TEXT("%.0f"), Bn.Def + Bn.Mdef + Bn.Hp * 0.1 + Bn.Mp * 0.1 + Bn.PhysPct * 2.0));
	Line(TEXT("attr_intelligence"), TEXT("XP totale reçue"), HudThousands(P.TotalXp));
	// compétences
	const float Cx2 = Rx - 12.f * Ui + Sw + 12.f * Ui, Cw2 = X + W - Cx2;
	const float Kh = Bh2 * 0.56f;
	Panel(Cx2, By2, Cw2, Kh, 0.82f);
	Tex(TEXT("icone_epee"), Cx2 + 20.f * Ui, By2 + 16.f * Ui, 26.f * Ui, 26.f * Ui);
	Txt(TEXT("Compétences"), Cx2 + 54.f * Ui, By2 + 18.f * Ui, Ivory, 1.15f, true);
	const FString Pd = FString::Printf(TEXT("Points disponibles : %d"), P.SkillPoints);
	Txt(Pd, Cx2 + (Cw2 - TextW(Pd, 1.05f)) * 0.5f, By2 + 64.f * Ui, Ivory, 1.05f);
	if (Button(TEXT("Voir les magies   ›"), Cx2 + 22.f * Ui, By2 + Kh - 62.f * Ui, Cw2 - 44.f * Ui, 40.f * Ui)) Screen = EScreen::Magic;
	// équipement : bonus réels portés
	const float Ey = By2 + Kh + 10.f * Ui, Eh = Bh2 - Kh - 10.f * Ui;
	Panel(Cx2, Ey, Cw2, Eh, 0.82f);
	Tex(TEXT("slot_arme"), Cx2 + 20.f * Ui, Ey + 14.f * Ui, 26.f * Ui, 26.f * Ui);
	Txt(TEXT("Équipement"), Cx2 + 54.f * Ui, Ey + 16.f * Ui, Ivory, 1.15f, true);
	Txt(FString::Printf(TEXT("+%.0f PV  ·  +%.0f PM  ·  +%.1f %% dégâts"), Bn.Hp, Bn.Mp, Bn.PhysPct), Cx2 + 22.f * Ui, Ey + 52.f * Ui, Ivory, 0.95f);
	ScreenHint.Empty();
}

void AVelorneHUD::ScreenInventory(AVelorneCharacter* H, UVelorneCombatSubsystem* C, float X, float Y, float W)
{
	velorne::Inventory& P = H->Pack;
	APlayerController* PC = GetOwningPlayerController();
	const float Hh = ContentH;
	Txt(TEXT("Inventaire"), X, Y, HudGold, 1.6f, true);
	const FString Gold = FString::Printf(TEXT("Or : %s"), *HudThousands(H->GetHeroState().Gold));
	const float GridR = X + FMath::Min(W * 0.64f, 7.f * 86.f * Ui + 36.f * Ui);
	Txt(Gold, GridR - TextW(Gold, 1.1f), Y + 6.f * Ui, HudGold, 1.1f);
	// filtres
	static const TCHAR* Filters[4] = {TEXT("Tout"), TEXT("Équipement"), TEXT("Consommables"), TEXT("Autres")};
	float Fx = X;
	const float Fy = Y + 38.f * Ui;
	for (int32 i = 0; i < 4; ++i)
	{
		const float Fw = TextW(Filters[i], 0.95f) + 36.f * Ui;
		if (Button(Filters[i], Fx, Fy, Fw, 30.f * Ui, InvFilter == i)) { InvFilter = i; InvScroll = 0; }
		Fx += Fw + 6.f * Ui;
	}
	// liste filtrée : « Tout » garde les cases du sac (vides comprises)
	auto Kind = [](const velorne::ItemDef* D) -> int32
	{
		if (!D) return 3;
		velorne::UseEffect E;
		if (D->Equipable()) return 1;
		return velorne::ConsumableEffect(D->Id, E) ? 2 : 3;
	};
	TArray<int32> Idx;
	for (int32 i = 0; i < velorne::Inventory::Capacity; ++i)
	{
		const velorne::Inst& St = P.Bag[static_cast<size_t>(i)];
		if (InvFilter == 0) { Idx.Add(i); continue; }
		if (St.N > 0 && Kind(velorne::FindItem(St.Id)) == InvFilter) Idx.Add(i);
	}
	const int32 Cols = 7;
	const float Gp = 6.f * Ui, GridW = W * 0.64f, Gy = Fy + 42.f * Ui;
	const float CellSz = FMath::Min((GridW - (Cols - 1) * Gp) / Cols, 86.f * Ui);
	const int32 RowsVis = FMath::Max(1, static_cast<int32>((Y + Hh - 8.f * Ui - Gy) / (CellSz + Gp)));
	const int32 RowsTot = (Idx.Num() + Cols - 1) / Cols;
	const bool bOverGrid = Mx >= X && Mx <= X + GridW && My >= Gy;
	if (PC && bOverGrid)
	{
		if (PC->WasInputKeyJustPressed(EKeys::MouseScrollDown)) ++InvScroll;
		if (PC->WasInputKeyJustPressed(EKeys::MouseScrollUp)) --InvScroll;
	}
	// manette : croix directionnelle pour se déplacer dans la grille, bouton du bas pour agir
	bool bPadAct = false;
	if (PC)
	{
		int32 Pos = Idx.IndexOfByKey(InvSel);
		if (Pos == INDEX_NONE && Idx.Num() > 0 && (PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Right) || PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Left) || PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Down) || PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Up))) { InvSel = Idx[0]; Pos = 0; }
		else if (Pos != INDEX_NONE)
		{
			int32 N = Pos;
			if (PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Right)) N = Pos + 1;
			if (PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Left)) N = Pos - 1;
			if (PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Down)) N = Pos + Cols;
			if (PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Up)) N = Pos - Cols;
			if (N != Pos && Idx.IsValidIndex(N)) { InvSel = Idx[N]; const int32 Row = N / Cols; if (Row < InvScroll) InvScroll = Row; if (Row >= InvScroll + RowsVis) InvScroll = Row - RowsVis + 1; }
		}
		bPadAct = PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Bottom);
	}
	InvScroll = FMath::Clamp(InvScroll, 0, FMath::Max(0, RowsTot - RowsVis));
	auto Act = [&](int32 I)
	{
		const velorne::Inst& St = P.Bag[static_cast<size_t>(I)];
		const velorne::ItemDef* D = St.N > 0 ? velorne::FindItem(St.Id) : nullptr;
		if (!D) return;
		velorne::UseEffect E;
		if (D->Equipable()) { if (P.Equip(I)) { H->RefreshEquipment(); if (D->Where == velorne::Slot::Weapon && !D->Style.empty() && C) C->EquipStyle(HudU(D->Style)); } }
		else if (velorne::ConsumableEffect(D->Id, E)) H->UseItem(HudU(D->Id));
		else H->AddMessage(TEXT("Matériau ou objet de quête : rien à faire ici (forge et artisanat l'utilisent)"), 2.5f);
	};
	for (int32 r = 0; r < RowsVis; ++r)
		for (int32 c = 0; c < Cols; ++c)
		{
			const int32 K = (InvScroll + r) * Cols + c;
			if (!Idx.IsValidIndex(K)) break;
			const int32 I = Idx[K];
			const float Bx = X + c * (CellSz + Gp), By = Gy + r * (CellSz + Gp);
			const velorne::Inst& St = P.Bag[static_cast<size_t>(I)];
			const velorne::ItemDef* D = St.N > 0 ? velorne::FindItem(St.Id) : nullptr;
			const bool bHover = Mx >= Bx && Mx <= Bx + CellSz && My >= By && My <= By + CellSz;
			const bool bSel = InvSel == I;
			const FLinearColor Rc = D ? HudRarity(D->Rarity) : GoldDim;
			Cell(Bx, By, CellSz, D ? Rc : FLinearColor(0.f, 0.f, 0.f, 0.f), bSel);
			if (D)
			{
				Tex(HudItemIcon(D), Bx + CellSz * 0.14f, By + CellSz * 0.10f, CellSz * 0.72f, CellSz * 0.72f);   // couleurs propres de l'icône ; la rareté passe par le liseré de la case
				if (St.N > 1) { const FString Cn = FString::Printf(TEXT("%d"), St.N); Txt(Cn, Bx + CellSz - TextW(Cn, 0.85f) - 5.f * Ui, By + CellSz - 17.f * Ui, Ivory, 0.85f); }
				else if (St.Lvl > 0) Txt(FString::Printf(TEXT("+%d"), St.Lvl), Bx + 5.f * Ui, By + 4.f * Ui, HudGold, 0.8f);
			}
			if (bSel) Frame(Bx + CellSz * 0.04f, By + CellSz * 0.04f, CellSz * 0.92f, CellSz * 0.92f, HudGold, FMath::Max(2.f, 2.f * Ui));
			else if (bHover) Frame(Bx + CellSz * 0.07f, By + CellSz * 0.07f, CellSz * 0.86f, CellSz * 0.86f, Ivory, FMath::Max(1.f, Ui));
			if (bHover && bClick && PC && PC->WasInputKeyJustPressed(EKeys::LeftMouseButton)) InvSel = I;
		}
	if (RowsTot > RowsVis)
	{
		const float Th = RowsVis * (CellSz + Gp), Sx = X + Cols * (CellSz + Gp) + 2.f * Ui;
		DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.5f), Sx, Gy, 4.f * Ui, Th);
		DrawRect(GoldDim, Sx, Gy + Th * (static_cast<float>(InvScroll) / RowsTot), 4.f * Ui, Th * (static_cast<float>(RowsVis) / RowsTot));
	}
	Txt(FString::Printf(TEXT("%d / %d places utilisées"), velorne::Inventory::Capacity - P.FreeSlots(), velorne::Inventory::Capacity), X, Y + Hh - 4.f * Ui - 14.f * Tx, GoldDim, 0.85f);
	// colonne de droite : emplacements portés, puis détails
	const float Rx = X + W * 0.68f, Rw = W * 0.32f;
	FString Tip;
	// centre : le héros (vraie image du jeu) entre ses deux colonnes d'équipement, comme la référence
	const float Mx0 = GridR + 30.f * Ui, Mx1 = Rx - 24.f * Ui;
	const float Es = FMath::Min(66.f * Ui, (Hh - 40.f * Ui) / 5.f - 10.f * Ui), Eg = 10.f * Ui;
	const float Ey0 = Y + (Hh - (5.f * Es + 4.f * Eg)) * 0.5f;
	if (Mx1 - Mx0 > 2.f * Es + 120.f * Ui)
	{
		const float Px0 = Mx0 + Es + 14.f * Ui, Pw = Mx1 - Es - 14.f * Ui - Px0;
		DrawModel(H, Px0, Y + 4.f * Ui, Pw, Hh - 8.f * Ui);
		Frame(Px0, Y + 4.f * Ui, Pw, Hh - 8.f * Ui, FLinearColor(GoldDim.R, GoldDim.G, GoldDim.B, 0.6f), 1.f);
		for (int32 i = 0; i < 5; ++i) EquipSlot(H, i, Mx0, Ey0 + i * (Es + Eg), Es, Tip);
		for (int32 i = 0; i < 5; ++i) EquipSlot(H, 5 + i, Mx1 - Es, Ey0 + i * (Es + Eg), Es, Tip);
	}
	else for (int32 i = 0; i < velorne::SlotCount; ++i) EquipSlot(H, i, Mx0 + (i % 5) * (Es + 8.f * Ui), Y + (i / 5) * (Es + 8.f * Ui), Es, Tip);
	const float Dy = Y, Dh = Hh - 4.f * Ui;
	Panel(Rx, Dy, Rw, Dh, 0.88f);
	const velorne::Inst* Sel = (InvSel >= 0 && P.Bag[static_cast<size_t>(InvSel)].N > 0) ? &P.Bag[static_cast<size_t>(InvSel)] : nullptr;
	const velorne::ItemDef* SD = Sel ? velorne::FindItem(Sel->Id) : nullptr;
	const FString Full = !Tip.IsEmpty() ? Tip : (Sel ? HudDescribe(*Sel) : FString());
	float Ty = Dy + 14.f * Ui;
	const float Tw = Rw - 28.f * Ui;
	if (Full.IsEmpty()) { Txt(TEXT("Survole un emplacement ou choisis un objet du sac pour voir ses détails."), Rx + 14.f * Ui, Ty, GoldDim, 0.9f); }
	else
	{
		TArray<FString> Parts; Full.ParseIntoArray(Parts, TEXT("  ·  "), true);
		const FLinearColor Nc = (Tip.IsEmpty() && SD) ? HudRarity(SD->Rarity) : Ivory;
		if (Tip.IsEmpty() && SD) Tex(HudItemIcon(SD), Rx + 14.f * Ui, Ty, 52.f * Ui, 52.f * Ui);
		const float Nx = Rx + 14.f * Ui + ((Tip.IsEmpty() && SD) ? 62.f * Ui : 0.f);
		if (Parts.Num() > 0) Txt(Parts[0], Nx, Ty, Nc, 1.4f, true);
		if (Parts.Num() > 1) Txt(Parts[1], Nx, Ty + 32.f * Ui, Mist, 1.05f);
		Ty += ((Tip.IsEmpty() && SD) ? 68.f : 56.f) * Ui;
		DrawRect(FLinearColor(GoldDim.R, GoldDim.G, GoldDim.B, 0.6f), Rx + 14.f * Ui, Ty - 6.f * Ui, Tw, 1.f);
		for (int32 i = 2; i < Parts.Num(); ++i) { Diamond(Rx + 20.f * Ui, Ty + 11.f * Ui, 3.f * Ui, HudGold); Txt(Parts[i], Rx + 32.f * Ui, Ty, Ivory, 1.05f); Ty += 26.f * Ui; }
		if (Tip.IsEmpty() && SD && !SD->Desc.empty())
		{
			Ty += 6.f * Ui;
			TArray<FString> Ls; Wrap(HudU(SD->Desc), Tw, 0.95f, Ls);
			for (const FString& L : Ls) { if (Ty > Dy + Dh - 80.f * Ui) break; Txt(L, Rx + 14.f * Ui, Ty, FLinearColor(0.72f, 0.74f, 0.80f), 0.95f); Ty += 22.f * Ui; }
		}
		if (Tip.IsEmpty() && SD)
		{
			velorne::UseEffect E;
			const bool bEq = SD->Equipable(), bUse = velorne::ConsumableEffect(SD->Id, E);
			if (bEq || bUse)
			{
				if (Button(bEq ? TEXT("Équiper") : TEXT("Utiliser"), Rx + 14.f * Ui, Dy + Dh - 48.f * Ui, Tw, 36.f * Ui) || bPadAct) Act(InvSel);
			}
			else Txt(TEXT("Matériau ou objet de quête : utilisé par la forge, l'artisanat ou les quêtes."), Rx + 14.f * Ui, Dy + Dh - 40.f * Ui, GoldDim, 0.8f);
		}
	}
	ScreenHint = TEXT("Clic : choisir   ·   molette : défiler   ·   manette : croix directionnelle et bouton du bas   ·   clic sur un emplacement porté : retirer");
}

void AVelorneHUD::ScreenMagic(AVelorneCharacter* H, UVelorneCombatSubsystem* C, float X, float Y, float W)
{
	const float Hh = ContentH;
	Txt(TEXT("Magies"), X, Y, HudGold, 1.6f, true);
	const bool bHas = !H->Magic.IsEmpty();
	const FString Fam = bHas ? (C ? C->FamilyName(H->Magic) : H->Magic) : FString();
	const FString Ic = bHas ? IconForFamily(Fam) : FString(TEXT("icone_arcane"));
	// liste : une seule magie à la fois (règle des Pierres de Nyx)
	const float Lw = W * 0.24f, Ly = Y + 44.f * Ui;
	Panel(X, Ly, Lw, Hh - 52.f * Ui, 0.85f);
	Txt(TEXT("Magie portée"), X + 14.f * Ui, Ly + 12.f * Ui, Ivory, 1.05f, true);
	if (bHas)
	{
		Slice(TEXT("ui_bouton_actif"), X + 14.f * Ui, Ly + 50.f * Ui, Lw - 28.f * Ui, 62.f * Ui, 32.f, 10.f * Ui);
		Tex(Ic, X + 16.f * Ui, Ly + 50.f * Ui, 46.f * Ui, 46.f * Ui);
		Txt(Fam, X + 70.f * Ui, Ly + 52.f * Ui, HudGold, 1.0f);
		Txt(FString::Printf(TEXT("Palier %d"), H->MagicTier), X + 70.f * Ui, Ly + 74.f * Ui, Mist, 0.85f);
	}
	else Txt(TEXT("Aucune magie pour l'instant."), X + 14.f * Ui, Ly + 50.f * Ui, GoldDim, 0.9f);
	// illustration centrale (icône de la famille, provisoire)
	const float Cx = X + Lw + 14.f * Ui, Cw = W * 0.34f;
	Panel(Cx, Ly, Cw, Hh - 52.f * Ui, 0.7f);
	{
		const float Sz = FMath::Min(Cw * 0.62f, (Hh - 52.f * Ui) * 0.5f);
		if (bHas) Tex(TEXT("ui_halo"), Cx + Cw * 0.5f - Sz, Ly + (Hh - 52.f * Ui) * 0.40f - Sz, Sz * 2.f, Sz * 2.f, FLinearColor(1.f, 0.55f, 0.2f, 0.6f), false, false, BLEND_Additive);
		Disc(Cx + Cw * 0.5f, Ly + (Hh - 52.f * Ui) * 0.40f, Sz * 0.62f, FLinearColor(0.02f, 0.025f, 0.04f, 1.f));
		Tex(Ic, Cx + (Cw - Sz) * 0.5f, Ly + (Hh - 52.f * Ui) * 0.40f - Sz * 0.5f, Sz, Sz, bHas ? FLinearColor::White : FLinearColor(0.5f, 0.5f, 0.5f, 0.5f));
		const FString T = bHas ? Fam : FString(TEXT("Aucune magie"));
		Txt(T, Cx + (Cw - TextW(T, 1.5f, true)) * 0.5f, Ly + (Hh - 52.f * Ui) * 0.40f + Sz * 0.58f, HudGold, 1.5f, true);
		Txt(TEXT("illustration provisoire"), Cx + (Cw - TextW(TEXT("illustration provisoire"), 0.75f)) * 0.5f, Ly + Hh - 52.f * Ui - 24.f * Ui, GoldDim, 0.75f);
	}
	// détails
	const float Dx = Cx + Cw + 14.f * Ui, Dw = X + W - Dx;
	Panel(Dx, Ly, Dw, Hh - 52.f * Ui, 0.85f);
	float Ty = Ly + 14.f * Ui;
	Txt(TEXT("Détails"), Dx + 14.f * Ui, Ty, Ivory, 1.05f, true); Ty += 34.f * Ui;
	Txt(FString::Printf(TEXT("Magie active : %s"), bHas ? *Fam : TEXT("aucune")), Dx + 14.f * Ui, Ty, ArcaneBlue, 0.95f); Ty += 22.f * Ui;
	Txt(FString::Printf(TEXT("Palier : %d"), H->MagicTier), Dx + 14.f * Ui, Ty, Mist, 0.95f); Ty += 22.f * Ui;
	if (C) { Txt(FString::Printf(TEXT("Mana : %.0f / %.0f"), C->GetMana(), C->GetMaxMana()), Dx + 14.f * Ui, Ty, Mist, 0.95f); Ty += 30.f * Ui; }
	TArray<FString> Ls;
	Wrap(TEXT("Une seule magie à la fois. Les Pierres de Nyx relancent la magie : 10 pierres garantissent une relance au moins épique, 50 au moins légendaire. Le joueur accepte ou refuse le résultat : jamais de remplacement automatique."), Dw - 28.f * Ui, 0.85f, Ls);
	for (const FString& L : Ls) { Txt(L, Dx + 14.f * Ui, Ty, GoldDim, 0.85f); Ty += 17.f * Ui; }
	// raccourcis réels des compétences
	const float Sy = Ly + Hh - 52.f * Ui - 120.f * Ui;
	Txt(TEXT("Raccourcis (touches 1 à 0)"), Dx + 14.f * Ui, Sy - 24.f * Ui, Ivory, 0.95f);
	const float Ss = FMath::Min((Dw - 28.f * Ui) / 5.f - 6.f * Ui, 50.f * Ui);
	for (int32 i = 1; i <= 10; ++i)
	{
		const FString Id = H->MagicSlots.IsValidIndex(i - 1) ? H->MagicSlots[i - 1] : FString::Printf(TEXT("F%d"), i);
		const float Cd = C ? C->GetCooldown(Id) : 0.f;
		const float Bx = Dx + 14.f * Ui + ((i - 1) % 5) * (Ss + 6.f * Ui), By = Sy + ((i - 1) / 5) * (Ss * 0.62f + 6.f * Ui);
		const bool bSel = H->GetSelectedSlot() == i;
		Slice(bSel ? TEXT("ui_bouton_actif") : TEXT("ui_bouton"), Bx, By, Ss, Ss * 0.62f, 32.f, 8.f * Ui);
		Txt(FString::Printf(TEXT("%d  %s"), i % 10, *Id.Left(5)), Bx + 4.f * Ui, By + 3.f * Ui, bSel ? HudGold : Mist, 0.7f);
		Txt(Cd > 0.f ? FString::Printf(TEXT("%.1f s"), Cd) : FString(TEXT("prête")), Bx + 4.f * Ui, By + Ss * 0.62f - 15.f * Ui, Cd > 0.f ? FLinearColor(1.f, 0.85f, 0.5f) : GoldDim, 0.7f);
	}
	ScreenHint = TEXT("Les noms d'affichage des compétences sont à valider par le créateur ; les identifiants affichés sont ceux du jeu.");
}

void AVelorneHUD::ScreenQuests(AVelorneCharacter* H, float X, float Y, float W)
{
	const float Hh = ContentH;
	Txt(TEXT("Quêtes"), X, Y, HudGold, 1.6f, true);
	UVelorneNarrativeSubsystem* N = GetGameInstance() ? GetGameInstance()->GetSubsystem<UVelorneNarrativeSubsystem>() : nullptr;
	const TArray<UVelorneNarrativeSubsystem::FQuestCard> All = N ? N->QuestCards() : TArray<UVelorneNarrativeSubsystem::FQuestCard>();
	AVelorneMonde* M = H->GetMonde();
	TArray<FString> Journal;
	if (M && M->Life.Data.IsObject()) for (const std::string& Ln : M->Life.Journal()) Journal.Add(HudU(Ln));
	static const TCHAR* Cats[4] = {TEXT("Principales"), TEXT("Secondaires"), TEXT("Terminées"), TEXT("Journal de Brumeval")};
	TArray<int32> Idx[3];
	for (int32 i = 0; i < All.Num(); ++i) { const auto& Q = All[i]; Idx[Q.bDone ? 2 : (Q.bMain ? 0 : 1)].Add(i); }
	const float Ly = Y + 44.f * Ui, Ph = Hh - 52.f * Ui;
	// catégories
	const float Cw = W * 0.19f;
	Panel(X, Ly, Cw, Ph, 0.85f);
	for (int32 c = 0; c < 4; ++c)
	{
		const int32 Cnt = c < 3 ? Idx[c].Num() : Journal.Num();
		if (Button(FString::Printf(TEXT("%s  (%d)"), Cats[c], Cnt), X + 10.f * Ui, Ly + 12.f * Ui + c * 44.f * Ui, Cw - 20.f * Ui, 36.f * Ui, QuestFilter == c)) { QuestFilter = c; QuestSel = 0; }
	}
	// liste
	const float Lx = X + Cw + 12.f * Ui, Lw = W * 0.30f;
	Panel(Lx, Ly, Lw, Ph, 0.85f);
	if (QuestFilter == 3)
	{
		float Ty = Ly + 14.f * Ui;
		if (Journal.Num() == 0) Txt(TEXT("Rien à noter pour l'instant."), Lx + 14.f * Ui, Ty, GoldDim, 0.95f);
		for (int32 i = 0; i < Journal.Num(); ++i)
		{
			if (Ty > Ly + Ph - 24.f * Ui) { Txt(TEXT("…"), Lx + 14.f * Ui, Ty, GoldDim, 1.f); break; }
			TArray<FString> Ls; Wrap(Journal[i], Lw - 28.f * Ui, i == 0 ? 1.0f : 0.9f, Ls);
			for (const FString& L : Ls) { Txt(L, Lx + 14.f * Ui, Ty, i == 0 ? HudGold : Mist, i == 0 ? 1.0f : 0.9f); Ty += 20.f * Ui; }
			Ty += 4.f * Ui;
		}
		const float Dx = Lx + Lw + 12.f * Ui;
		Panel(Dx, Ly, X + W - Dx, Ph, 0.85f);
		Txt(TEXT("Le journal de Brumeval suit la vie du village : objectifs du jour et rappels réels."), Dx + 14.f * Ui, Ly + 14.f * Ui, GoldDim, 0.85f);
		return;
	}
	const TArray<int32>& L = Idx[QuestFilter];
	QuestSel = FMath::Clamp(QuestSel, 0, FMath::Max(0, L.Num() - 1));
	APlayerController* PC = GetOwningPlayerController();
	if (PC && L.Num() > 0)
	{
		if (PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Down)) QuestSel = FMath::Min(L.Num() - 1, QuestSel + 1);
		if (PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Up)) QuestSel = FMath::Max(0, QuestSel - 1);
	}
	if (L.Num() == 0) Txt(QuestFilter == 2 ? TEXT("Aucune quête terminée.") : TEXT("Aucune quête dans cette catégorie."), Lx + 14.f * Ui, Ly + 14.f * Ui, GoldDim, 0.95f);
	const float Rh = 50.f * Ui;
	const int32 Vis = FMath::Max(1, static_cast<int32>((Ph - 16.f * Ui) / (Rh + 4.f * Ui)));
	const int32 First = FMath::Clamp(QuestSel - Vis + 1, 0, FMath::Max(0, L.Num() - Vis));
	for (int32 k = First; k < L.Num() && k < First + Vis; ++k)
	{
		const auto& Q = All[L[k]];
		const float By = Ly + 8.f * Ui + (k - First) * (Rh + 4.f * Ui);
		const bool bSel = k == QuestSel;
		const bool bHov = Mx >= Lx + 8.f * Ui && Mx <= Lx + Lw - 8.f * Ui && My >= By && My <= By + Rh;
		Slice(bSel ? TEXT("ui_bouton_actif") : TEXT("ui_bouton"), Lx + 12.f * Ui, By, Lw - 24.f * Ui, Rh, 32.f, 10.f * Ui, bHov && !bSel ? FLinearColor(1.3f, 1.25f, 1.15f, 1.f) : FLinearColor::White);
		Diamond(Lx + 24.f * Ui, By + Rh * 0.5f, 6.f * Ui, Q.bDone ? FLinearColor(0.45f, 0.85f, 0.45f) : (Q.bMain ? HudGold : Mist));
		Txt(Q.Title.Left(34), Lx + 40.f * Ui, By + 7.f * Ui, bSel ? HudGold : Ivory, 0.95f);
		Txt(Q.Level > 0 ? FString::Printf(TEXT("Niveau %d"), Q.Level) : FString(), Lx + 40.f * Ui, By + 28.f * Ui, GoldDim, 0.8f);
		if (bHov && bClick) QuestSel = k;
	}
	// détail
	const float Dx = Lx + Lw + 12.f * Ui, Dw = X + W - Dx;
	Panel(Dx, Ly, Dw, Ph, 0.85f);
	if (L.IsValidIndex(QuestSel))
	{
		const auto& Q = All[L[QuestSel]];
		float Ty = Ly + 16.f * Ui;
		Txt(Q.Title, Dx + 16.f * Ui, Ty, HudGold, 1.3f, true); Ty += 36.f * Ui;
		Txt(FString::Printf(TEXT("%s%s%s"), Q.bMain ? TEXT("Quête principale") : TEXT("Quête secondaire"), Q.Arc > 0 ? *FString::Printf(TEXT("  ·  arc %d"), Q.Arc) : TEXT(""), Q.Level > 0 ? *FString::Printf(TEXT("  ·  niveau %d"), Q.Level) : TEXT("")), Dx + 16.f * Ui, Ty, Mist, 0.9f); Ty += 24.f * Ui;
		if (!Q.Giver.IsEmpty()) { Txt(FString::Printf(TEXT("Donneur : %s"), *Q.Giver), Dx + 16.f * Ui, Ty, Mist, 0.9f); Ty += 24.f * Ui; }
		DrawRect(FLinearColor(GoldDim.R, GoldDim.G, GoldDim.B, 0.6f), Dx + 16.f * Ui, Ty, Dw - 32.f * Ui, 1.f); Ty += 12.f * Ui;
		Txt(TEXT("Objectif"), Dx + 16.f * Ui, Ty, Ivory, 1.0f, true); Ty += 28.f * Ui;
		if (Q.bDone) Txt(TEXT("Quête terminée."), Dx + 16.f * Ui, Ty, FLinearColor(0.45f, 0.85f, 0.45f), 0.95f);
		else
		{
			TArray<FString> Ls; Wrap(Q.Hint.IsEmpty() ? FString(TEXT("Aucune indication pour l'instant.")) : Q.Hint, Dw - 32.f * Ui, 0.95f, Ls);
			for (const FString& Ln : Ls) { Txt(Ln, Dx + 16.f * Ui, Ty, Mist, 0.95f); Ty += 20.f * Ui; }
		}
		Ty += 18.f * Ui;
		if (Q.Gold > 0 || Q.Xp > 0)
		{
			Txt(TEXT("Récompenses"), Dx + 16.f * Ui, Ty, Ivory, 1.0f, true); Ty += 28.f * Ui;
			if (Q.Gold > 0) { Txt(FString::Printf(TEXT("%s or"), *HudThousands(Q.Gold)), Dx + 16.f * Ui, Ty, HudGold, 0.95f); Ty += 22.f * Ui; }
			if (Q.Xp > 0) { Txt(FString::Printf(TEXT("%s points d'expérience"), *HudThousands(Q.Xp)), Dx + 16.f * Ui, Ty, ArcaneBlue, 0.95f); Ty += 22.f * Ui; }
		}
	}
	ScreenHint = TEXT("Clic ou haut/bas de la croix directionnelle : choisir une quête");
}

void AVelorneHUD::ScreenSocial(AVelorneCharacter* H, float X, float Y, float W)
{
	Panel(X - 14.f * Ui, Y - 10.f * Ui, W + 28.f * Ui, ContentH - 6.f * Ui, 0.8f);
	Txt(TEXT("Social et échanges"), X + 8.f * Ui, Y + 4.f * Ui, HudGold, 1.5f, true);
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
	const float Hh = ContentH;
	Txt(TEXT("Système"), X, Y, HudGold, 1.6f, true);
	static const TCHAR* Cats[5] = {TEXT("Interface"), TEXT("Graphismes"), TEXT("Audio"), TEXT("Commandes"), TEXT("Réseau")};
	const float Ly = Y + 44.f * Ui, Ph = Hh - 52.f * Ui, Cw = W * 0.20f;
	Panel(X, Ly, Cw, Ph, 0.85f);
	for (int32 c = 0; c < 5; ++c) if (Button(Cats[c], X + 10.f * Ui, Ly + 12.f * Ui + c * 44.f * Ui, Cw - 20.f * Ui, 36.f * Ui, SettingsTab == c)) { SettingsTab = c; RemapId.Empty(); }
	const float Px = X + Cw + 14.f * Ui, Pw = X + W - Px;
	if (SettingsTab == 3) { ScreenControls(H, Px, Ly, Pw); return; }
	Panel(Px, Ly, Pw, Ph, 0.85f);
	float Ry = Ly + 18.f * Ui;
	const float Rx = Px + 20.f * Ui, Rw = Pw - 40.f * Ui;
	auto Row = [&](const TCHAR* Name, IConsoleVariable* Var, float Step, float Min, float Max, bool bInt)
	{
		if (!Var) return;
		const float V = bInt ? static_cast<float>(Var->GetInt()) : Var->GetFloat();
		Txt(Name, Rx, Ry + 8.f * Ui, Mist, 1.0f);
		const float Bx = Rx + Rw * 0.55f, Bs = 34.f * Ui;
		if (Button(TEXT("‹"), Bx, Ry, Bs, Bs)) { const float N = FMath::Max(Min, V - Step); if (bInt) Var->Set(static_cast<int32>(N), ECVF_SetByConsole); else Var->Set(N, ECVF_SetByConsole); }
		const FString Vs = bInt ? FString::Printf(TEXT("%d"), static_cast<int32>(V)) : FString::Printf(TEXT("%.2f"), V);
		Txt(Vs, Bx + Bs + (Rw * 0.2f - TextW(Vs, 1.0f)) * 0.5f, Ry + 8.f * Ui, HudGold, 1.0f);
		if (Button(TEXT("›"), Bx + Bs + Rw * 0.2f, Ry, Bs, Bs)) { const float N = FMath::Min(Max, V + Step); if (bInt) Var->Set(static_cast<int32>(N), ECVF_SetByConsole); else Var->Set(N, ECVF_SetByConsole); }
		DrawRect(FLinearColor(GoldDim.R, GoldDim.G, GoldDim.B, 0.3f), Rx, Ry + Bs + 6.f * Ui, Rw, 1.f);
		Ry += Bs + 16.f * Ui;
	};
	auto Cv = [](const TCHAR* N) { return IConsoleManager::Get().FindConsoleVariable(N); };
	if (SettingsTab == 0)
	{
		Txt(TEXT("Interface et accessibilité (valables pour la session ; jamais d'information critique par la seule couleur)"), Rx, Ry, GoldDim, 0.85f); Ry += 30.f * Ui;
		Row(TEXT("Taille de l'interface"), Cv(TEXT("velorne.HudEchelle")), 0.1f, 0.6f, 2.f, false);
		Row(TEXT("Taille du texte"), Cv(TEXT("velorne.HudTexte")), 0.1f, 0.7f, 2.f, false);
		Row(TEXT("Opacité des panneaux"), Cv(TEXT("velorne.HudOpacite")), 0.05f, 0.3f, 1.f, false);
		Txt(TEXT("Langue : français uniquement pour l'instant."), Rx, Ry + 6.f * Ui, GoldDim, 0.9f);
	}
	else if (SettingsTab == 1)
	{
		Txt(TEXT("Qualité graphique d'Unreal Engine (0 = bas, 3 = épique). Réglages de session."), Rx, Ry, GoldDim, 0.85f); Ry += 30.f * Ui;
		Row(TEXT("Résolution de rendu (%)"), Cv(TEXT("r.ScreenPercentage")), 10.f, 50.f, 100.f, false);
		Row(TEXT("Qualité des ombres"), Cv(TEXT("sg.ShadowQuality")), 1.f, 0.f, 3.f, true);
		Row(TEXT("Qualité des effets"), Cv(TEXT("sg.EffectsQuality")), 1.f, 0.f, 3.f, true);
		Row(TEXT("Distance d'affichage"), Cv(TEXT("sg.ViewDistanceQuality")), 1.f, 0.f, 3.f, true);
		Row(TEXT("Qualité des textures"), Cv(TEXT("sg.TextureQuality")), 1.f, 0.f, 3.f, true);
		Row(TEXT("Post-traitement"), Cv(TEXT("sg.PostProcessQuality")), 1.f, 0.f, 3.f, true);
	}
	else if (SettingsTab == 2)
	{
		Txt(TEXT("Audio"), Rx, Ry, Ivory, 1.2f, true); Ry += 36.f * Ui;
		Txt(TEXT("Le jeu n'a pas encore de sons ni de musique : aucun volume à régler pour l'instant."), Rx, Ry, GoldDim, 0.95f); Ry += 24.f * Ui;
		Txt(TEXT("Ces réglages seront ajoutés avec l'audio du jeu (chantier à venir)."), Rx, Ry, GoldDim, 0.95f);
	}
	else
	{
		Txt(TEXT("Réseau"), Rx, Ry, Ivory, 1.2f, true); Ry += 36.f * Ui;
		Txt(TEXT("Jeu solo : aucun serveur, aucun compte, aucun multijoueur pour l'instant."), Rx, Ry, GoldDim, 0.95f); Ry += 24.f * Ui;
		Txt(TEXT("Le multijoueur est prévu plus tard ; le jeu est conçu pour rester compatible."), Rx, Ry, GoldDim, 0.95f);
	}
	ScreenHint = TEXT("Les touches se changent dans Commandes (clavier et manette)");
}

void AVelorneHUD::ScreenMenu(AVelorneCharacter* H, float X, float Y, float W)
{
	const float Bw = 360.f * Ui, Bh = 40.f * Ui;
	Panel(X - 20.f * Ui, Y - 12.f * Ui, Bw + 40.f * Ui, 7.f * (Bh + 10.f * Ui) + 90.f * Ui, 0.85f);
	Txt(TEXT("Menu"), X, Y, HudGold, 1.5f, true);
	float Ry = Y + 50.f * Ui;
	if (Button(H->GetHeroState().Kills == 0 && H->GetHeroState().Level() <= 1 ? TEXT("Jouer") : TEXT("Reprendre"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Sauvegarder (F5)"), X, Ry, Bw, Bh)) { H->SaveGame(); H->AddMessage(TEXT("Partie sauvegardée"), 3.f); }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Charger la sauvegarde (F9)"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); H->LoadGame(); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Nouvelle partie (F8)"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); H->NewGame(); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Commandes (clavier et manette)"), X, Ry, Bw, Bh)) { SettingsTab = 3; Screen = EScreen::Settings; return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Je suis coincé : retour au départ"), X, Ry, Bw, Bh)) { OpenScreen(H, Screen); H->ReturnToStart(); H->AddMessage(TEXT("Retour au départ de Brumeval"), 3.f); return; }
	Ry += Bh + 10.f * Ui;
	if (Button(TEXT("Quitter le jeu"), X, Ry, Bw, Bh)) { if (APlayerController* PC = GetOwningPlayerController()) PC->ConsoleCommand(TEXT("quit")); }
	Txt(TEXT("Une seule sauvegarde pour l'instant (pas de comptes ni de serveur). Le personnage se crée au début d'une nouvelle partie."), X + Bw + 60.f * Ui, Y + 50.f * Ui, GoldDim, 0.9f);
}

// ─────────────────────────── Écran titre (menu principal) ───────────────────────────
// Décor peint en plans (fond, premier plan, feuillage) dessinés avec un léger décalage de profondeur ; tout le mouvement est calculé
// dans le code à partir de l'horloge (sans état à mettre à jour) : brume, rais, cascades, oiseaux, poussière, feuilles, lanterne.
// Coordonnées de référence : l'image de la maquette (1672 × 941), adaptée à l'écran en « remplissage ».

namespace
{
	TAutoConsoleVariable<int32> CVarMenuQuality(TEXT("velorne.MenuQualite"), -1, TEXT("Qualité de l'écran titre : -1 automatique, 0 basse, 1 moyenne, 2 haute."));
	TAutoConsoleVariable<float> CVarMenuFps(TEXT("velorne.MenuFpsMax"), 60.f, TEXT("Images par seconde maximum pendant l'écran titre (0 = sans limite)."));
	TAutoConsoleVariable<int32> CVarMenuNoWorld(TEXT("velorne.MenuSansMonde"), 1, TEXT("1 : le monde 3D n'est pas dessiné derrière l'écran titre (économie de calcul)."));
}

static float TiHash(int32 N)
{
	uint32 X = static_cast<uint32>(N) * 747796405u + 2891336453u;
	X = ((X >> ((X >> 28u) + 4u)) ^ X) * 277803737u;
	X = (X >> 22u) ^ X;
	return static_cast<float>(X & 0xFFFFFFu) / 16777216.f;
}

static float TiFrac(float V) { return V - FMath::FloorToFloat(V); }
// Le mélange additif du Canvas (BF_One, BF_One) ignore l'alpha : on prémultiplie la teinte, sinon chaque lueur
// ajoute sa couleur pleine sur tout son rectangle et le centre de l'écran titre sature en blanc.
static FLinearColor TiAdd(const FLinearColor& C) { return FLinearColor(C.R * C.A, C.G * C.A, C.B * C.A, 1.f); }

void AVelorneHUD::UpdateTitleState(bool bWant)
{
	if (bWant == bTitleHeld) return;
	bTitleHeld = bWant;
	if (UWorld* W = GetWorld())
		if (UGameViewportClient* VC = W->GetGameViewport())
			VC->bDisableWorldRendering = bWant && CVarMenuNoWorld.GetValueOnGameThread() != 0;
	if (IConsoleVariable* Cv = IConsoleManager::Get().FindConsoleVariable(TEXT("t.MaxFPS")))
	{
		if (bWant)
		{
			SavedMaxFps = Cv->GetFloat();
			const float F = CVarMenuFps.GetValueOnGameThread();
			if (F > 0.f) Cv->Set(F, ECVF_SetByCode);
		}
		else Cv->Set(SavedMaxFps, ECVF_SetByCode);
	}
}

void AVelorneHUD::ScreenTitle(AVelorneCharacter* H, APlayerController* PC)
{
	static const float RowY[9] = {367.f, 423.5f, 475.5f, 527.f, 578.5f, 630.f, 680.5f, 730.5f, 782.f};
	static const TCHAR* RowName[9] = {TEXT("JOUER"), TEXT("CONTINUER"), TEXT("CHARGER UNE SAUVEGARDE"), TEXT("NOUVELLE PARTIE"), TEXT("PERSONNAGE"), TEXT("INVENTAIRE"), TEXT("COMMANDES"), TEXT("PARAMÈTRES"), TEXT("QUITTER LE JEU")};
	static const TCHAR* RowIco[9] = {TEXT("titre_ico_jouer"), TEXT("titre_ico_continuer"), TEXT("titre_ico_charger"), TEXT("titre_ico_nouvelle"), TEXT("titre_ico_personnage"),
		TEXT("titre_ico_inventaire"), TEXT("titre_ico_commandes"), TEXT("titre_ico_parametres"), TEXT("titre_ico_quitter")};
	constexpr float RefW = 1672.f, RefH = 941.f, OrgX = 735.7f, OrgY = 489.3f;

	const float Cw = Canvas->ClipX, Ch = Canvas->ClipY;
	const float RealT = GetWorld()->GetRealTimeSeconds();
	const float Dt = FMath::Clamp(FApp::GetDeltaTime(), 0.001f, 0.1f);
	const float T = FMath::Max(0.f, RealT - TitleStart);
	PC->GetMousePosition(Mx, My);
	bClick = PC->WasInputKeyJustPressed(EKeys::LeftMouseButton);
	const bool bEnter = PC->WasInputKeyJustPressed(EKeys::Enter) || PC->WasInputKeyJustPressed(EKeys::SpaceBar) || PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Bottom);
	const bool bBack = PC->WasInputKeyJustPressed(EKeys::Escape) || PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Right);
	const bool bUp = PC->WasInputKeyJustPressed(EKeys::Up) || PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Up) || PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftStick_Up);
	const bool bDown = PC->WasInputKeyJustPressed(EKeys::Down) || PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Down) || PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftStick_Down);
	const bool bLeft = PC->WasInputKeyJustPressed(EKeys::Left) || PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Left) || PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftStick_Left);
	const bool bRight = PC->WasInputKeyJustPressed(EKeys::Right) || PC->WasInputKeyJustPressed(EKeys::Gamepad_DPad_Right) || PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftStick_Right);

	// qualité : réglage manuel, sinon choisie une fois d'après la fluidité mesurée pendant les premières secondes
	TitleDtAvg += (Dt - TitleDtAvg) * FMath::Min(1.f, Dt * 1.5f);
	if (!bTitleAutoDone && T > 4.f) { bTitleAutoDone = true; const float Fps = 1.f / FMath::Max(0.001f, TitleDtAvg); TitleAutoQ = Fps < 24.f ? 0 : (Fps < 40.f ? 1 : 2); }
	const int32 Cv = CVarMenuQuality.GetValueOnGameThread();
	const int32 Q = Cv >= 0 ? FMath::Clamp(Cv, 0, 2) : TitleAutoQ;

	// caméra : dérive lente, approche d'ouverture, décalage léger selon la souris
	const float Sc = FMath::Max(Cw / RefW, Ch / RefH);
	const float Ox = (Cw - RefW * Sc) * 0.5f, Oy = (Ch - RefH * Sc) * 0.5f;
	TitleMx += (FMath::Clamp((Mx / Cw - 0.5f) * 2.f, -1.f, 1.f) - TitleMx) * FMath::Min(1.f, Dt * 2.f);
	TitleMy += (FMath::Clamp((My / Ch - 0.5f) * 2.f, -1.f, 1.f) - TitleMy) * FMath::Min(1.f, Dt * 2.f);
	const float Intro = FMath::Max(0.f, 1.f - T / 6.f), Ease = Intro * Intro * (3.f - 2.f * Intro);
	const float Dx = FMath::Sin(T * 0.045f) + TitleMx, Dy = FMath::Sin(T * 0.031f + 1.f) * 0.5f + TitleMy * 0.6f;
	const float Zb = 1.045f + Ease * 0.06f + FMath::Sin(T * 0.02f) * 0.008f;
	struct FLayer { float Z, Px, Py; };
	const FLayer Lb{Zb, -Dx * 7.f, -Dy * 4.f}, Lf{Zb + 0.012f, -Dx * 17.f, -Dy * 9.f}, Ld{Zb, -Dx * 13.f, -Dy * 7.f}, Ll{Zb, -Dx * 20.f, -Dy * 10.f};
	auto P = [&](float X, float Y, const FLayer& L) { return FVector2D(Ox + ((X - OrgX) * L.Z + OrgX + L.Px) * Sc, Oy + ((Y - OrgY) * L.Z + OrgY + L.Py) * Sc); };
	auto Img = [&](const TCHAR* Name, float X, float Y, float W, float Hh, const FLayer& L, const FLinearColor& Col, EBlendMode Bl, float Rot = 0.f, FVector2D Piv = FVector2D(0.5f, 0.5f))
	{
		UTexture2D* Tex2 = Icon(Name);
		if (!Tex2) return;
		const FVector2D A = P(X, Y, L), B = P(X + W, Y + Hh, L);
		DrawTexture(Tex2, A.X, A.Y, B.X - A.X, B.Y - A.Y, 0.f, 0.f, 1.f, 1.f, Bl == BLEND_Additive ? TiAdd(Col) : Col, Bl, 1.f, false, Rot, Piv);
	};
	auto Glow = [&](float X, float Y, float Rx, float Ry, const FLayer& L, const FLinearColor& Col) { Img(TEXT("titre_halo"), X - Rx, Y - Ry, Rx * 2.f, Ry * 2.f, L, Col, BLEND_Additive); };

	// ── décor ──
	DrawRect(FLinearColor::Black, 0.f, 0.f, Cw, Ch);
	Img(TEXT("titre_fond"), 0.f, 0.f, RefW, RefH, Lb, FLinearColor::White, BLEND_Translucent);
	// soleil : lueur et rais qui tournent lentement
	Glow(722.f, 330.f, 240.f, 240.f, Lb, FLinearColor(1.f, 0.78f, 0.45f, 0.16f + 0.05f * FMath::Sin(T * 0.9f)));
	if (Q >= 1)
	{
		Img(TEXT("titre_rais"), 722.f - 750.f, 330.f - 750.f, 1500.f, 1500.f, Lb, FLinearColor(1.f, 0.95f, 0.85f, 0.20f), BLEND_Additive, T * 1.6f);
		if (Q >= 2) Img(TEXT("titre_rais"), 722.f - 650.f, 330.f - 650.f, 1300.f, 1300.f, Lb, FLinearColor(1.f, 0.95f, 0.85f, 0.12f), BLEND_Additive, -T * 1.2f + 40.f);
	}
	// brume qui glisse dans les vallées
	if (Q >= 1)
	{
		struct FFog { float Top, Ht, Dur, Delay, Left; };
		static const FFog Fogs[5] = {{440.f, 120.f, 52.f, 0.f, 330.f}, {520.f, 110.f, 66.f, -22.f, 330.f}, {600.f, 150.f, 58.f, -40.f, 330.f}, {700.f, 140.f, 74.f, -12.f, 420.f}, {360.f, 90.f, 80.f, -55.f, 520.f}};
		const int32 NF = Q >= 2 ? 5 : 3;
		for (int32 i = 0; i < NF; ++i)
		{
			const FFog& F = Fogs[i];
			const float U = TiFrac((T + F.Delay) / F.Dur), En = U < 0.18f ? U / 0.18f : (U > 0.82f ? (1.f - U) / 0.18f : 1.f);
			const float Hy = F.Ht * (0.9f + 0.2f * U);
			Img(TEXT("titre_halo"), F.Left + (-0.14f + 0.32f * U) * 1300.f, F.Top + F.Ht * 0.5f - Hy * 0.5f, 1300.f, Hy, Lb, FLinearColor(0.84f, 0.89f, 0.96f, 0.28f * En), BLEND_Additive);
		}
	}
	// cascades : filets d'eau qui défilent + embruns
	{
		struct FFall { float X, Y, W, Hh, Sp, A, Sx, Sy, Sw; };
		static const FFall Falls[5] = {{1146.f, 444.f, 76.f, 96.f, 120.f, 0.55f, 1184.f, 540.f, 60.f}, {1153.f, 452.f, 22.f, 80.f, 95.f, 0.35f, 0.f, 0.f, 0.f}, {975.f, 546.f, 28.f, 72.f, 100.f, 0.5f, 989.f, 618.f, 32.f},
			{868.f, 764.f, 80.f, 88.f, 110.f, 0.5f, 905.f, 852.f, 58.f}, {930.f, 736.f, 15.f, 40.f, 80.f, 0.4f, 0.f, 0.f, 0.f}};
		UTexture2D* Streak = Icon(TEXT("titre_chute"));
		for (int32 i = 0; i < 5; ++i)
		{
			const FFall& F = Falls[i];
			if (Streak)
			{
				const FVector2D A = P(F.X, F.Y, Lb), B = P(F.X + F.W, F.Y + F.Hh, Lb);
				DrawTexture(Streak, A.X, A.Y, B.X - A.X, B.Y - A.Y, 0.f, TiFrac(T * F.Sp / 256.f), F.W / 32.f, F.Hh / 256.f, TiAdd(FLinearColor(1.f, 1.f, 1.f, F.A)), BLEND_Additive);
			}
			if (Q >= 1 && F.Sw > 0.f)
			{
				const int32 NM = Q >= 2 ? 9 : 4;
				for (int32 k = 0; k < NM; ++k)
				{
					const float U = TiFrac(T / (1.6f + 1.4f * TiHash(i * 31 + k)) + TiHash(i * 17 + k * 5)), R0 = 6.f + 22.f * U;
					Glow(F.Sx + (TiHash(i * 13 + k * 3) - 0.5f) * F.Sw, F.Sy - U * 26.f, R0, R0, Lb, FLinearColor(0.9f, 0.95f, 1.f, 0.20f * FMath::Sin(PI * U)));
				}
			}
		}
	}
	// faisceau de la cité : pulsation et étincelles
	{
		const float Pu = 0.55f + 0.45f * (0.5f + 0.5f * FMath::Sin(T * 0.87f));
		Glow(1243.f, 140.f, 75.f, 220.f, Lb, FLinearColor(0.43f, 0.69f, 1.f, 0.55f * Pu));
		Img(TEXT("titre_halo"), 1225.f, -40.f, 36.f, 360.f, Lb, FLinearColor(0.68f, 0.86f, 1.f, 0.85f * Pu), BLEND_Additive);
		Glow(1247.f, 295.f, 40.f, 50.f, Lb, FLinearColor(0.6f, 0.82f, 1.f, 0.9f * (0.55f + 0.45f * FMath::Sin(T * 2.6f))));
		const int32 NS = Q >= 2 ? 14 : (Q >= 1 ? 6 : 0);
		for (int32 k = 0; k < NS; ++k)
		{
			const float U = TiFrac(T / (2.4f + 1.8f * TiHash(k * 7 + 1)) + TiHash(k * 3));
			Glow(1243.f + (TiHash(k * 11) - 0.5f) * 12.f + FMath::Sin(T * 2.f + k) * 3.f, 300.f - U * (70.f + 90.f * TiHash(k * 5 + 2)), 7.f, 7.f, Lb, FLinearColor(0.75f, 0.9f, 1.f, 0.8f * FMath::Sin(PI * U)));
		}
	}
	// oiseaux : trois volées qui traversent le ciel, ailes qui battent
	{
		const int32 NFl = Q >= 2 ? 3 : (Q >= 1 ? 2 : 1);
		for (int32 f = 0; f < NFl; ++f)
		{
			const float Dir = (f % 2 == 0) ? 1.f : -1.f, Ph = TiFrac(T / (34.f + 9.f * f) + TiHash(f * 7)), X0 = Dir > 0.f ? 480.f : 1700.f, By = 90.f + TiHash(f * 3 + 1) * 170.f;
			const int32 NB = 3 + f % 3;
			for (int32 b = 0; b < NB; ++b)
			{
				const float Sz = 0.6f + 0.5f * TiHash(f * 5 + b), Bx = X0 + Dir * Ph * 1250.f - Dir * b * (26.f + 8.f * TiHash(b + f * 11)) * Sz, Byy = By + b * 6.f * Sz + FMath::Sin(T * 0.6f + b) * 3.f;
				const float Flap = FMath::Sin(T * 7.f + b * 1.3f + f), W = 11.f * Sz, Hw = Flap * 5.f * Sz;
				const FVector2D L0 = P(Bx - W, Byy - Hw, Lb), C0 = P(Bx, Byy + 1.5f * Sz, Lb), R0 = P(Bx + W, Byy - Hw, Lb);
				const FLinearColor Col(0.10f, 0.12f, 0.17f, 0.9f);
				DrawLine(L0.X, L0.Y, C0.X, C0.Y, Col, FMath::Max(1.f, 1.7f * Sc));
				DrawLine(C0.X, C0.Y, R0.X, R0.Y, Col, FMath::Max(1.f, 1.7f * Sc));
			}
		}
	}
	// premier plan : rochers, clôture, lanterne (plus décalé que le fond : profondeur) ; la lanterne vacille
	Img(TEXT("titre_avant"), 950.f, 300.f, 722.f, 641.f, Lf, FLinearColor::White, BLEND_Translucent);
	{
		const float Fl = FMath::Clamp(0.78f + 0.14f * FMath::Sin(T * 5.9f) * FMath::Sin(T * 2.4f) + (TiHash(static_cast<int32>(T * 30.f)) - 0.5f) * 0.07f, 0.f, 1.f);
		Glow(1470.f, 535.f, 85.f, 95.f, Lf, FLinearColor(1.f, 0.69f, 0.27f, 0.75f * Fl));
		Glow(1470.f, 540.f, 170.f, 160.f, Lf, FLinearColor(1.f, 0.63f, 0.24f, 0.20f * Fl));
		if (Q >= 1)
			for (int32 k = 0; k < 3; ++k)
			{
				const float A = T * (1.8f + 2.4f * TiHash(k)) + k * 2.1f, Rr = 18.f + 16.f * TiHash(k + 9);
				Glow(1468.f + FMath::Cos(A) * Rr, 530.f + FMath::Sin(A * 1.7f) * Rr * 0.6f, 4.f, 4.f, Lf, FLinearColor(1.f, 0.9f, 0.7f, 0.9f));
			}
	}
	// feuillage du haut : balancement dans le vent ; logo : lueur des cristaux et reflet doré qui respire
	{
		const float Sway = 0.45f * FMath::Sin(T * 0.7f) + 0.25f * FMath::Sin(T * 1.9f + 1.f);
		Img(TEXT("titre_canopee"), 100.f, 0.f, 900.f, 152.f, Lb, FLinearColor::White, BLEND_Translucent, Sway, FVector2D(0.f, 0.4f));
		Glow(323.f, 110.f, 40.f, 48.f, Lb, FLinearColor(0.63f, 0.84f, 1.f, 0.30f + 0.55f * (0.5f + 0.5f * FMath::Sin(T * 2.2f))));
		Glow(325.f, 247.f, 25.f, 25.f, Lb, FLinearColor(0.63f, 0.84f, 1.f, 0.25f + 0.55f * (0.5f + 0.5f * FMath::Sin(T * 2.2f + 1.5f))));
		Img(TEXT("titre_logo_lueur"), 50.f, 20.f, 535.f, 285.f, Lb, FLinearColor(1.f, 0.85f, 0.55f, 0.10f + 0.12f * FMath::Sin(T * 0.8f + 0.5f)), BLEND_Additive);
	}
	// poussière dorée, feuilles qui tombent
	{
		const int32 ND = Q >= 2 ? 60 : (Q >= 1 ? 28 : 10);
		for (int32 k = 0; k < ND; ++k)
		{
			const float Sp = 3.f + 12.f * TiHash(k * 5 + 2), Xp = TiFrac(T * Sp / 1700.f + TiHash(k)) * 1700.f - 10.f, Yp = 300.f + TiHash(k * 9 + 4) * 640.f - Xp * 0.02f;
			const float Boost = FMath::Max(0.f, 1.f - FMath::Sqrt(FMath::Square(Xp - 722.f) + FMath::Square(Yp - 330.f)) / 700.f);
			const float Tw = 0.5f + 0.5f * FMath::Sin(T * (1.f + 2.f * TiHash(k * 3)) + k), Rr = 2.f + 5.f * TiHash(k * 7 + 3);
			Glow(Xp + FMath::Sin(T * 0.7f + k) * 6.f, Yp, Rr, Rr, Ld, FLinearColor(1.f, 0.89f, 0.63f, (0.15f + 0.5f * TiHash(k * 2 + 6)) * Tw * (0.4f + Boost)));
		}
		const int32 NL = Q >= 2 ? 14 : (Q >= 1 ? 7 : 0);
		for (int32 k = 0; k < NL; ++k)
		{
			const float Per = 18.f + 27.f * TiHash(k * 4 + 1), U = TiFrac(T / Per + TiHash(k * 6 + 2));
			const FVector2D Pt = P(120.f + TiHash(k * 8) * 850.f - U * 150.f + FMath::Sin(T * 1.8f + k) * 18.f, 30.f + U * 930.f, Ll);
			const FLinearColor Col = TiHash(k * 2 + 5) < 0.65f ? FLinearColor(0.23f, 0.31f, 0.14f, 0.95f) : FLinearColor(0.67f, 0.50f, 0.20f, 0.95f);
			Diamond(Pt.X, Pt.Y, (2.f + 2.5f * TiHash(k + 3)) * Sc * (0.6f + 0.4f * FMath::Abs(FMath::Sin(T * 2.f + k))), Col);
		}
	}

	// ── menu : panneau peint dans le fond, entrées dessinées ici ──
	const bool bSave = H->HasSave();
	auto Enabled = [&](int32 i) { return (i != 1 && i != 2) || bSave; };
	const FLinearColor Gold(0.91f, 0.78f, 0.45f, 1.f);
	UFont* Ft = LoadFont(TEXT("Cinzel-SemiBold.ttf"), 16);
	if (!Ft) Ft = GEngine->GetMediumFont();
	// Taille du texte : la plus longue entrée (« Charger une sauvegarde ») doit tenir dans le panneau (x 174 → 430 de l'image de référence)
	float MaxW1 = 1.f;
	for (int32 i = 0; i < 9; ++i) { float W1 = 0.f, H1 = 0.f; GetTextSize(RowName[i], W1, H1, Ft, 1.f); MaxW1 = FMath::Max(MaxW1, W1); }
	const float TextSc = FMath::Min(1.2f * Sc, 250.f * Sc / MaxW1);
	const bool bMoved = FMath::Abs(Mx - TitlePrevMx) > 1.f || FMath::Abs(My - TitlePrevMy) > 1.f;
	TitlePrevMx = Mx; TitlePrevMy = My;
	int32 Hover = -1;
	if (T > 1.4f && TitleConfirm == 0)
		for (int32 i = 0; i < 9; ++i)
		{
			const FVector2D A = P(84.f, RowY[i] - 25.5f, Lb), B = P(444.f, RowY[i] + 25.5f, Lb);
			if (Mx >= A.X && Mx <= B.X && My >= A.Y && My <= B.Y && Enabled(i)) Hover = i;
		}
	if (TitleConfirm == 0)
	{
		if (Hover >= 0 && bMoved) TitleSel = Hover;
		auto Step = [&](int32 Dir) { for (int32 n = 0; n < 9; ++n) { TitleSel = (TitleSel + Dir + 9) % 9; if (Enabled(TitleSel)) break; } };
		if (bDown) Step(1);
		if (bUp) Step(-1);
		if (!Enabled(TitleSel)) Step(1);
	}
	TitleHlY += (RowY[TitleSel] - TitleHlY) * FMath::Min(1.f, Dt * 14.f);
	{
		const float Hy = TitleHlY, Sh = TiFrac(T / 2.6f);
		const float Al = FMath::Clamp((T - 1.4f) / 0.5f, 0.f, 1.f);
		Glow(264.f, Hy, 215.f, 46.f, Lb, FLinearColor(1.f, 0.78f, 0.40f, 0.42f * Al));
		Img(TEXT("titre_halo"), 84.f + Sh * 360.f - 45.f, Hy - 24.f, 90.f, 48.f, Lb, FLinearColor(1.f, 0.9f, 0.6f, 0.30f * Al * FMath::Sin(PI * Sh)), BLEND_Additive);
		const FVector2D A = P(84.f, Hy - 26.f, Lb), B = P(444.f, Hy + 26.f, Lb);
		const float Th = FMath::Max(1.f, 1.4f * Sc);
		DrawRect(FLinearColor(Gold.R, Gold.G, Gold.B, 0.95f * Al), A.X, A.Y, B.X - A.X, Th);
		DrawRect(FLinearColor(Gold.R, Gold.G, Gold.B, 0.55f * Al), A.X, B.Y - Th, B.X - A.X, Th);
		DrawRect(FLinearColor(Gold.R, Gold.G, Gold.B, Al), A.X, A.Y + 4.f * Sc, 3.f * Sc, B.Y - A.Y - 8.f * Sc);
		Diamond(B.X, (A.Y + B.Y) * 0.5f, 9.f * Sc, FLinearColor(Gold.R, Gold.G, Gold.B, Al));
		Diamond(B.X, (A.Y + B.Y) * 0.5f, 5.5f * Sc, FLinearColor(0.06f, 0.05f, 0.03f, Al));
	}
	// Colonne d'icônes : toutes centrées sur le même axe (x = 130 de l'image de référence), chaque pictogramme centré sur sa ligne.
	// Le texte commence à x = 174. Les images d'icônes sont des canevas 74 × 54 dont le pictogramme est centré.
	const float IcoCx = 130.f;
	int32 Act = -1;
	for (int32 i = 0; i < 9; ++i)
	{
		const float Al = FMath::Clamp((T - 1.6f - i * 0.08f) / 0.5f, 0.f, 1.f), Off = (1.f - Al) * -28.f;
		const bool bOn = Enabled(i), bSel = TitleSel == i && bOn;
		const float Dim = bOn ? 1.f : 0.38f;
		if (bSel) Glow(IcoCx + Off, RowY[i], 38.f, 38.f, Lb, FLinearColor(1.f, 0.82f, 0.45f, 0.55f * Al));
		Img(RowIco[i], IcoCx - 37.f + Off, RowY[i] - 27.f, 74.f, 54.f, Lb, FLinearColor(1.f, 1.f, 1.f, Al * Dim * (bSel ? 1.f : 0.85f)), BLEND_Translucent);
		float Tw = 0.f, Thh = 0.f;
		GetTextSize(RowName[i], Tw, Thh, Ft, TextSc);
		const FVector2D Pt = P(174.f + Off, RowY[i], Lb);
		const FLinearColor Col = bSel ? FLinearColor(1.f, 0.93f, 0.76f, Al) : FLinearColor(0.90f, 0.86f, 0.76f, Al * Dim);
		const float TyC = Pt.Y - Thh * 0.5f + Thh * 0.036f;
		DrawText(RowName[i], FLinearColor(0.f, 0.f, 0.f, 0.8f * Al), Pt.X + 1.f, TyC + 1.f, Ft, TextSc);
		DrawText(RowName[i], Col, Pt.X, TyC, Ft, TextSc);
		if (TitleConfirm == 0 && T > 1.4f && Hover == i && bClick) { TitleSel = i; Act = i; }
	}
	if (TitleConfirm == 0 && bEnter && T > 1.4f && Enabled(TitleSel)) Act = TitleSel;

	// ── lumière d'ambiance, vignette ──
	Fill(0.f, 0.f, Cw, Ch, FLinearColor(1.f, 0.67f, 0.31f, 0.05f + 0.03f * FMath::Sin(T * 0.45f)), FLinearColor(0.24f, 0.35f, 0.63f, 0.06f));
	Tex(TEXT("ui_vignette"), 0.f, 0.f, Cw, Ch, FLinearColor(1.f, 1.f, 1.f, 0.75f));
	const float HintAl = FMath::Clamp((T - 3.f) / 1.f, 0.f, 1.f) * 0.8f;
	{
		const FString Hint = TEXT("Souris, flèches ou croix directionnelle pour choisir  ·  Entrée, clic ou A pour valider");
		Txt(Hint, (Cw - TextW(Hint, 0.9f)) * 0.5f, Ch - 34.f * Ui, FLinearColor(0.93f, 0.9f, 0.82f, HintAl), 0.9f);
	}

	// ── confirmations : nouvelle partie, quitter ──
	if (TitleConfirm != 0)
	{
		DrawRect(FLinearColor(0.f, 0.f, 0.02f, 0.62f), 0.f, 0.f, Cw, Ch);
		const float Bw = 600.f * Ui, Bh = 250.f * Ui, Bx = (Cw - Bw) * 0.5f, By = (Ch - Bh) * 0.5f;
		Panel(Bx, By, Bw, Bh, 0.97f);
		const FString Head = TitleConfirm == 1 ? TEXT("Commencer une nouvelle partie ?") : TEXT("Quitter Vélorne ?");
		const FString Sub = TitleConfirm == 1 ? TEXT("La partie sauvegardée sera remplacée.") : TEXT("La partie est sauvegardée automatiquement toutes les 15 secondes.");
		Txt(Head, Bx + (Bw - TextW(Head, 1.5f, true)) * 0.5f, By + 38.f * Ui, HudGold, 1.5f, true);
		Txt(Sub, Bx + (Bw - TextW(Sub, 1.f)) * 0.5f, By + 96.f * Ui, Mist, 1.f);
		const float Bww = 220.f * Ui, Bhh = 46.f * Ui, Byy = By + Bh - Bhh - 36.f * Ui;
		const bool bYes = Button(TEXT("Confirmer"), Bx + Bw * 0.5f - Bww - 16.f * Ui, Byy, Bww, Bhh, TitleConfSel == 0);
		const bool bNo = Button(TEXT("Annuler"), Bx + Bw * 0.5f + 16.f * Ui, Byy, Bww, Bhh, TitleConfSel == 1);
		if (bLeft || bRight || bUp || bDown) TitleConfSel = 1 - TitleConfSel;
		bool bOk = bYes || (bEnter && TitleConfSel == 0);
		if (bNo || bBack || (bEnter && TitleConfSel == 1)) { TitleConfirm = 0; bOk = false; }
		if (bOk)
		{
			const int32 Which = TitleConfirm; TitleConfirm = 0;
			if (Which == 1) { bFromTitle = false; OpenScreen(H, EScreen::Title); TitleAfter = 0; H->NewGame(); return; }
			if (Which == 2) { PC->ConsoleCommand(TEXT("quit")); return; }
		}
	}
	else if (Act >= 0)
	{
		switch (Act)
		{
		case 0: { const bool bCrea = TitleAfter == 3; TitleAfter = 0; bFromTitle = false; OpenScreen(H, EScreen::Title); if (bCrea) H->PendingScreen = 3; return; }
		case 1: case 2: { TitleAfter = 0; bFromTitle = false; OpenScreen(H, EScreen::Title); H->LoadGame(); return; }
		case 3: if (bSave) { TitleConfirm = 1; TitleConfSel = 1; } else { TitleAfter = 0; bFromTitle = false; OpenScreen(H, EScreen::Title); H->NewGame(); return; } break;
		case 4: bFromTitle = true; OpenScreen(H, EScreen::Sheet); return;
		case 5: bFromTitle = true; OpenScreen(H, EScreen::Inventory); return;
		case 6: bFromTitle = true; SettingsTab = 3; OpenScreen(H, EScreen::Settings); return;
		case 7: bFromTitle = true; SettingsTab = 0; OpenScreen(H, EScreen::Settings); return;
		default: TitleConfirm = 2; TitleConfSel = 1; break;
		}
	}

	// ── ouverture : fondu depuis le noir ──
	const float Black = FMath::Clamp(1.f - (T - 0.6f) / 2.4f, 0.f, 1.f);
	if (Black > 0.f) DrawRect(FLinearColor(0.f, 0.f, 0.f, Black), 0.f, 0.f, Cw, Ch);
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
	DrawAlerts(H, C);
	DrawSkillBar(H, C);
	DrawNotifications(H);
	DrawPrompt(H);
	DrawDialogue();
	DrawDeath(H);
	DrawScreens(H, C);
}
