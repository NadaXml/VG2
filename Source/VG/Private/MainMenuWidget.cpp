// Fill out your copyright notice in the Description page of Project Settings.

#include "MainMenuWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "../VGGameMode.h"

bool UMainMenuWidget::Initialize()
{
	if (!Super::Initialize())
	{
		return false;
	}

	// 绑定按钮点击事件
	if (StartButton)
	{
		StartButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnStartButtonClicked);
	}

	if (SettingsButton)
	{
		SettingsButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnSettingsButtonClicked);
	}

	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UMainMenuWidget::OnQuitButtonClicked);
	}

	return true;
}

void UMainMenuWidget::OnStartButtonClicked()
{
	UE_LOG(LogTemp, Log, TEXT("OnStartButtonClicked"));
	// 调用 GameMode 的 StartGame 方法开始游戏
	AGameModeBase* GameMode = UGameplayStatics::GetGameMode(this);
	if (AVGGameMode* VGGameMode = Cast<AVGGameMode>(GameMode))
	{
		VGGameMode->StartGame(*StartNodeId);
	}

	// 从视口中移除主菜单
	RemoveFromParent();
}

void UMainMenuWidget::OnSettingsButtonClicked()
{
	// TODO: 打开设置界面
	UE_LOG(LogTemp, Log, TEXT("Settings button clicked"));
}

void UMainMenuWidget::OnQuitButtonClicked()
{
	// 退出游戏
	UKismetSystemLibrary::QuitGame(this, nullptr, EQuitPreference::Quit, false);
}
