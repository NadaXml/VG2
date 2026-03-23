// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/UISystem.h"
#include "UI/UIControllerBase.h"
#include "UI/GameWidgetBase.h"

void UUISystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Controllers.Empty();
}

void UUISystem::Deinitialize()
{
	ClearAllControllers();
	Super::Deinitialize();
}

void UUISystem::RegisterController(FName ControllerName, UUIControllerBase* Controller)
{
	if (!Controller || ControllerName.IsNone())
	{
		return;
	}

	// 如果已存在，先注销旧的
	if (Controllers.Contains(ControllerName))
	{
		UnregisterController(ControllerName);
	}

	Controllers.Add(ControllerName, Controller);
	Controller->SetControllerName(ControllerName);
}

void UUISystem::UnregisterController(FName ControllerName)
{
	if (UUIControllerBase** FoundController = Controllers.Find(ControllerName))
	{
		if (*FoundController)
		{
			(*FoundController)->Cleanup();
		}
		Controllers.Remove(ControllerName);
	}
}

UUIControllerBase* UUISystem::GetController(FName ControllerName) const
{
	if (UUIControllerBase* const* FoundController = Controllers.Find(ControllerName))
	{
		return *FoundController;
	}
	return nullptr;
}

UUIControllerBase* UUISystem::CreateController(UObject* WorldContextObject, FName ControllerName, TSubclassOf<UUIControllerBase> ControllerClass)
{
	if (!ControllerClass || ControllerName.IsNone())
	{
		return nullptr;
	}

	UUIControllerBase* NewController = NewObject<UUIControllerBase>(this, ControllerClass);
	if (NewController)
	{
		NewController->Initialize();
		RegisterController(ControllerName, NewController);
	}

	return NewController;
}

UGameWidgetBase* UUISystem::CreateWidgetWithController(
	UObject* WorldContextObject,
	TSubclassOf<UGameWidgetBase> WidgetClass,
	TSubclassOf<UUIControllerBase> ControllerClass,
	FName ControllerName)
{
	if (!WidgetClass || !WorldContextObject)
	{
		return nullptr;
	}

	UWorld* World = WorldContextObject->GetWorld();
	if (!World)
	{
		return nullptr;
	}

	// 创建Widget
	UGameWidgetBase* NewWidget = CreateWidget<UGameWidgetBase>(World, WidgetClass);
	if (!NewWidget)
	{
		return nullptr;
	}

	// 设置UISystem引用
	NewWidget->SetUISystem(this);

	// 创建并绑定控制器
	if (ControllerClass && !ControllerName.IsNone())
	{
		UUIControllerBase* NewController = CreateController(WorldContextObject, ControllerName, ControllerClass);
		if (NewController)
		{
			NewWidget->SetController(NewController);
		}
	}

	return NewWidget;
}

TArray<FName> UUISystem::GetAllControllerNames() const
{
	TArray<FName> Names;
	Controllers.GenerateKeyArray(Names);
	return Names;
}

void UUISystem::ClearAllControllers()
{
	for (auto& Pair : Controllers)
	{
		if (Pair.Value)
		{
			Pair.Value->Cleanup();
		}
	}
	Controllers.Empty();
}
