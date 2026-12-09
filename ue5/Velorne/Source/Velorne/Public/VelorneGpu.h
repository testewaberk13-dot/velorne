// Carte graphique intégrée (Intel HD/UHD) : profil « ultra léger » du portable du créateur (Intel HD 520, pilote de 2017),
// qui décroche (DXGI HUNG) sous les pics de travail. Une carte puissante n'est pas concernée.
// -VelorneCielComplet ignore ce profil (rendu normal partout) ; -VelorneLeger le force sur n'importe quelle carte.
#pragma once
#include "CoreMinimal.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace VelorneGpu
{
	// Essais de diagnostic : -VelorneSans=sol,village,kits,eau,decor,pnj retire ces éléments du monde (voir Outils\essais_graphiques.bat).
	inline bool Without(const TCHAR* Part)
	{
		static const FString List = [] { FString V; FParse::Value(FCommandLine::Get(), TEXT("VelorneSans="), V, false); return V.ToLower(); }();
		return !List.IsEmpty() && List.Contains(Part);
	}

	inline bool UltraLight()
	{
		static const bool bLight = [] {
			if (FParse::Param(FCommandLine::Get(), TEXT("VelorneLeger"))) return true;
			if (FParse::Param(FCommandLine::Get(), TEXT("VelorneCielComplet"))) return false;
			const FString Gpu = FPlatformMisc::GetPrimaryGPUBrand();
			return Gpu.Contains(TEXT("Intel")) && (Gpu.Contains(TEXT("HD Graphics")) || Gpu.Contains(TEXT("UHD Graphics")));
		}();
		return bLight;
	}
}
