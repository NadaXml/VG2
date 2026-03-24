// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "InteractiveMovieData.h"
#include "GameFramework/Actor.h"
#include "StoryManager.generated.h"

// 前向声明
class UFileMediaSource;

// StoryManager 特有的委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnChoiceAvailable);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndingReached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEffectTriggered, FEffectEvent, Effect);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVideoStarted, FVideoData, VideoData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVideoFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVideoProgress, float, Progress);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVideoInteractionTriggered, FVideoInteraction, Interaction);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVideoChoiceAvailable);

/**
 * 故事管理器
 * 负责驱动整个游戏流程，处理剧情推进、分支选择等
 */
UCLASS(BlueprintType, Blueprintable)
class VG_API AStoryManager : public AActor
{
	GENERATED_BODY()

public:
	AStoryManager();

protected:
	virtual void BeginPlay() override;

public:
	// 初始化故事系统
	UFUNCTION(BlueprintCallable, Category = "Story")
	void InitializeStory();

	// 开始场景
	UFUNCTION(BlueprintCallable, Category = "Story")
	bool StartScene(const FString& SceneID);

	// 推进到下一个节点
	UFUNCTION(BlueprintCallable, Category = "Story")
	bool AdvanceToNextNode();

	// 跳转到指定节点
	UFUNCTION(BlueprintCallable, Category = "Story")
	bool JumpToNode(const FString& NodeID);

	// 处理玩家选择
	UFUNCTION(BlueprintCallable, Category = "Story")
	bool HandleChoice(int32 ChoiceIndex);

	// 获取当前节点
	UFUNCTION(BlueprintCallable, Category = "Story")
	FStoryNode GetCurrentNode() const;

	// 获取可用的选择
	UFUNCTION(BlueprintCallable, Category = "Story")
	TArray<FChoiceOption> GetAvailableChoices() const;

	// 检查是否有可用选择
	UFUNCTION(BlueprintCallable, Category = "Story")
	bool HasChoices() const;

	// 检查是否是结局节点
	UFUNCTION(BlueprintCallable, Category = "Story")
	bool IsEndingNode() const;

	// 重置故事进度
	UFUNCTION(BlueprintCallable, Category = "Story")
	void ResetStory();

	// 添加场景到故事
	UFUNCTION(BlueprintCallable, Category = "Story")
	void AddScene(const FStoryScene& Scene);

	// 获取所有场景列表
	UFUNCTION(BlueprintCallable, Category = "Story")
	TArray<FString> GetSceneList() const;

	// 设置自动播放速度
	UFUNCTION(BlueprintCallable, Category = "Story")
	void SetAutoPlaySpeed(float Speed);

	// 启用/禁用自动播放
	UFUNCTION(BlueprintCallable, Category = "Story")
	void SetAutoPlayEnabled(bool bEnabled);

	// ========== 视频播放功能 ==========

	// 播放当前节点的视频
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void PlayNodeVideo();

	// 停止视频播放
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void StopVideo();

	// 暂停视频播放
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void PauseVideo();

	// 恢复视频播放
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void ResumeVideo();

	// 检查当前节点是否有视频
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	bool HasVideo() const;

	// 检查视频是否正在播放
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	bool IsVideoPlaying() const;

	// 获取视频播放进度 (0.0 - 1.0)
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	float GetVideoProgress() const;

	// 获取视频当前播放时间（秒）
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	float GetVideoTimeInSeconds() const;

	// 设置视频播放器组件（供蓝图绑定）
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void SetMediaPlayer(class UMediaPlayer* InMediaPlayer);

	// 注册视频媒体源（通过路径映射到 MediaSource）
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void RegisterVideoMediaSource(const FString& VideoPath, class UFileMediaSource* MediaSource);

	// 批量注册视频媒体源
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void RegisterVideoMediaSources(const TMap<FString, class UFileMediaSource*>& MediaSources);

	// 清除所有注册的媒体源
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void ClearVideoMediaSources();

	// 完成交互并继续视频播放
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	void CompleteInteractionAndResumeVideo(int32 InteractionIndex);

	// 处理视频中的选择
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	bool HandleVideoChoice(int32 ChoiceIndex, int32 InteractionIndex);

public:
	// 事件：节点改变
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnNodeChanged OnNodeChanged;

	// 事件：选择可用
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnChoiceAvailable OnChoiceAvailable;

	// 事件：场景改变
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnSceneChanged OnSceneChanged;

	// 事件：到达结局
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnEndingReached OnEndingReached;

	// 事件：特效触发
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnEffectTriggered OnEffectTriggered;

	// ========== 视频播放事件 ==========

	// 事件：视频开始播放
	UPROPERTY(BlueprintAssignable, Category = "Story Events|Video")
	FOnVideoStarted OnVideoStarted;

	// 事件：视频播放完成
	UPROPERTY(BlueprintAssignable, Category = "Story Events|Video")
	FOnVideoFinished OnVideoFinished;

	// 事件：视频进度更新
	UPROPERTY(BlueprintAssignable, Category = "Story Events|Video")
	FOnVideoProgress OnVideoProgress;

	// 事件：视频交互触发
	UPROPERTY(BlueprintAssignable, Category = "Story Events|Video")
	FOnVideoInteractionTriggered OnVideoInteractionTriggered;

	// 事件：视频中的选择可用
	UPROPERTY(BlueprintAssignable, Category = "Story Events|Video")
	FOnVideoChoiceAvailable OnVideoChoiceAvailable;

protected:
	// 当前节点数据
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Story")
	FStoryNode CurrentNode;

	// 当前场景ID
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Story")
	FString CurrentSceneID;

	// 自动播放启用
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	bool bAutoPlayEnabled;

	// 自动播放速度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	float AutoPlaySpeed;

	// 当前自动播放计时器
	UPROPERTY()
	FTimerHandle AutoPlayTimerHandle;

	// ========== 视频播放相关属性 ==========

	// Media Player 组件引用（用于 VideoPlayer 类型）
	UPROPERTY()
	class UMediaPlayer* MediaPlayer;

	// 视频是否正在播放
	UPROPERTY()
	bool bIsVideoPlaying;

	// 视频播放进度追踪计时器
	UPROPERTY()
	FTimerHandle VideoProgressTimerHandle;

	// 视频路径到媒体源的映射（用于 JSON 数据查找 MediaSource）
	UPROPERTY()
	TMap<FString, class UFileMediaSource*> VideoMediaSourceMap;

	// ========== 视频交互相关 ==========

	// 当前已触发的交互索引
	UPROPERTY()
	TArray<int32> TriggeredInteractions;

	// 视频是否因交互而暂停
	UPROPERTY()
	bool bIsPausedByInteraction;

	// 当前视频交互索引（用于视频中的选择）
	UPROPERTY()
	int32 CurrentVideoInteractionIndex;

protected:
	// 处理节点逻辑
	void ProcessNode(const FStoryNode& Node);

	// 应用节点效果
	void ApplyNodeEffects(const FStoryNode& Node);

	// 检查选择可用性
	bool IsChoiceAvailable(const FChoiceOption& Choice) const;

	// 触发自动播放
	void StartAutoPlay();

	// 停止自动播放
	void StopAutoPlay();

	// 自动播放回调
	void OnAutoPlayTimer();

	// ========== 视频播放相关方法 ==========

	// 使用 Media Player 播放视频
	void PlayVideoWithMediaPlayer(const FVideoData& VideoData);
	

	// 视频播放完成回调
	UFUNCTION()
	void OnVideoPlaybackFinished();

	// 视频进度更新回调
	UFUNCTION()
	void OnVideoProgressUpdate();

	// 开始视频进度追踪
	void StartVideoProgressTracking();

	// 停止视频进度追踪
	void StopVideoProgressTracking();

	// ========== 视频交互相关方法 ==========

	// 检查并触发交互
	void CheckAndTriggerInteractions(float VideoTime);

	// 触发交互
	void TriggerInteraction(int32 InteractionIndex);

	// 恢复因交互暂停的视频
	void ResumeVideoAfterInteraction();

	// 处理交互自动推进回调
	UFUNCTION()
	void HandleInteractionAutoAdvance();

	// 获取视频交互的选择项
	UFUNCTION(BlueprintCallable, Category = "Story|Video")
	TArray<FChoiceOption> GetVideoInteractionChoices(int32 InteractionIndex) const;
};
