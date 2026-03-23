// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "InteractiveMovieGameInstance.generated.h"

class UStoryDataManager;
class UGameStateManager;
class USaveSystem;

/**
 * 互动影游游戏实例
 * 作为整个游戏系统的入口，管理所有核心系统
 */
UCLASS()
class VG_API UInteractiveMovieGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UInteractiveMovieGameInstance();

protected:
	virtual void Init() override;
	virtual void Shutdown() override;

public:
	// 获取故事数据管理器
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	UStoryDataManager* GetStoryDataManager();

	// 获取游戏状态管理器
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	UGameStateManager* GetGameStateManager();

	// 获取存档系统
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	USaveSystem* GetSaveSystem();

	// 初始化所有系统
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	void InitializeAllSystems();

	// 开始新游戏
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	void StartNewGame(const FString& StartSceneID);

	// 加载游戏
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	bool LoadGame(const FString& SaveSlotName);

	// 保存游戏
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	bool SaveGame(const FString& SaveName);

	// 返回主菜单
	UFUNCTION(BlueprintCallable, Category = "Game Systems")
	void ReturnToMainMenu();

public:
	// 故事数据文件路径
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString StoryDataFilePath;

	// 成就数据文件路径
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString AchievementDataFilePath;

	// 默认起始场景ID
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString DefaultStartSceneID;

protected:
	// 故事数据管理器
	UPROPERTY()
	UStoryDataManager* StoryDataManager;

	// 游戏状态管理器
	UPROPERTY()
	UGameStateManager* GameStateManager;

	// 存档系统
	UPROPERTY()
	USaveSystem* SaveSystem;

	// 是否已初始化
	UPROPERTY()
	bool bIsInitialized;
};
