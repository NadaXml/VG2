// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VGGameMode.generated.h"

class AVGGameState;
class AStoryManager;
class UMainMenuWidget;
class UStoryGameWidget;
class UStoryWidgetController;

/**
 * 游戏模式 - 驱动游戏逻辑的核心类
 */
UCLASS()
class VG_API AVGGameMode : public AGameModeBase
{	
	GENERATED_BODY()

public:
	AVGGameMode();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 开始游戏
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartGame(const FString& StartSceneID = TEXT("Scene_001"));

	// 开始指定场景
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartScene(const FString& SceneID);

	// 跳转到节点
	UFUNCTION(BlueprintCallable, Category = "Game")
	void JumpToNode(const FString& NodeID);

	// 处理玩家选择
	UFUNCTION(BlueprintCallable, Category = "Game")
	void HandleChoice(int32 ChoiceIndex);

	// 返回主菜单
	UFUNCTION(BlueprintCallable, Category = "Game")
	void ReturnToMainMenu();

	// 获取故事管理器
	UFUNCTION(BlueprintCallable, Category = "Game")
	AStoryManager* GetStoryManager() const { return StoryManager; }

	// 获取游戏状态
	UFUNCTION(BlueprintCallable, Category = "Game")
	AVGGameState* GetVGGameState() const;

protected:
	// 故事管理器引用
	UPROPERTY()
	AStoryManager* StoryManager;

	// 主菜单 Widget 类（在编辑器中指定蓝图）
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UMainMenuWidget> MainMenuWidgetClass;

	// 主菜单 Widget 实例
	UPROPERTY()
	UMainMenuWidget* MainMenuWidget;

	// 故事 UI 控制器类（在编辑器中指定蓝图）
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UStoryWidgetController> StoryWidgetControllerClass;

	// 故事 UI 控制器实例
	UPROPERTY()
	UStoryWidgetController* StoryWidgetController;

public:
	// 显示主菜单
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowMainMenu();

	// 隐藏主菜单
	UFUNCTION(BlueprintCallable, Category = "UI")
	void HideMainMenu();

	// 显示故事 UI
	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowStoryWidget();

	// 隐藏故事 UI
	UFUNCTION(BlueprintCallable, Category = "UI")
	void HideStoryWidget();

private:
	// 清理所有UI资源
	void CleanupUIResources();
};
