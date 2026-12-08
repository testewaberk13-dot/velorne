#include "VelorneGameMode.h"
#include "VelorneCharacter.h"
#include "VelorneHUD.h"

AVelorneGameMode::AVelorneGameMode()
{
	DefaultPawnClass = AVelorneCharacter::StaticClass();
	HUDClass = AVelorneHUD::StaticClass();
}
