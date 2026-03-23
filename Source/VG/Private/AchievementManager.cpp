// Copyright Epic Games, Inc. All Rights Reserved.

#include "AchievementManager.h"
#include "GameStateManager.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/CommandLine.h"

bool UAchievementManager::ShouldCreateSubsystem(UObject* Outer) const
{
	// 检查配置文件是否启用
	bool bConfigEnabled = true;
	GConfig->GetBool(TEXT("AchievementSystem"), TEXT("bEnabled"), bConfigEnabled, GGameIni);
	if (!bConfigEnabled)
	{
		return false;
	}

	// 检查命令行参数是否禁用
	if (FParse::Param(FCommandLine::Get(), TEXT("NoAchievements")))
	{
		return false;
	}

	return true;
}

void UAchievementManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UE_LOG(LogTemp, Log, TEXT("AchievementManager Initialized"));

	// 加载成就数据
	FString FullPath = FPaths::ProjectContentDir() + TEXT("Data/Achievements.json");
	if (FPaths::FileExists(FullPath))
	{
		LoadAchievements(FullPath);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Achievement data file not found: %s"), *FullPath);
	}
}

void UAchievementManager::Deinitialize()
{
	Super::Deinitialize();

	UE_LOG(LogTemp, Log, TEXT("AchievementManager Deinitialized"));
}

bool UAchievementManager::LoadAchievements(const FString& FilePath)
{
	FString FileContent;
	if (!FFileHelper::LoadFileToString(FileContent, *FilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load achievements from: %s"), *FilePath);
		return false;
	}

	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(FileContent);

	if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to parse achievements JSON"));
		return false;
	}

	Achievements.Empty();

	const TArray<TSharedPtr<FJsonValue>>& AchievementsArray = JsonObject->GetArrayField(TEXT("Achievements"));
	for (const auto& AchValue : AchievementsArray)
	{
		TSharedPtr<FJsonObject> AchObj = AchValue->AsObject();
		FAchievement Achievement;

		Achievement.AchievementID = AchObj->GetStringField(TEXT("AchievementID"));
		Achievement.AchievementName = AchObj->GetStringField(TEXT("AchievementName"));
		Achievement.Description = AchObj->GetStringField(TEXT("Description"));
		Achievement.IconPath = AchObj->GetStringField(TEXT("IconPath"));
		Achievement.bIsUnlocked = AchObj->GetBoolField(TEXT("bIsUnlocked"));
		Achievement.bIsHidden = AchObj->GetBoolField(TEXT("bIsHidden"));

		const TArray<TSharedPtr<FJsonValue>>& RequiredFlagsArray = AchObj->GetArrayField(TEXT("RequiredFlags"));
		for (const auto& FlagValue : RequiredFlagsArray)
		{
			Achievement.RequiredFlags.Add(FlagValue->AsString());
		}

		Achievements.Add(Achievement.AchievementID, Achievement);
	}

	UE_LOG(LogTemp, Log, TEXT("Loaded %d achievements"), Achievements.Num());
	return true;
}

void UAchievementManager::CheckAchievements(const FGlobalGameState& GameState)
{
	for (auto& AchievementPair : Achievements)
	{
		FAchievement& Achievement = AchievementPair.Value;

		if (!Achievement.bIsUnlocked && ValidateAchievement(Achievement, GameState))
		{
			UnlockAchievement(Achievement.AchievementID);
		}
	}
}

bool UAchievementManager::UnlockAchievement(const FString& AchievementID)
{
	if (!Achievements.Contains(AchievementID))
	{
		UE_LOG(LogTemp, Warning, TEXT("Achievement not found: %s"), *AchievementID);
		return false;
	}

	if (Achievements[AchievementID].bIsUnlocked)
	{
		return false;
	}

	Achievements[AchievementID].bIsUnlocked = true;
	OnAchievementUnlocked.Broadcast(AchievementID);

	UE_LOG(LogTemp, Log, TEXT("Achievement unlocked: %s"), *AchievementID);
	return true;
}

bool UAchievementManager::IsAchievementUnlocked(const FString& AchievementID) const
{
	if (Achievements.Contains(AchievementID))
	{
		return Achievements[AchievementID].bIsUnlocked;
	}
	return false;
}

TArray<FAchievement> UAchievementManager::GetAllAchievements() const
{
	TArray<FAchievement> Result;
	Achievements.GenerateValueArray(Result);
	return Result;
}

TArray<FAchievement> UAchievementManager::GetUnlockedAchievements() const
{
	TArray<FAchievement> Result;

	for (const auto& AchievementPair : Achievements)
	{
		if (AchievementPair.Value.bIsUnlocked)
		{
			Result.Add(AchievementPair.Value);
		}
	}

	return Result;
}

TArray<FAchievement> UAchievementManager::GetVisibleAchievements() const
{
	TArray<FAchievement> Result;

	for (const auto& AchievementPair : Achievements)
	{
		const FAchievement& Achievement = AchievementPair.Value;

		if (!Achievement.bIsHidden || Achievement.bIsUnlocked)
		{
			Result.Add(Achievement);
		}
	}

	return Result;
}

void UAchievementManager::AddAchievement(const FAchievement& Achievement)
{
	Achievements.Add(Achievement.AchievementID, Achievement);
}

void UAchievementManager::ResetAllAchievements()
{
	for (auto& AchievementPair : Achievements)
	{
		AchievementPair.Value.bIsUnlocked = false;
	}

	UE_LOG(LogTemp, Log, TEXT("All achievements reset"));
}

bool UAchievementManager::ValidateAchievement(const FAchievement& Achievement, const FGlobalGameState& GameState)
{
	for (const FString& RequiredFlag : Achievement.RequiredFlags)
	{
		if (!GameState.ActiveFlags.Contains(RequiredFlag))
		{
			return false;
		}
	}

	return true;
}
