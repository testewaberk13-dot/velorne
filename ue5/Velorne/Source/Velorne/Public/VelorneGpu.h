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
