// Copyright Epic Games, Inc. All Rights Reserved.

#include "ChoiceButtonWidget.h"
#include "UI/GameWidgetBase.h"
#include "UI/Widgets/StoryGameWidget.h"
#include "UI/Controllers/StoryWidgetController.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

// 前向声明已在头文件中

void UChoiceButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (ChoiceButton)
	{
		ChoiceButton->OnClicked.AddDynamic(this, &UChoiceButtonWidget::OnButtonClicked);
	}
}

void UChoiceButtonWidget::SetChoiceText(const FString& Text)
{
	if (ChoiceText)
	{
		ChoiceText->SetText(FText::FromString(Text));
	}
}

void UChoiceButtonWidget::SetChoiceIndex(int32 Index)
{
	ChoiceIndex = Index;
}

void UChoiceButtonWidget::SetOwnerWidget(UGameWidgetBase* Owner)
{
	OwnerWidget = Owner;
}

void UChoiceButtonWidget::OnButtonClicked()
{
	if (OwnerWidget.IsValid())
	{
		if (UStoryGameWidget* StoryWidget = Cast<UStoryGameWidget>(OwnerWidget.Get()))
		{
			if (UStoryWidgetController* Controller = StoryWidget->GetStoryController())
			{
				Controller->MakeChoice(ChoiceIndex);
			}
		}
	}
	else 
	{
		UE_LOG(LogTemp, Error, TEXT("NoOwnerWidget"));
	}
}
