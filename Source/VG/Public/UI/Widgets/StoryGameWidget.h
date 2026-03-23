// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UI/GameWidgetBase.h"
#include "InteractiveMovieData.h"
#include "StoryGameWidget.generated.h"

class UStoryWidgetController;
class UVerticalBox;
class UTextBlock;
class UImage;
class UMediaPlayer;
class UMediaTexture;

/**
 * Story游戏Widget
 * 只处理表现层逻辑，业务逻辑由StoryWidgetController处理
 */
UCLASS(Blueprintable, BlueprintType)
class VG_API UStoryGameWidget : public UGameWidgetBase
{
	GENERATED_BODY()

public:
	UStoryGameWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// UGameWidgetBase接口
	virtual void NativeConstruct() override;
	virtual void RefreshUI_Implementation() override;

	// 设置选择按钮模板类
	UFUNCTION(BlueprintCallable, Category = "Story Widget")
	void SetChoiceButtonClass(TSubclassOf<UUserWidget> InClass);

	// 设置视频播放器
	UFUNCTION(BlueprintCallable, Category = "Story Widget")
	void SetMediaPlayer(UMediaPlayer* InMediaPlayer);

	// 设置媒体纹理
	UFUNCTION(BlueprintCallable, Category = "Story Widget")
	void SetMediaTexture(UMediaTexture* InTexture);
	
	UFUNCTION(BlueprintCallable, Category = "Story Widget")
	UMediaPlayer* GetMediaPlayer() {return MediaPlayer;}
	

public:
	// 获取控制器（便捷方法）
	UStoryWidgetController* GetStoryController() const;

	// 更新对话显示
	void UpdateDialogue(const FString& SpeakerName, const FString& DialogueText);

	// 更新选择列表
	void UpdateChoices(const TArray<FChoiceOption>& Choices);

	// 清空选择列表
	void ClearChoices();

protected:
	// 选择容器（蓝图中绑定）
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* ChoiceContainer;

	// 对话文本（蓝图中绑定）
	UPROPERTY(meta = (BindWidget))
	UTextBlock* DialogueText;

	// 说话者名称（蓝图中可选绑定）
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* SpeakerText;

	// 视频显示控件（蓝图中可选绑定）
	UPROPERTY(meta = (BindWidgetOptional))
	UImage* VideoImage;

	// 选择按钮模板类
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Story Widget")
	TSubclassOf<UUserWidget> ChoiceButtonClass;

	// 视频播放器
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	UMediaPlayer* MediaPlayer;

	// 媒体纹理
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Video")
	UMediaTexture* MediaTexture;

private:
	// 创建的选择按钮缓存
	UPROPERTY()
	TArray<UUserWidget*> CreatedChoiceButtons;
};
