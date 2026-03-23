// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/GameWidgetBase.h"
#include "UI/UIControllerBase.h"
#include "UI/UISystem.h"

UGameWidgetBase::UGameWidgetBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, Controller(nullptr)
	, UISystem(nullptr)
	, bAutoCreateController(true)
	, AutoControllerClass(nullptr)
{
}

void UGameWidgetBase::NativeConstruct()
{
	Super::NativeConstruct();

	// 自动创建控制器
	if (bAutoCreateController && AutoControllerClass && !Controller)
	{
		UUIControllerBase* NewController = NewObject<UUIControllerBase>(this, AutoControllerClass);
		if (NewController)
		{
			NewController->Initialize();
			SetController(NewController);
		}
	}

	OnWidgetConstructed();
}

void UGameWidgetBase::NativeDestruct()
{
	OnWidgetDestroyed();

	// 清理控制器
	if (Controller)
	{
		Controller->Cleanup();
		Controller = nullptr;
	}

	Super::NativeDestruct();
}

void UGameWidgetBase::SetController(UUIControllerBase* InController)
{
	if (Controller == InController)
	{
		return;
	}

	// 解绑旧控制器
	if (Controller)
	{
		Controller->UnbindFromWidget();
	}

	Controller = InController;

	// 绑定新控制器
	if (Controller)
	{
		Controller->BindToWidget(this);
	}
}

void UGameWidgetBase::SetUISystem(UUISystem* InUISystem)
{
	UISystem = InUISystem;
}

void UGameWidgetBase::ShowWidget()
{
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

void UGameWidgetBase::HideWidget()
{
	SetVisibility(ESlateVisibility::Hidden);
}