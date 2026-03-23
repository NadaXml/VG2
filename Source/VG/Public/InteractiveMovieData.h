// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "InteractiveMovieData.generated.h"

/**
 * 视频播放器类型枚举
 */
UENUM(BlueprintType)
enum class EVideoPlayerType : uint8
{
	// 使用 Bink Video 播放
	BinkVideo UMETA(DisplayName = "Bink Video"),
	// 使用 Unreal Media Player 播放
	VideoPlayer UMETA(DisplayName = "Media Player")
};

/**
 * 视频播放数据结构
 */
USTRUCT(BlueprintType)
struct FVideoData
{
	GENERATED_BODY()

	// 视频播放器类型
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	EVideoPlayerType PlayerType;

	// 媒体源资产（推荐方式，打包时自动处理路径）
	// 在编辑器中创建 FileMediaSource 资产并设置视频路径
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	class UFileMediaSource* MediaSource;

	// 视频文件路径（相对于 Content/Movies 目录）
	// 当 MediaSource 为空时使用此路径（降级方案）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	FString VideoPath;

	// Bink 视频文件路径（.bk2 文件）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	FString BinkVideoPath;

	// 是否循环播放
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	bool bLoop;

	// 是否自动播放
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	bool bAutoPlay;

	// 视频音量 (0.0 - 1.0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	float Volume;

	// 播放起始时间（秒）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	float StartTime;

	// 是否保持宽高比
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	bool bMaintainAspectRatio;

	// 是否全屏播放
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	bool bFullScreen;

	FVideoData()
		: PlayerType(EVideoPlayerType::VideoPlayer)
		, MediaSource(nullptr)
		, VideoPath(TEXT(""))
		, BinkVideoPath(TEXT(""))
		, bLoop(false)
		, bAutoPlay(true)
		, Volume(1.0f)
		, StartTime(0.0f)
		, bMaintainAspectRatio(true)
		, bFullScreen(false)
	{
	}
};

/**
 * 对话行数据结构
 */
USTRUCT(BlueprintType)
struct FDialogueLine
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FString SpeakerName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FString DialogueText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	class UTexture2D* SpeakerPortrait;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	float DisplayDuration;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	class USoundBase* VoiceClip;

	FDialogueLine()
		: SpeakerName(TEXT(""))
		, DialogueText(TEXT(""))
		, SpeakerPortrait(nullptr)
		, DisplayDuration(3.0f)
		, VoiceClip(nullptr)
	{
	}
};

/**
 * 选择分支数据结构
 */
USTRUCT(BlueprintType)
struct FChoiceOption
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Choice")
	FString ChoiceText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Choice")
	FString TargetSceneID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Choice")
	FString TargetNodeID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Choice")
	int32 TargetNodeIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Choice")
	TMap<FString, int32> AffectionChanges;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Choice")
	bool bIsEnabled;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Choice")
	TArray<FString> RequiredFlags;

	FChoiceOption()
		: ChoiceText(TEXT(""))
		, TargetSceneID(TEXT(""))
		, TargetNodeIndex(-1)
		, bIsEnabled(true)
	{
	}
};

/**
 * 特效事件数据结构
 */
USTRUCT(BlueprintType)
struct FEffectEvent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	FString EffectName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	FString EffectParameter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	float Duration;

	FEffectEvent()
		: EffectName(TEXT(""))
		, EffectParameter(TEXT(""))
		, Duration(1.0f)
	{
	}
};

/**
 * 剧情节点数据结构
 */
USTRUCT(BlueprintType)
struct FStoryNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FString NodeID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FString SceneID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FDialogueLine Dialogue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	class UTexture2D* BackgroundImage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	TArray<FChoiceOption> Choices;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	TArray<FString> TriggerFlags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	TArray<FString> RemoveFlags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	TArray<FEffectEvent> Effects;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	class USoundBase* BackgroundMusic;

	// 视频数据（可选）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FVideoData VideoData;

	// 是否播放视频
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	bool bHasVideo;

	// 节点持续时间（秒），用于视频播放或自动推进
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	float NodeDuration;

	// 节点类型：对话、视频或选择
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	bool bIsVideoNode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FString NextNodeID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	bool bIsEndingNode;

	FStoryNode()
		: NodeID(TEXT(""))
		, SceneID(TEXT(""))
		, BackgroundImage(nullptr)
		, BackgroundMusic(nullptr)
		, bHasVideo(false)
		, NodeDuration(0.0f)
		, bIsVideoNode(false)
		, NextNodeID(TEXT(""))
		, bIsEndingNode(false)
	{
	}
};

/**
 * 剧情场景数据结构
 */
USTRUCT(BlueprintType)
struct FStoryScene
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FString SceneID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FString SceneName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	TArray<FStoryNode> Nodes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	FString StartNodeID;

	FStoryScene()
		: SceneID(TEXT(""))
		, SceneName(TEXT(""))
		, StartNodeID(TEXT(""))
	{
	}
};

/**
 * 角色状态数据结构
 */
USTRUCT(BlueprintType)
struct FCharacterState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	FString CharacterID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	FString CharacterName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	int32 AffectionLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	TMap<FString, int32> AffectionPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	bool bIsUnlocked;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	bool bIsMet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
	TArray<FString> UnlockedFlags;

	FCharacterState()
		: CharacterID(TEXT(""))
		, CharacterName(TEXT(""))
		, AffectionLevel(0)
		, bIsUnlocked(false)
		, bIsMet(false)
	{
	}
};

/**
 * 全局游戏状态数据结构
 */
USTRUCT(BlueprintType)
struct FGlobalGameState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	FString CurrentSceneID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	FString CurrentNodeID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	TSet<FString> ActiveFlags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	int32 CurrentChapter;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	FDateTime LastPlayTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	float TotalPlayTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	TArray<FString> CompletedScenes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	TMap<FString, FCharacterState> CharacterStates;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
	TMap<FString, int32> Variables;

	FGlobalGameState()
		: CurrentSceneID(TEXT(""))
		, CurrentNodeID(TEXT(""))
		, CurrentChapter(1)
		, TotalPlayTime(0.0f)
	{
	}
};

/**
 * 存档数据结构
 */
USTRUCT(BlueprintType)
struct FSaveGameData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FString SaveName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FString SaveSlotName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FDateTime SaveTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FString ScreenshotPath;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FGlobalGameState GameState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 PlayTimeMinutes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FString ChapterTitle;

	FSaveGameData()
		: SaveName(TEXT(""))
		, SaveSlotName(TEXT(""))
		, PlayTimeMinutes(0)
		, ChapterTitle(TEXT(""))
	{
	}
};

/**
 * 成就数据结构
 */
USTRUCT(BlueprintType)
struct FAchievement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Achievement")
	FString AchievementID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Achievement")
	FString AchievementName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Achievement")
	FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Achievement")
	FString IconPath;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Achievement")
	bool bIsUnlocked;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Achievement")
	TArray<FString> RequiredFlags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Achievement")
	bool bIsHidden;

	FAchievement()
		: AchievementID(TEXT(""))
		, AchievementName(TEXT(""))
		, Description(TEXT(""))
		, IconPath(TEXT(""))
		, bIsUnlocked(false)
		, bIsHidden(false)
	{
	}
};

/**
 * JSON根结构体 - 用于JSON文件的整体解析
 */
USTRUCT(BlueprintType)
struct FStoryDataRoot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story")
	TArray<FStoryScene> Scenes;
};

// 委托声明 - 必须在所有结构体和 generated.h 之后
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSceneChanged, FString, SceneID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnNodeChanged, FStoryNode, Node);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFlagAdded, FString, Flag);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAffectionChanged, FString, CharacterID, int32, Amount);

// 辅助函数：枚举与字符串转换
namespace StoryDataHelper
{
	// 枚举转字符串
	inline FString PlayerTypeToString(EVideoPlayerType Type)
	{
		switch (Type)
		{
		case EVideoPlayerType::BinkVideo: return TEXT("BinkVideo");
		case EVideoPlayerType::VideoPlayer: 
		default: return TEXT("VideoPlayer");
		}
	}

	// 字符串转枚举
	inline EVideoPlayerType StringToPlayerType(const FString& Str)
	{
		if (Str == TEXT("BinkVideo")) return EVideoPlayerType::BinkVideo;
		return EVideoPlayerType::VideoPlayer;
	}
}
