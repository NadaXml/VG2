// Copyright Epic Games, Inc. All Rights Reserved.

#include "InteractiveMovieGameInstance.h"
#include "StoryDataManager.h"
#include "GameStateManager.h"
#include "SaveSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Paths.h"

UInteractiveMovieGameInstance::UInteractiveMovieGameInstance()
{
	StoryDataFilePath = TEXT("Data/StoryData_New.json");
	AchievementDataFilePath = TEXT("/Data/Achievements.json");
	DefaultStartSceneID = TEXT("Scene_001");

	bIsInitialized = false;

	StoryDataManager = nullptr;
	GameStateManager = nullptr;
	SaveSystem = nullptr;
}

void UInteractiveMovieGameInstance::Init()
{
	Super::Init();

	UE_LOG(LogTemp, Log, TEXT("InteractiveMovieGameInstance Initialized"));

	// 创建各个管理器
	StoryDataManager = NewObject<UStoryDataManager>(this);
	GameStateManager = NewObject<UGameStateManager>(this);
	SaveSystem = NewObject<USaveSystem>(this);

	// 初始化各个管理器
	if (StoryDataManager) StoryDataManager->Initialize();
	if (GameStateManager) GameStateManager->Initialize();
	if (SaveSystem) SaveSystem->Initialize();

	InitializeAllSystems();
}

void UInteractiveMovieGameInstance::Shutdown()
{
	Super::Shutdown();
}

UStoryDataManager* UInteractiveMovieGameInstance::GetStoryDataManager()
{
	return StoryDataManager;
}

UGameStateManager* UInteractiveMovieGameInstance::GetGameStateManager()
{
	return GameStateManager;
}

USaveSystem* UInteractiveMovieGameInstance::GetSaveSystem()
{
	return SaveSystem;
}

void UInteractiveMovieGameInstance::InitializeAllSystems()
{
	UE_LOG(LogTemp, Log, TEXT("Initializing all systems"));

	// 加载故事数据
	if (StoryDataManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("Achievement not found: %s"), *StoryDataFilePath);
		FString FullPath = FPaths::ProjectContentDir() + StoryDataFilePath;
		if (FPaths::FileExists(FullPath))
		{
			StoryDataManager->LoadStoryData(FullPath);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Story data file not found: %s"), *FullPath);
		}
	}

	bIsInitialized = true;
}

void UInteractiveMovieGameInstance::StartNewGame(const FString& StartSceneID)
{
	UE_LOG(LogTemp, Log, TEXT("Starting new game: %s"), *StartSceneID);

	if (GameStateManager)
	{
		GameStateManager->ResetGameState();
		GameStateManager->SetCurrentScene(StartSceneID);
	}
}

bool UInteractiveMovieGameInstance::LoadGame(const FString& SaveSlotName)
{
	if (!SaveSystem)
	{
		UE_LOG(LogTemp, Error, TEXT("SaveSystem not available"));
		return false;
	}

	FGlobalGameState GameState;
	if (!SaveSystem->LoadGame(SaveSlotName, GameState))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load game"));
		return false;
	}

	if (GameStateManager)
	{
		GameStateManager->SetGlobalState(GameState);
	}

	UE_LOG(LogTemp, Log, TEXT("Game loaded successfully"));
	return true;
}

bool UInteractiveMovieGameInstance::SaveGame(const FString& SaveName)
{
	if (!SaveSystem || !GameStateManager)
	{
		UE_LOG(LogTemp, Error, TEXT("SaveSystem or GameStateManager not available"));
		return false;
	}

	FGlobalGameState GameState = GameStateManager->GetGlobalState();
	return SaveSystem->SaveGame(SaveName, GameState);
}

void UInteractiveMovieGameInstance::ReturnToMainMenu()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("MainMenu")));
}
