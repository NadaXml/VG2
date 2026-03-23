// Copyright Epic Games, Inc. All Rights Reserved.

#include "SaveSystem.h"
#include "GameFramework/SaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "InteractiveMovieSaveGame.h"
#include "InteractiveMovieGameInstance.h"
#include "Misc/Paths.h"

USaveSystem::USaveSystem()
{
	bAutoSaveEnabled = true;
	AutoSaveIntervalMinutes = 10.0f;
	MaxSaveGames = 10;
	SaveSlotPrefix = TEXT("Save_");
}

void USaveSystem::Initialize()
{
	UE_LOG(LogTemp, Log, TEXT("SaveSystem Initialized"));
	RefreshSaveGameList();

	if (bAutoSaveEnabled)
	{
		StartAutoSave();
	}
}

bool USaveSystem::SaveGame(const FString& SaveName, const FGlobalGameState& GameState, const FString& ScreenshotPath)
{
	FString SaveSlotName = GenerateSaveSlotName(SaveName);

	UInteractiveMovieSaveGame* SaveGameInstance = Cast<UInteractiveMovieSaveGame>(
		UGameplayStatics::CreateSaveGameObject(UInteractiveMovieSaveGame::StaticClass()));

	if (!SaveGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create save game instance"));
		OnGameSaved.Broadcast(SaveName, false);
		return false;
	}

	SaveGameInstance->SaveName = SaveName;
	SaveGameInstance->GameState = GameState;
	SaveGameInstance->SaveTime = FDateTime::Now();
	SaveGameInstance->ScreenshotPath = ScreenshotPath;

	if (!UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveSlotName, 0))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save game to slot: %s"), *SaveSlotName);
		OnGameSaved.Broadcast(SaveName, false);
		return false;
	}

	RefreshSaveGameList();
	OnGameSaved.Broadcast(SaveName, true);

	UE_LOG(LogTemp, Log, TEXT("Game saved: %s"), *SaveName);
	return true;
}

bool USaveSystem::LoadGame(const FString& SaveSlotName, FGlobalGameState& OutGameState)
{
	if (!UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Save game not found: %s"), *SaveSlotName);
		OnGameLoaded.Broadcast(SaveSlotName, false);
		return false;
	}

	USaveGame* LoadedSave = UGameplayStatics::LoadGameFromSlot(SaveSlotName, 0);

	if (!LoadedSave)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load save game from slot: %s"), *SaveSlotName);
		OnGameLoaded.Broadcast(SaveSlotName, false);
		return false;
	}

	UInteractiveMovieSaveGame* SaveGameInstance = Cast<UInteractiveMovieSaveGame>(LoadedSave);
	if (!SaveGameInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid save game format"));
		OnGameLoaded.Broadcast(SaveSlotName, false);
		return false;
	}

	OutGameState = SaveGameInstance->GameState;
	OnGameLoaded.Broadcast(SaveSlotName, true);

	UE_LOG(LogTemp, Log, TEXT("Game loaded from: %s"), *SaveSlotName);
	return true;
}

bool USaveSystem::DeleteSaveGame(const FString& SaveSlotName)
{
	if (!UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Save game not found: %s"), *SaveSlotName);
		return false;
	}

	if (!UGameplayStatics::DeleteGameInSlot(SaveSlotName, 0))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to delete save game: %s"), *SaveSlotName);
		return false;
	}

	RefreshSaveGameList();
	UE_LOG(LogTemp, Log, TEXT("Save game deleted: %s"), *SaveSlotName);
	return true;
}

bool USaveSystem::AutoSave(const FGlobalGameState& GameState)
{
	FString AutoSaveName = TEXT("AutoSave");
	return SaveGame(AutoSaveName, GameState);
}

bool USaveSystem::QuickSave(const FGlobalGameState& GameState)
{
	FString QuickSaveName = TEXT("QuickSave");
	return SaveGame(QuickSaveName, GameState);
}

bool USaveSystem::QuickLoad(FGlobalGameState& OutGameState)
{
	FString QuickSaveSlot = GenerateSaveSlotName(TEXT("QuickSave"));
	return LoadGame(QuickSaveSlot, OutGameState);
}

TArray<FSaveGameData> USaveSystem::GetAllSaveGames()
{
	RefreshSaveGameList();
	return CachedSaveGames;
}

bool USaveSystem::GetLatestSaveGame(FSaveGameData& OutSaveData)
{
	if (CachedSaveGames.Num() == 0)
	{
		return false;
	}

	CachedSaveGames.Sort([](const FSaveGameData& A, const FSaveGameData& B)
	{
		return A.SaveTime > B.SaveTime;
	});

	OutSaveData = CachedSaveGames[0];
	return true;
}

bool USaveSystem::SaveGameExists(const FString& SaveSlotName)
{
	return UGameplayStatics::DoesSaveGameExist(SaveSlotName, 0);
}

int32 USaveSystem::GetSaveGameCount() const
{
	return CachedSaveGames.Num();
}

bool USaveSystem::ClearAllSaveGames()
{
	for (const FSaveGameData& SaveData : CachedSaveGames)
	{
		UGameplayStatics::DeleteGameInSlot(SaveData.SaveSlotName, 0);
	}

	RefreshSaveGameList();
	UE_LOG(LogTemp, Log, TEXT("All save games cleared"));
	return true;
}

void USaveSystem::SetAutoSaveInterval(float IntervalMinutes)
{
	AutoSaveIntervalMinutes = FMath::Max(1.0f, IntervalMinutes);

	if (bAutoSaveEnabled)
	{
		StartAutoSave();
	}
}

void USaveSystem::SetAutoSaveEnabled(bool bEnabled)
{
	bAutoSaveEnabled = bEnabled;

	if (bAutoSaveEnabled)
	{
		StartAutoSave();
	}
	else
	{
		StopAutoSave();
	}
}

FString USaveSystem::GenerateSaveSlotName(const FString& SaveName)
{
	return SaveSlotPrefix + SaveName;
}

void USaveSystem::StartAutoSave()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(AutoSaveTimerHandle, this, &USaveSystem::OnAutoSaveTimer,
			AutoSaveIntervalMinutes * 60.0f, true);
	}
}

void USaveSystem::StopAutoSave()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(AutoSaveTimerHandle);
	}
}

void USaveSystem::OnAutoSaveTimer()
{
	// 自动存档应该通过外部调用 AutoSave() 触发
	// 这里只触发事件，由外部处理具体逻辑
	UE_LOG(LogTemp, Log, TEXT("Auto save timer triggered"));
}

void USaveSystem::RefreshSaveGameList()
{
	CachedSaveGames.Empty();

	// 简化实现：返回缓存的存档列表
	// 实际应用中应该从文件系统读取
	OnSaveGamesUpdated.Broadcast(CachedSaveGames);
}
