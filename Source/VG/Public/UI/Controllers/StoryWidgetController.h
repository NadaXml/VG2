// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/UIControllerBase.h"
#include "InteractiveMovieData.h"
#include "StoryWidgetController.generated.h"

class AStoryManager;
class UStoryGameWidget;

// Story UI 数据结构（用于数据驱动）
USTRUCT(BlueprintType)
struct FStoryUIData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString SpeakerName;

	UPROPERTY(BlueprintReadOnly)
	FString DialogueText;

	UPROPERTY(BlueprintReadOnly)
	float DisplayDuration;

	UPROPERTY(BlueprintReadOnly)
	TArray<FChoiceOption> Choices;

	UPROPERTY(BlueprintReadOnly)
	bool bHasVideo;

	UPROPERTY(BlueprintReadOnly)
	FVideoData VideoData;

	UPROPERTY(BlueprintReadOnly)
	bool bIsEnding;
};

// Story UI 事件委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStoryUIDataChanged, const FStoryUIData&, UIData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStoryChoicesChanged, const TArray<FChoiceOption>&, Choices);

/**
 * Story UI控制器
 * 处理故事相关的业务逻辑，通过数据驱动控制Widget
 * 负责创建和管理StoryGameWidget
 */
UCLASS(BlueprintType, Blueprintable)
class VG_API UStoryWidgetController : public UUIControllerBase
{
	GENERATED_BODY()

public:
	UStoryWidgetController();

	// UUIControllerBase接口
	virtual void Initialize() override;
	virtual void Cleanup() override;

	// ========== StoryWidget专属方法 ==========

	// 创建StoryWidget
	UFUNCTION(BlueprintCallable, Category = "Story Controller", meta = (WorldContext = "WorldContextObject"))
	UStoryGameWidget* CreateStoryWidget(UObject* WorldContextObject);

	// 获取StoryWidget
	UFUNCTION(BlueprintPure, Category = "Story Controller")
	UStoryGameWidget* GetStoryWidget() const;

	// ========== StoryManager绑定 ==========

	// 绑定StoryManager
	UFUNCTION(BlueprintCallable, Category = "Story Controller")
	void BindStoryManager(AStoryManager* InStoryManager);

	// 解绑StoryManager
	UFUNCTION(BlueprintCallable, Category = "Story Controller")
	void UnbindStoryManager();
	
	UFUNCTION(BlueprintCallable, Category = "Story Controller")
	void PrepareMediaPlayer();

	// 获取当前UI数据
	UFUNCTION(BlueprintPure, Category = "Story Controller")
	FStoryUIData GetCurrentUIData() const { return CurrentUIData; }

	// 玩家做出选择
	UFUNCTION(BlueprintCallable, Category = "Story Controller")
	void MakeChoice(int32 ChoiceIndex);

	// 推进到下一个节点
	UFUNCTION(BlueprintCallable, Category = "Story Controller")
	void AdvanceToNextNode();

	// 获取StoryManager
	UFUNCTION(BlueprintPure, Category = "Story Controller")
	AStoryManager* GetStoryManager() const { return StoryManager; }

public:
	// 事件：UI数据变化
	UPROPERTY(BlueprintAssignable, Category = "Story Controller Events")
	FOnStoryUIDataChanged OnUIDataChanged;

	// 事件：选择列表变化
	UPROPERTY(BlueprintAssignable, Category = "Story Controller Events")
	FOnStoryChoicesChanged OnChoicesChanged;

protected:
	// UUIControllerBase接口
	virtual void OnWidgetBound_Implementation() override;
	virtual void OnWidgetUnbound_Implementation() override;

	// 更新UI数据
	void UpdateUIData(const FStoryNode& Node);

	// 通知Widget刷新
	void NotifyUIDataChanged();

protected:
	// StoryWidget类（可在编辑器中设置）
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Story Controller")
	TSubclassOf<UStoryGameWidget> StoryWidgetClass;

private:
	// 关联的StoryManager
	UPROPERTY()
	AStoryManager* StoryManager;

	// 当前UI数据
	UPROPERTY()
	FStoryUIData CurrentUIData;

	// StoryManager事件回调
	UFUNCTION()
	void OnNodeChangedHandler(FStoryNode Node);

	UFUNCTION()
	void OnChoiceAvailableHandler();

	UFUNCTION()
	void OnSceneChangedHandler(FString SceneID);

	UFUNCTION()
	void OnEndingReachedHandler();
};
