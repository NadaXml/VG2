// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "InteractiveMovieData.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AchievementManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAchievementUnlocked, const FString&, AchievementID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAchievementProgressChanged, const FString&, AchievementID);

/**
 * 成就管理器
 * 负责成就系统的管理、解锁条件和进度追踪
 */
UCLASS(BlueprintType)
class VG_API UAchievementManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// 控制是否创建此子系统
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	// 初始化成就系统
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// 反初始化
	virtual void Deinitialize() override;

	// 加载成就数据
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	bool LoadAchievements(const FString& FilePath);

	// 检查成就
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	void CheckAchievements(const FGlobalGameState& GameState);

	// 解锁成就
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	bool UnlockAchievement(const FString& AchievementID);

	// 检查成就是否已解锁
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	bool IsAchievementUnlocked(const FString& AchievementID) const;

	// 获取所有成就
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	TArray<FAchievement> GetAllAchievements() const;

	// 获取已解锁的成就
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	TArray<FAchievement> GetUnlockedAchievements() const;

	// 获取隐藏成就（仅显示已解锁的）
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	TArray<FAchievement> GetVisibleAchievements() const;

	// 添加成就
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	void AddAchievement(const FAchievement& Achievement);

	// 重置所有成就
	UFUNCTION(BlueprintCallable, Category = "Achievement")
	void ResetAllAchievements();

public:
	// 事件：成就解锁
	UPROPERTY(BlueprintAssignable, Category = "Achievement Events")
	FOnAchievementUnlocked OnAchievementUnlocked;

	// 事件：成就进度改变
	UPROPERTY(BlueprintAssignable, Category = "Achievement Events")
	FOnAchievementProgressChanged OnAchievementProgressChanged;

protected:
	// 成就列表
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Achievement")
	TMap<FString, FAchievement> Achievements;

protected:
	// 验证成就条件
	bool ValidateAchievement(const FAchievement& Achievement, const FGlobalGameState& GameState);
};
