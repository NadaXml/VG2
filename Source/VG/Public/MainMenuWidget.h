// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenuWidget.generated.h"

class UButton;
class UTextBlock;

/**
 * 主菜单界面 Widget
 */
UCLASS(Blueprintable)
class VG_API UMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual bool Initialize() override;

protected:
	// 开始游戏按钮
	UPROPERTY(meta = (BindWidget))
	UButton* StartButton;

	// 设置按钮
	UPROPERTY(meta = (BindWidget))
	UButton* SettingsButton;

	// 退出游戏按钮
	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton;

	// 标题文本
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TitleText;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	FString StartNodeId;

	// 按钮点击事件处理函数
	UFUNCTION(BlueprintCallable, Category = "MainMenu")
	void OnStartButtonClicked();

	UFUNCTION(BlueprintCallable, Category = "MainMenu")
	void OnSettingsButtonClicked();

	UFUNCTION(BlueprintCallable, Category = "MainMenu")
	void OnQuitButtonClicked();
};
