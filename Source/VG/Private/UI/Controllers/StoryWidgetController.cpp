// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Controllers/StoryWidgetController.h"
#include "UI/GameWidgetBase.h"
#include "UI/Widgets/StoryGameWidget.h"
#include "StoryManager.h"
#include "Kismet/GameplayStatics.h"

UStoryWidgetController::UStoryWidgetController()
	: StoryWidgetClass(nullptr)
	, StoryManager(nullptr)
{
}

UStoryGameWidget* UStoryWidgetController::CreateStoryWidget(UObject* WorldContextObject)
{
	// 使用父类CreateWidget方法，传入StoryWidgetClass
	return Cast<UStoryGameWidget>(CreateWidget(WorldContextObject, StoryWidgetClass));
}

UStoryGameWidget* UStoryWidgetController::GetStoryWidget() const
{
	return Cast<UStoryGameWidget>(OwnerWidget);
}

void UStoryWidgetController::Initialize()
{
	Super::Initialize();

	// 自动查找StoryManager
	if (StoryManager == nullptr)
	{
		if (UWorld* World = GetWorld())
		{
			UE_LOG(LogTemp, Log, TEXT("%p"), World);
			AStoryManager* storyManager = Cast<AStoryManager>(UGameplayStatics::GetActorOfClass(World, AStoryManager::StaticClass()));
			if (storyManager != nullptr)
			{
				UE_LOG(LogTemp, Log, TEXT(" BindStoryManager "));

				BindStoryManager(storyManager);
			}
		}
	}
}

void UStoryWidgetController::Cleanup()
{
	UnbindStoryManager();
	Super::Cleanup();
}

void UStoryWidgetController::BindStoryManager(AStoryManager* InStoryManager)
{
	if (StoryManager == InStoryManager)
	{
		return;
	}

	// 解绑旧的
	UnbindStoryManager();

	StoryManager = InStoryManager;

	// 绑定事件
	if (StoryManager)
	{
		StoryManager->OnNodeChanged.AddDynamic(this, &UStoryWidgetController::OnNodeChangedHandler);
		StoryManager->OnChoiceAvailable.AddDynamic(this, &UStoryWidgetController::OnChoiceAvailableHandler);
		StoryManager->OnSceneChanged.AddDynamic(this, &UStoryWidgetController::OnSceneChangedHandler);
		StoryManager->OnEndingReached.AddDynamic(this, &UStoryWidgetController::OnEndingReachedHandler);
	}
}

void UStoryWidgetController::UnbindStoryManager()
{
	if (StoryManager)
	{
		StoryManager->OnNodeChanged.RemoveDynamic(this, &UStoryWidgetController::OnNodeChangedHandler);
		StoryManager->OnChoiceAvailable.RemoveDynamic(this, &UStoryWidgetController::OnChoiceAvailableHandler);
		StoryManager->OnSceneChanged.RemoveDynamic(this, &UStoryWidgetController::OnSceneChangedHandler);
		StoryManager->OnEndingReached.RemoveDynamic(this, &UStoryWidgetController::OnEndingReachedHandler);
	}
	StoryManager = nullptr;
}

void UStoryWidgetController::PrepareMediaPlayer()
{
	if (OwnerWidget != nullptr)
	{
		UStoryGameWidget* storyGameWidget = Cast<UStoryGameWidget>(OwnerWidget);
		StoryManager->SetMediaPlayer(storyGameWidget->GetMediaPlayer());
	}
}

void UStoryWidgetController::MakeChoice(int32 ChoiceIndex)
{
	if (StoryManager)
	{
		StoryManager->HandleChoice(ChoiceIndex);
	}
}

void UStoryWidgetController::AdvanceToNextNode()
{
	if (StoryManager)
	{
		StoryManager->AdvanceToNextNode();
	}
}

void UStoryWidgetController::OnWidgetBound_Implementation()
{
	Super::OnWidgetBound_Implementation();

	// Widget绑定后，如果有数据则刷新
	if (CurrentUIData.DialogueText.Len() > 0)
	{
		NotifyUIDataChanged();
	}
}

void UStoryWidgetController::OnWidgetUnbound_Implementation()
{
	Super::OnWidgetUnbound_Implementation();
}

void UStoryWidgetController::UpdateUIData(const FStoryNode& Node)
{
	CurrentUIData.SpeakerName = Node.Dialogue.SpeakerName;
	CurrentUIData.DialogueText = Node.Dialogue.DialogueText;
	CurrentUIData.DisplayDuration = Node.Dialogue.DisplayDuration;
	CurrentUIData.bHasVideo = Node.bHasVideo;
	CurrentUIData.VideoData = Node.VideoData;
	CurrentUIData.bIsEnding = Node.bIsEndingNode;

	NotifyUIDataChanged();
}

void UStoryWidgetController::NotifyUIDataChanged()
{
	UE_LOG(LogTemp, Warning, TEXT("StoryWidgetController::NotifyUIDataChanged - OwnerWidget: %s"), 
		OwnerWidget ? *OwnerWidget->GetName() : TEXT("NULL"));
	
	// 广播事件
	OnUIDataChanged.Broadcast(CurrentUIData);

	// 直接调用Widget刷新
	if (OwnerWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("StoryWidgetController: Calling RefreshUI()"));
		OwnerWidget->RefreshUI();
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("StoryWidgetController: OwnerWidget is null, cannot refresh UI"));
	}
}

void UStoryWidgetController::OnNodeChangedHandler(FStoryNode Node)
{
	UpdateUIData(Node);
}

void UStoryWidgetController::OnChoiceAvailableHandler()
{
	if (StoryManager)
	{
		CurrentUIData.Choices = StoryManager->GetAvailableChoices();
		OnChoicesChanged.Broadcast(CurrentUIData.Choices);
		
		// 通知Widget更新选择列表
		if (OwnerWidget)
		{
			OwnerWidget->RefreshUI();
		}
	}
}

void UStoryWidgetController::OnSceneChangedHandler(FString SceneID)
{
	UE_LOG(LogTemp, Log, TEXT("StoryWidgetController: Scene changed to %s"), *SceneID);
}

void UStoryWidgetController::OnEndingReachedHandler()
{
	CurrentUIData.bIsEnding = true;
	CurrentUIData.Choices.Empty();
	NotifyUIDataChanged();
}
