// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/Widgets/StoryGameWidget.h"
#include "UI/Controllers/StoryWidgetController.h"
#include "ChoiceButtonWidget.h"
#include "Components/VerticalBox.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/Button.h"
#include "MediaTexture.h"

UStoryGameWidget::UStoryGameWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, ChoiceContainer(nullptr)
	, DialogueText(nullptr)
	, SpeakerText(nullptr)
	, VideoImage(nullptr)
	, MediaPlayer(nullptr)
	, MediaTexture(nullptr)
{
	// 设置自动创建控制器
	bAutoCreateController = true;
	AutoControllerClass = UStoryWidgetController::StaticClass();
}

void UStoryGameWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UStoryGameWidget::RefreshUI_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("StoryGameWidget::RefreshUI_Implementation called"));
	
	UStoryWidgetController* StoryController = GetStoryController();
	if (!StoryController)
	{
		UE_LOG(LogTemp, Error, TEXT("StoryGameWidget: Controller is NULL!"));
		return;
	}

	FStoryUIData UIData = StoryController->GetCurrentUIData();
	
	UE_LOG(LogTemp, Warning, TEXT("StoryGameWidget: Speaker=%s, Dialogue=%s, Choices=%d"), 
		*UIData.SpeakerName, *UIData.DialogueText, UIData.Choices.Num());

	// 更新对话
	UpdateDialogue(UIData.SpeakerName, UIData.DialogueText);

	// 更新选择
	UpdateChoices(UIData.Choices);
}

void UStoryGameWidget::SetChoiceButtonClass(TSubclassOf<UUserWidget> InClass)
{
	ChoiceButtonClass = InClass;
}

void UStoryGameWidget::SetMediaPlayer(UMediaPlayer* InMediaPlayer)
{
	MediaPlayer = InMediaPlayer;
}

void UStoryGameWidget::SetMediaTexture(UMediaTexture* InTexture)
{
	MediaTexture = InTexture;
	if (VideoImage && MediaTexture)
	{
		// MediaTexture需要使用SetBrushFromMaterial或直接设置Brush
		FSlateBrush Brush;
		Brush.SetResourceObject(Cast<UObject>(MediaTexture));
		Brush.ImageSize = FVector2D(1920.0f, 1080.0f);
		VideoImage->SetBrush(Brush);
	}
}

UStoryWidgetController* UStoryGameWidget::GetStoryController() const
{
	return Cast<UStoryWidgetController>(Controller);
}

void UStoryGameWidget::UpdateDialogue(const FString& SpeakerName, const FString& DialogueTextStr)
{
	if (DialogueText)
	{
		DialogueText->SetText(FText::FromString(DialogueTextStr));
	}

	if (SpeakerText)
	{
		SpeakerText->SetText(FText::FromString(SpeakerName));
	}
}

void UStoryGameWidget::UpdateChoices(const TArray<FChoiceOption>& Choices)
{
	ClearChoices();

	if (!ChoiceContainer)
	{
		UE_LOG(LogTemp, Warning, TEXT("ChoiceContainer is not bound"));
		return;
	}

	if (!ChoiceButtonClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("ChoiceButtonClass is not set"));
		return;
	}

	for (int32 i = 0; i < Choices.Num(); i++)
	{
		UChoiceButtonWidget* ChoiceButton = CreateWidget<UChoiceButtonWidget>(this, ChoiceButtonClass);
		if (ChoiceButton)
		{
			ChoiceButton->SetChoiceText(Choices[i].ChoiceText);
			ChoiceButton->SetChoiceIndex(i);
			ChoiceButton->SetOwnerWidget(this);

			ChoiceContainer->AddChild(ChoiceButton);
			CreatedChoiceButtons.Add(ChoiceButton);
		}
	}
}

void UStoryGameWidget::ClearChoices()
{
	if (ChoiceContainer)
	{
		ChoiceContainer->ClearChildren();
	}
	CreatedChoiceButtons.Empty();
}
