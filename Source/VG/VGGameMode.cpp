// Fill out your copyright notice in the Description page of Project Settings.

#include "VGGameMode.h"
#include "VG/VGGameState.h"
#include "StoryManager.h"
#include "UI/Widgets/StoryGameWidget.h"
#include "UI/Controllers/StoryWidgetController.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "../Public/MainMenuWidget.h"

AVGGameMode::AVGGameMode()
{
	// 默认游戏状态类
	GameStateClass = AVGGameState::StaticClass();

	// 故事管理器稍后在 BeginPlay 中初始化
	StoryManager = nullptr;
	StoryWidgetController = nullptr;
}

void AVGGameMode::BeginPlay()
{
	Super::BeginPlay();

	// 查找或创建 StoryManager
	TArray<AActor*> FoundManagers;
	UGameplayStatics::GetAllActorsOfClass(this, AStoryManager::StaticClass(), FoundManagers);

	if (FoundManagers.Num() > 0)
	{
		StoryManager = Cast<AStoryManager>(FoundManagers[0]);
	}
	else
	{
		// 如果场景中没有 StoryManager，动态创建一个
		StoryManager = GetWorld()->SpawnActor<AStoryManager>();
	}

	UE_LOG(LogTemp, Log, TEXT("VGGameMode initialized with StoryManager"));
	
	// 显示主菜单
	ShowMainMenu();
}

void AVGGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 清理UI资源
	CleanupUIResources();

	Super::EndPlay(EndPlayReason);
}

void AVGGameMode::CleanupUIResources()
{
	// 清理主菜单
	if (MainMenuWidget)
	{
		if (MainMenuWidget->IsInViewport())
		{
			MainMenuWidget->RemoveFromParent();
		}
		MainMenuWidget = nullptr;
	}

	// 清理 StoryWidgetController
	if (StoryWidgetController)
	{
		StoryWidgetController->Cleanup();
		StoryWidgetController = nullptr;
	}
}

void AVGGameMode::StartGame(const FString& StartSceneID)
{
	UE_LOG(LogTemp, Log, TEXT("Starting game with scene: %s"), *StartSceneID);

	// 隐藏主菜单
	HideMainMenu();

	// 显示故事 UI
	ShowStoryWidget();

	// 重置游戏状态
	if (AVGGameState* VGState = GetVGGameState())
	{
		VGState->ResetGameState();
	}

	// 开始场景
	StartScene(StartSceneID);
}

void AVGGameMode::StartScene(const FString& SceneID)
{
	if (StoryManager)
	{
		StoryManager->StartScene(SceneID);

		// 更新游戏状态
		if (AVGGameState* VGState = GetVGGameState())
		{
			VGState->SetCurrentSceneID(SceneID);
		}
	}
}

void AVGGameMode::JumpToNode(const FString& NodeID)
{
	if (StoryManager)
	{
		StoryManager->JumpToNode(NodeID);
	}
}

void AVGGameMode::HandleChoice(int32 ChoiceIndex)
{
	if (StoryManager)
	{
		StoryManager->HandleChoice(ChoiceIndex);
	}
}

void AVGGameMode::ReturnToMainMenu()
{
	UGameplayStatics::OpenLevel(this, FName(TEXT("MainMenu")));
}

AVGGameState* AVGGameMode::GetVGGameState() const
{
	return Cast<AVGGameState>(GameState);
}

void AVGGameMode::ShowMainMenu()
{
	if (MainMenuWidgetClass && !MainMenuWidget)
	{
		MainMenuWidget = CreateWidget<UMainMenuWidget>(GetWorld(), MainMenuWidgetClass);
		if (MainMenuWidget)
		{
			MainMenuWidget->AddToViewport();
			UE_LOG(LogTemp, Log, TEXT("Main menu displayed"));
		}
	}
}

void AVGGameMode::HideMainMenu()
{
	if (MainMenuWidget)
	{
		// 检查是否在视口中再移除
		if (MainMenuWidget->IsInViewport())
		{
			MainMenuWidget->RemoveFromParent();
		}
		MainMenuWidget = nullptr;
		UE_LOG(LogTemp, Log, TEXT("Main menu hidden"));
	}
}

void AVGGameMode::ShowStoryWidget()
{
	// 确保Controller存在
	if (!StoryWidgetController)
	{
		if (StoryWidgetControllerClass)
		{
			StoryWidgetController = NewObject<UStoryWidgetController>(this, StoryWidgetControllerClass);
			if (StoryWidgetController)
			{
				StoryWidgetController->Initialize();
			}
		}
	}

	// 通过Controller创建和管理Widget
	if (StoryWidgetController)
	{
		if (!StoryWidgetController->HasWidget())
		{
			StoryWidgetController->CreateStoryWidget(this);
			StoryWidgetController->PrepareMediaPlayer();
		}
		StoryWidgetController->AddWidgetToViewport();
		StoryWidgetController->ShowWidget();
		UE_LOG(LogTemp, Log, TEXT("Story widget displayed via controller"));
	}
}

void AVGGameMode::HideStoryWidget()
{
	if (StoryWidgetController)
	{
		StoryWidgetController->HideWidget();
		StoryWidgetController->RemoveWidgetFromViewport();
		UE_LOG(LogTemp, Log, TEXT("Story widget hidden via controller"));
	}
}