// Lecture des fichiers de données par Unreal (chemins Unicode sûrs), puis analyse par le noyau C++ de Vélorne.
#pragma once
#include "CoreMinimal.h"
#include "VelorneJson.h"

namespace VelorneFiles
{
	/** Lit et analyse un fichier JSON (chemin Unreal). Renvoie faux en cas d'échec (journal d'erreur). */
	VELORNE_API bool Read(const FString& Path, velorne::Json& Out);
	/** Tous les fichiers .json d'un dossier, triés par nom. */
	VELORNE_API TArray<FString> List(const FString& Directory);
	VELORNE_API FString DataDir();   // Content/Data
}
