// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "InteractiveMovieData.h"
#include "UObject/NoExportTypes.h"
#include "SaveSystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGameSaved, const FString&, SaveName, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGameLoaded, const FString&, SaveName, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSaveGamesUpdated, const TArray<FSaveGameData>&, SaveGames);

/**
 * 存档系统
 * 负责游戏存档、读档、自动存档等功能
 */
UCLASS(BlueprintType, Blueprintable)
class VG_API USaveSystem : public UObject
{
	GENERATED_BODY()

public:
	USaveSystem();

	// 初始化存档系统
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void Initialize();

	// 保存游戏
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool SaveGame(const FString& SaveName, const FGlobalGameState& GameState, const FString& ScreenshotPath = TEXT(""));

	// 加载游戏
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool LoadGame(const FString& SaveSlotName, FGlobalGameState& OutGameState);

	// 删除存档
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool DeleteSaveGame(const FString& SaveSlotName);

	// 自动保存
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool AutoSave(const FGlobalGameState& GameState);

	// 快速保存
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool QuickSave(const FGlobalGameState& GameState);

	// 快速读取
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool QuickLoad(FGlobalGameState& OutGameState);

	// 获取所有存档
	UFUNCTION(BlueprintCallable, Category = "Save System")
	TArray<FSaveGameData> GetAllSaveGames();

	// 获取最新存档
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool GetLatestSaveGame(FSaveGameData& OutSaveData);

	// 检查存档是否存在
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool SaveGameExists(const FString& SaveSlotName);

	// 获取存档数量
	UFUNCTION(BlueprintCallable, Category = "Save System")
	int32 GetSaveGameCount() const;

	// 清除所有存档
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool ClearAllSaveGames();

	// 设置自动存档间隔
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SetAutoSaveInterval(float IntervalMinutes);

	// 启用/禁用自动存档
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SetAutoSaveEnabled(bool bEnabled);

public:
	// 事件：游戏保存完成
	UPROPERTY(BlueprintAssignable, Category = "Save System Events")
	FOnGameSaved OnGameSaved;

	// 事件：游戏加载完成
	UPROPERTY(BlueprintAssignable, Category = "Save System Events")
	FOnGameLoaded OnGameLoaded;

	// 事件：存档列表更新
	UPROPERTY(BlueprintAssignable, Category = "Save System Events")
	FOnSaveGamesUpdated OnSaveGamesUpdated;

protected:
	// 自动存档启用
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save System")
	bool bAutoSaveEnabled;

	// 自动存档间隔（分钟）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save System")
	float AutoSaveIntervalMinutes;

	// 最大存档数量
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save System")
	int32 MaxSaveGames;

	// 存档槽前缀
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save System")
	FString SaveSlotPrefix;

	// 自动存档计时器
	UPROPERTY()
	FTimerHandle AutoSaveTimerHandle;

protected:
	// 生成存档槽名称
	FString GenerateSaveSlotName(const FString& SaveName);

	// 开始自动存档
	void StartAutoSave();

	// 停止自动存档
	void StopAutoSave();

	// 自动存档回调
	void OnAutoSaveTimer();

	// 刷新存档列表
	void RefreshSaveGameList();

protected:
	// 缓存的存档列表
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save System")
	TArray<FSaveGameData> CachedSaveGames;
};
