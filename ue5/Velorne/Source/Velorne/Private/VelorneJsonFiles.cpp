#include "VelorneJsonFiles.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

DEFINE_LOG_CATEGORY_STATIC(LogVelorneFiles, Log, All);

bool VelorneFiles::Read(const FString& Path, velorne::Json& Out)
{
	FString Text;
	if (!FFileHelper::LoadFileToString(Text, *Path)) { UE_LOG(LogVelorneFiles, Error, TEXT("Lecture impossible : %s"), *Path); return false; }
	const std::string Utf8(TCHAR_TO_UTF8(*Text));
	std::string Err;
	if (!velorne::Json::Parse(Utf8, Out, &Err)) { UE_LOG(LogVelorneFiles, Error, TEXT("JSON invalide : %s (%s)"), *Path, UTF8_TO_TCHAR(Err.c_str())); return false; }
	return true;
}

TArray<FString> VelorneFiles::List(const FString& Directory)
{
	TArray<FString> Names;
	IFileManager::Get().FindFiles(Names, *FPaths::Combine(Directory, TEXT("*.json")), true, false);
	Names.Sort();
	TArray<FString> Out;
	for (const FString& N : Names) Out.Add(FPaths::Combine(Directory, N));
	return Out;
}

FString VelorneFiles::DataDir() { return FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Data")); }
