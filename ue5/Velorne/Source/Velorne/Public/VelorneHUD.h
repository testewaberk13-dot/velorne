// Interface du héros (équivalent de p1_hud.gd / hud_phase1.gd) selon le « Dossier évolutif des interfaces » v1.1 :
// cadre du joueur, minicarte, barre de compétences, cible, boss, dialogues, invites, notifications.
// Dessinée dans le code (aucun fichier .uasset). Réglages : velorne.HudEchelle, velorne.HudTexte, velorne.HudOpacite.
// Règle du dossier : aucune donnée fictive. Seules les ressources et informations réelles du jeu sont affichées.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Engine/Texture2D.h"
#include "VelorneHUD.generated.h"

UCLASS()
class VELORNE_API AVelorneHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

private:
	// écrans plein cadre
	void DrawWorldMapIn(class AVelorneCharacter* H, float X, float Y, float W, float Hh);
	void DrawAlerts(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C);
	void DrawJournal(class AVelorneCharacter* H);
	// modules du HUD
	void DrawPlayerFrame(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C);
	void DrawMinimap(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C);
	void DrawSkillBar(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C);
	void DrawTarget(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C);
	void DrawNotifications(class AVelorneCharacter* H);
	void DrawPrompt(class AVelorneCharacter* H);
	void DrawDialogue();
	void DrawDeath(class AVelorneCharacter* H);
	// éléments de style
	void Bar(float X, float Y, float W, float H, float Ratio, const FLinearColor& Color, const FString& Label);
	void Panel(float X, float Y, float W, float H, float Alpha = -1.f);
	void Frame(float X, float Y, float W, float H, const FLinearColor& Color, float Thick = 1.f);
	void Txt(const FString& S, float X, float Y, const FLinearColor& Color, float Scale = 1.f, bool bMedium = false);
	float TextW(const FString& S, float Scale = 1.f, bool bMedium = false);
	void Badge(const FString& Key, float X, float Y, float Size);
	void DrawCompass(class AVelorneCharacter* H);
	void DrawTracker(class AVelorneCharacter* H);
	void DrawShortcuts(class AVelorneCharacter* H);
	void DrawQuickUse(class AVelorneCharacter* H);
	void Corners(float X, float Y, float W, float H);
	// kit graphique de la refonte des interfaces
	void Fill(float X, float Y, float W, float H, const FLinearColor& Top, const FLinearColor& Bot);
	void Tex(const FString& Name, float X, float Y, float W, float H, const FLinearColor& Tint = FLinearColor::White, bool bFlipU = false, bool bFlipV = false, EBlendMode Blend = BLEND_Translucent);
	void Coins(float X, float Y, float W, float H, float Sz = 0.f);
	void Disc(float Cx, float Cy, float R, const FLinearColor& Col);
	void Diamond(float Cx, float Cy, float R, const FLinearColor& Col);
	void Medal(const FString& Key, float Cx, float Cy, float D, bool bSel = false);
	void Round(const FString& PicName, float X, float Y, float D);
	void Slice(const FString& Name, float X, float Y, float W, float H, float BorderTex, float BorderScr, const FLinearColor& Tint = FLinearColor::White);
	void Cell(float X, float Y, float S, const FLinearColor& Edge, bool bLit);
	class UFont* LoadFont(const TCHAR* File, int32 Size);
	class UFont* PickFont(bool bMedium);
	void Logo(const FString& S, float X, float Y, const FLinearColor& Color, float Scale = 1.f);
	UPROPERTY() TMap<FString, class UFont*> Fonts;
	void Wrap(const FString& S, float Wd, float Scale, TArray<FString>& Out);
	void EquipSlot(class AVelorneCharacter* H, int32 I, float X, float Y, float Sz, FString& Tip);
	void DrawModel(class AVelorneCharacter* H, float X, float Y, float W, float Hh);
	/** Icône PNG du dossier Interface/ (provisoire, générée par Outils/generer_icones.py), chargée une fois ; nullptr si absente. */
	UTexture2D* Icon(const FString& Name);
	void Pic(const FString& Name, float X, float Y, float W, float H, const FLinearColor& Tint = FLinearColor::White);
	UPROPERTY() TMap<FString, UTexture2D*> Icons;
	TSet<FString> MissingIcons;

	// écrans plein cadre (lots 2 à 4)
	enum class EScreen : uint8 { None, Sheet, Inventory, Magic, Quests, Social, Settings, Menu, Creation, Craft, Map, Title };
	void DrawScreens(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C);
	void ScreenSheet(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenInventory(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C, float X, float Y, float W);
	void ScreenMagic(class AVelorneCharacter* H, class UVelorneCombatSubsystem* C, float X, float Y, float W);
	void ScreenQuests(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenSocial(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenSettings(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenMenu(class AVelorneCharacter* H, float X, float Y, float W);
	/** Écran titre (menu principal) : décor peint en plans, animé dans le code, 9 entrées, confirmations. */
	void ScreenTitle(class AVelorneCharacter* H, class APlayerController* PC);
	/** Limite d'images par seconde et arrêt du dessin du monde pendant l'écran titre ; remis à l'état normal à la sortie. */
	void UpdateTitleState(bool bWant);
	void ScreenCreation(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenCraft(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenMerchant(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenCamp(class AVelorneCharacter* H, float X, float Y, float W);
	void ScreenControls(class AVelorneCharacter* H, float X, float Y, float W);
	/** Touche réglée (clavier ou manette) de l'action d'écran ou de raccourci, pressée à cet instant. */
	bool BindPressed(class APlayerController* PC, class AVelorneCharacter* H, const char* Id) const;
	FString BindLabel(class AVelorneCharacter* H, const char* Id, int32 Dev) const;
	// état des écrans
	int32 CraftStation = 0, CraftSel = 0, SettingsTab = 0;
	bool bCraftUpgrade = false;
	FString ItemTip;
	// remappage
	FString RemapId; int32 RemapDev = 0; uint64 RemapFrame = 0; FString RemapMsg;
	// création
	FString CreaRace = TEXT("humain"); bool bCreaName = false; bool bCreaInit = false;
	int32 ControlsScroll = 0;
	bool Button(const FString& Label, float X, float Y, float W, float H, bool bActive = false);
	void OpenScreen(class AVelorneCharacter* H, EScreen S);
	EScreen Screen = EScreen::None;
	int32 SocialTab = 0;
	bool bClick = false;
	float Mx = 0.f, My = 0.f;

	// état de la refonte des écrans
	float ContentH = 600.f;
	FString ScreenHint, InvTip;
	int32 InvFilter = 0, InvScroll = 0, InvSel = -1, QuestFilter = 0, QuestSel = 0;
	float ModelYaw = 25.f, ModelZoom = 1.f, PrevMx = 0.f;
	UPROPERTY() class UTextureRenderTarget2D* ModelRT = nullptr;
	UPROPERTY() class ASceneCapture2D* ModelCap = nullptr;

	// écran titre
	bool bTitleShown = false, bFromTitle = false, bTitleHeld = false;
	int32 TitleAfter = 0, TitleSel = 0, TitleConfirm = 0, TitleConfSel = 1, TitleAutoQ = 2;
	float TitleStart = 0.f, TitleHlY = 367.f, TitleMx = 0.f, TitleMy = 0.f, TitleDtAvg = 0.016f, SavedMaxFps = 0.f, TitlePrevMx = -1.f, TitlePrevMy = -1.f;
	bool bTitleAutoDone = false;

	float PlayerFrameBottom = 0.f;
	float Ui = 1.f;        // échelle générale (résolution × réglage)
	float Tx = 1.f;        // échelle du texte
	float Opacity = 0.82f; // opacité des panneaux
};
