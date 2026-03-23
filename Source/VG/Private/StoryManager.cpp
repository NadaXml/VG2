// Copyright Epic Games, Inc. All Rights Reserved.

#include "StoryManager.h"
#include "StoryDataManager.h"
#include "GameStateManager.h"
#include "InteractiveMovieGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "MediaPlayer.h"
#include "FileMediaSource.h"

AStoryManager::AStoryManager()
{
	PrimaryActorTick.bCanEverTick = false;

	bAutoPlayEnabled = false;
	AutoPlaySpeed = 1.0f;
	CurrentSceneID = TEXT("");

	// 初始化视频相关变量
	MediaPlayer = nullptr;
	bIsVideoPlaying = false;
}

void AStoryManager::BeginPlay()
{
	Super::BeginPlay();
	InitializeStory();
}

void AStoryManager::InitializeStory()
{
	UE_LOG(LogTemp, Log, TEXT("StoryManager Initialized"));
	CurrentNode = FStoryNode();
}

bool AStoryManager::StartScene(const FString& SceneID)
{
	UInteractiveMovieGameInstance* GameInstance = Cast<UInteractiveMovieGameInstance>(GetGameInstance());
	if (!GameInstance || !GameInstance->GetStoryDataManager())
	{
		UE_LOG(LogTemp, Error, TEXT("GameInstance or StoryDataManager not found"));
		return false;
	}

	UStoryDataManager* DataManager = GameInstance->GetStoryDataManager();
	if (!DataManager->HasScene(SceneID))
	{
		UE_LOG(LogTemp, Warning, TEXT("Scene not found: %s"), *SceneID);
		return false;
	}

	CurrentSceneID = SceneID;

	if (GameInstance->GetGameStateManager())
	{
		GameInstance->GetGameStateManager()->SetCurrentScene(SceneID);
		OnSceneChanged.Broadcast(SceneID);
	}

	FStoryNode StartNode = DataManager->GetSceneStartNode(SceneID);
	if (StartNode.NodeID.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("No start node found for scene: %s"), *SceneID);
		return false;
	}

	return JumpToNode(StartNode.NodeID);
}

bool AStoryManager::AdvanceToNextNode()
{
	if (CurrentNode.bIsEndingNode)
	{
		OnEndingReached.Broadcast();
		return false;
	}

	if (CurrentNode.NextNodeID.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("No next node available"));
		return false;
	}

	return JumpToNode(CurrentNode.NextNodeID);
}

bool AStoryManager::JumpToNode(const FString& NodeID)
{
	UInteractiveMovieGameInstance* GameInstance = Cast<UInteractiveMovieGameInstance>(GetGameInstance());
	if (!GameInstance || !GameInstance->GetStoryDataManager())
	{
		return false;
	}

	UStoryDataManager* DataManager = GameInstance->GetStoryDataManager();
	if (!DataManager->HasNode(NodeID))
	{
		UE_LOG(LogTemp, Warning, TEXT("Node not found: %s"), *NodeID);
		return false;
	}

	FStoryNode NewNode = DataManager->GetNode(NodeID);
	ProcessNode(NewNode);

	return true;
}

bool AStoryManager::HandleChoice(int32 ChoiceIndex)
{
	if (ChoiceIndex < 0 || ChoiceIndex >= CurrentNode.Choices.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid choice index: %d"), ChoiceIndex);
		return false;
	}

	const FChoiceOption& Choice = CurrentNode.Choices[ChoiceIndex];
	if (!IsChoiceAvailable(Choice))
	{
		UE_LOG(LogTemp, Warning, TEXT("Choice not available"));
		return false;
	}

	// 应用好感度变化
	UInteractiveMovieGameInstance* GameInstance = Cast<UInteractiveMovieGameInstance>(GetGameInstance());
	if (GameInstance && GameInstance->GetGameStateManager())
	{
		UGameStateManager* StateManager = GameInstance->GetGameStateManager();

		for (const auto& AffectionPair : Choice.AffectionChanges)
		{
			StateManager->AddAffection(AffectionPair.Key, AffectionPair.Value);
		}
	}

	// 跳转到目标节点（如果指定了节点ID）
	if (!Choice.TargetNodeID.IsEmpty())
	{
		return JumpToNode(Choice.TargetNodeID);
	}
	// 跳转到目标场景
	else if (!Choice.TargetSceneID.IsEmpty())
	{
		return StartScene(Choice.TargetSceneID);
	}

	return false;
}

FStoryNode AStoryManager::GetCurrentNode() const
{
	return CurrentNode;
}

TArray<FChoiceOption> AStoryManager::GetAvailableChoices() const
{
	TArray<FChoiceOption> AvailableChoices;

	for (const FChoiceOption& Choice : CurrentNode.Choices)
	{
		if (IsChoiceAvailable(Choice))
		{
			AvailableChoices.Add(Choice);
		}
	}

	return AvailableChoices;
}

bool AStoryManager::HasChoices() const
{
	return GetAvailableChoices().Num() > 0;
}

bool AStoryManager::IsEndingNode() const
{
	return CurrentNode.bIsEndingNode;
}

void AStoryManager::ResetStory()
{
	CurrentNode = FStoryNode();
	CurrentSceneID = TEXT("");
	StopAutoPlay();
	UE_LOG(LogTemp, Log, TEXT("Story reset"));
}

void AStoryManager::AddScene(const FStoryScene& Scene)
{
	UInteractiveMovieGameInstance* GameInstance = Cast<UInteractiveMovieGameInstance>(GetGameInstance());
	if (GameInstance && GameInstance->GetStoryDataManager())
	{
		GameInstance->GetStoryDataManager()->AddScene(Scene);
	}
}

TArray<FString> AStoryManager::GetSceneList() const
{
	TArray<FString> SceneList;

	UInteractiveMovieGameInstance* GameInstance = Cast<UInteractiveMovieGameInstance>(GetGameInstance());
	if (GameInstance && GameInstance->GetStoryDataManager())
	{
		TArray<FStoryScene> Scenes = GameInstance->GetStoryDataManager()->GetAllScenes();
		for (const FStoryScene& Scene : Scenes)
		{
			SceneList.Add(Scene.SceneID);
		}
	}

	return SceneList;
}

void AStoryManager::SetAutoPlaySpeed(float Speed)
{
	AutoPlaySpeed = FMath::Clamp(Speed, 0.1f, 5.0f);
}

void AStoryManager::SetAutoPlayEnabled(bool bEnabled)
{
	bAutoPlayEnabled = bEnabled;

	if (bEnabled && !HasChoices())
	{
		StartAutoPlay();
	}
	else
	{
		StopAutoPlay();
	}
}

void AStoryManager::ProcessNode(const FStoryNode& Node)
{
	CurrentNode = Node;

	// 停止之前的视频播放
	if (bIsVideoPlaying)
	{
		StopVideo();
	}

	// 更新数据管理器的当前节点
	UInteractiveMovieGameInstance* GameInstanceRef = Cast<UInteractiveMovieGameInstance>(GetGameInstance());
	if (GameInstanceRef)
	{
		if (GameInstanceRef->GetStoryDataManager())
		{
			GameInstanceRef->GetStoryDataManager()->SetCurrentNode(Node.NodeID);
		}

		if (GameInstanceRef->GetGameStateManager())
		{
			GameInstanceRef->GetGameStateManager()->SetCurrentNode(Node.NodeID);

			// 应用标志位
			for (const FString& Flag : Node.TriggerFlags)
			{
				GameInstanceRef->GetGameStateManager()->AddFlag(Flag);
			}

			// 移除标志位
			for (const FString& Flag : Node.RemoveFlags)
			{
				GameInstanceRef->GetGameStateManager()->RemoveFlag(Flag);
			}
		}
	}

	// 应用节点效果
	ApplyNodeEffects(Node);

	// 广播节点改变事件
	OnNodeChanged.Broadcast(Node);

	// 检查是否有视频需要播放
	if (Node.bHasVideo && Node.bIsVideoNode)
	{
		PlayNodeVideo();
	}
	// 检查是否有可用选择
	else if (HasChoices())
	{
		OnChoiceAvailable.Broadcast();
		StopAutoPlay();
	}
	else if (!Node.bIsEndingNode)
	{
		// 使用节点持续时间或对话持续时间进行自动播放
		float Duration = Node.NodeDuration > 0.0f ? Node.NodeDuration : Node.Dialogue.DisplayDuration;
		if (Duration > 0.0f)
		{
			float Delay = Duration / AutoPlaySpeed;
			GetWorld()->GetTimerManager().SetTimer(AutoPlayTimerHandle, this, &AStoryManager::OnAutoPlayTimer, Delay, false);
		}
	}

	// 检查是否是结局节点
	if (Node.bIsEndingNode)
	{
		OnEndingReached.Broadcast();
	}
}

void AStoryManager::ApplyNodeEffects(const FStoryNode& Node)
{
	for (const FEffectEvent& Effect : Node.Effects)
	{
		OnEffectTriggered.Broadcast(Effect);
	}
}

bool AStoryManager::IsChoiceAvailable(const FChoiceOption& Choice) const
{
	if (!Choice.bIsEnabled)
	{
		return false;
	}

	UInteractiveMovieGameInstance* GameInstance = Cast<UInteractiveMovieGameInstance>(GetGameInstance());
	if (GameInstance && GameInstance->GetGameStateManager())
	{
		return GameInstance->GetGameStateManager()->HasAllFlags(Choice.RequiredFlags);
	}

	return Choice.RequiredFlags.Num() == 0;
}

void AStoryManager::StartAutoPlay()
{
	if (CurrentNode.Dialogue.DisplayDuration > 0.0f)
	{
		float Delay = CurrentNode.Dialogue.DisplayDuration / AutoPlaySpeed;
		GetWorld()->GetTimerManager().SetTimer(AutoPlayTimerHandle, this, &AStoryManager::OnAutoPlayTimer, Delay, false);
	}
}

void AStoryManager::StopAutoPlay()
{
	GetWorld()->GetTimerManager().ClearTimer(AutoPlayTimerHandle);
}

void AStoryManager::OnAutoPlayTimer()
{
	AdvanceToNextNode();
}

// ========== 视频播放功能实现 ==========

void AStoryManager::PlayNodeVideo()
{
	if (!CurrentNode.bHasVideo)
	{
		UE_LOG(LogTemp, Warning, TEXT("Current node has no video"));
		return;
	}

	const FVideoData& VideoData = CurrentNode.VideoData;

	// 根据播放器类型选择播放方式
	switch (VideoData.PlayerType)
	{
	case EVideoPlayerType::VideoPlayer:
		PlayVideoWithMediaPlayer(VideoData);
		break;
	case EVideoPlayerType::BinkVideo:
		break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("Unknown video player type"));
		break;
	}
}

void AStoryManager::StopVideo()
{
	if (MediaPlayer)
	{
		MediaPlayer->Close();
	}

	bIsVideoPlaying = false;
	StopVideoProgressTracking();
	OnVideoFinished.Broadcast();
}

void AStoryManager::PauseVideo()
{
	if (MediaPlayer && MediaPlayer->IsPlaying())
	{
		MediaPlayer->Pause();
	}
	
}

void AStoryManager::ResumeVideo()
{
	if (MediaPlayer && MediaPlayer->IsPaused())
	{
		MediaPlayer->Play();
	}
	
}

bool AStoryManager::HasVideo() const
{
	return CurrentNode.bHasVideo;
}

bool AStoryManager::IsVideoPlaying() const
{
	if (MediaPlayer && MediaPlayer->IsPlaying())
	{
		return true;
	}

	return false;
}

float AStoryManager::GetVideoProgress() const
{
	if (MediaPlayer)
	{
		FTimespan Duration = MediaPlayer->GetDuration();
		FTimespan CurrentTime = MediaPlayer->GetTime();

		float DurationSeconds = Duration.GetTotalSeconds();
		float CurrentSeconds = CurrentTime.GetTotalSeconds();

		if (DurationSeconds > 0.0f)
		{
			return CurrentSeconds / DurationSeconds;
		}
	}
	

	return 0.0f;
}

void AStoryManager::SetMediaPlayer(UMediaPlayer* InMediaPlayer)
{
	MediaPlayer = InMediaPlayer;
}

void AStoryManager::RegisterVideoMediaSource(const FString& VideoPath, UFileMediaSource* MediaSource)
{
	if (MediaSource && !VideoPath.IsEmpty())
	{
		VideoMediaSourceMap.Add(VideoPath, MediaSource);
		UE_LOG(LogTemp, Log, TEXT("Registered MediaSource for video: %s"), *VideoPath);
	}
}

void AStoryManager::RegisterVideoMediaSources(const TMap<FString, UFileMediaSource*>& MediaSources)
{
	for (const auto& Pair : MediaSources)
	{
		RegisterVideoMediaSource(Pair.Key, Pair.Value);
	}
}

void AStoryManager::ClearVideoMediaSources()
{
	VideoMediaSourceMap.Empty();
	UE_LOG(LogTemp, Log, TEXT("Cleared all registered MediaSources"));
}

void AStoryManager::PlayVideoWithMediaPlayer(const FVideoData& VideoData)
{
	if (!MediaPlayer)
	{
		UE_LOG(LogTemp, Error, TEXT("MediaPlayer is not set"));
		return;
	}

	// ========== 优先使用 MediaSource（推荐方式）==========
	// 1. 首先检查 VideoData 中是否有直接引用的 MediaSource
	if (VideoData.MediaSource)
	{
		if (MediaPlayer->OpenSource(VideoData.MediaSource))
		{
			UE_LOG(LogTemp, Log, TEXT("Opened video via MediaSource from VideoData"));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to open MediaSource from VideoData"));
			return;
		}
	}
	// 2. 尝试从映射表中查找 MediaSource
	else if (!VideoData.VideoPath.IsEmpty() && VideoMediaSourceMap.Contains(VideoData.VideoPath))
	{
		UFileMediaSource* FoundMediaSource = VideoMediaSourceMap[VideoData.VideoPath];
		if (FoundMediaSource && MediaPlayer->OpenSource(FoundMediaSource))
		{
			UE_LOG(LogTemp, Log, TEXT("Opened video via MediaSource from mapping: %s"), *VideoData.VideoPath);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to open MediaSource from mapping, trying file path"));
		}
	}
	// 3. 降级：使用文件路径（打包后可能有问题）
	else
	{
		FString VideoFilePath = VideoData.VideoPath;
		if (VideoFilePath.IsEmpty())
		{
			UE_LOG(LogTemp, Error, TEXT("Video path is empty and no MediaSource available"));
			return;
		}

		// 构建视频文件路径
		FString VideoPath = FPaths::Combine(FPaths::ProjectContentDir(), VideoFilePath);
		
		UE_LOG(LogTemp, Log, TEXT("Trying to open video file: %s"), *VideoPath);

		// 打开视频文件
		if (!MediaPlayer->OpenFile(VideoPath))
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to open video file: %s"), *VideoFilePath);
			return;
		}
		
		UE_LOG(LogTemp, Log, TEXT("Opened video via file path (fallback): %s"), *VideoFilePath);
	}

	// ========== 设置播放参数 ==========
	if (VideoData.StartTime > 0.0f)
	{
		MediaPlayer->Seek(FTimespan::FromSeconds(VideoData.StartTime));
	}

	// 开始播放
	if (VideoData.bAutoPlay)
	{
		MediaPlayer->Play();
	}

	MediaPlayer->SetLooping(VideoData.bLoop);

	bIsVideoPlaying = true;
	StartVideoProgressTracking();
	OnVideoStarted.Broadcast(VideoData);

	UE_LOG(LogTemp, Log, TEXT("Video playback started successfully"));
}

void AStoryManager::OnVideoPlaybackFinished()
{
	bIsVideoPlaying = false;
	StopVideoProgressTracking();
	OnVideoFinished.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Video playback finished"));
}

void AStoryManager::OnVideoProgressUpdate()
{
	if (MediaPlayer && MediaPlayer->IsPlaying())
	{
		float Progress = GetVideoProgress();
		OnVideoProgress.Broadcast(Progress);

		// 检查视频是否播放完成
		if (Progress >= 0.99f && !MediaPlayer->IsLooping())
		{
			OnVideoPlaybackFinished();
		}
	}
}

void AStoryManager::StartVideoProgressTracking()
{
	if (GetWorld())
	{
		// 每 0.1 秒更新一次进度
		GetWorld()->GetTimerManager().SetTimer(
			VideoProgressTimerHandle,
			this,
			&AStoryManager::OnVideoProgressUpdate,
			0.1f,
			true
		);
	}
}

void AStoryManager::StopVideoProgressTracking()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(VideoProgressTimerHandle);
	}
}
