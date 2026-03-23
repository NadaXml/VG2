// Copyright Epic Games, Inc. All Rights Reserved.

#include "UI/UIControllerBase.h"
#include "UI/GameWidgetBase.h"
#include "UI/UISystem.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/Actor.h"

UUIControllerBase::UUIControllerBase()
	: OwnerWidget(nullptr)
	, WidgetClass(nullptr)
	, ControllerName(NAME_None)
	, bInitialized(false)
{
}

UWorld* UUIControllerBase::GetWorld() const
{
	// 尝试从Outer链获取World
	if (UObject* Outer = GetOuter())
	{
		// 如果Outer是Actor，直接返回其World
		if (AActor* Actor = Cast<AActor>(Outer))
		{
			return Actor->GetWorld();
		}
		// 如果Outer是UObject，尝试调用其GetWorld
		if (UWorld* World = Outer->GetWorld())
		{
			return World;
		}
	}
	// 如果有Widget，从Widget获取World
	if (OwnerWidget)
	{
		return OwnerWidget->GetWorld();
	}
	return nullptr;
}

void UUIControllerBase::Initialize()
{
	if (bInitialized)
	{
		return;
	}

	bInitialized = true;
	OnInit();
}

void UUIControllerBase::Cleanup()
{
	if (!bInitialized)
	{
		return;
	}

	// 不要在这里销毁Widget，因为可能是Widget在销毁时调用Cleanup
	// 只解绑引用
	UnbindFromWidget();
	OnCleanup();
	bInitialized = false;
}

void UUIControllerBase::BindToWidget(UGameWidgetBase* InWidget)
{
	if (OwnerWidget == InWidget)
	{
		return;
	}

	// 先解绑旧的
	if (OwnerWidget)
	{
		UnbindFromWidget();
	}

	OwnerWidget = InWidget;
	OnWidgetBound();
}

void UUIControllerBase::UnbindFromWidget()
{
	if (!OwnerWidget)
	{
		return;
	}

	OnWidgetUnbound();
	OwnerWidget = nullptr;
}

UUISystem* UUIControllerBase::GetUISystem() const
{
	// 通过Widget获取UISystem
	if (OwnerWidget)
	{
		return OwnerWidget->GetUISystem();
	}
	return nullptr;
}

// ========== Widget管理实现 ==========

UGameWidgetBase* UUIControllerBase::CreateWidget(UObject* WorldContextObject, TSubclassOf<UGameWidgetBase> InWidgetClass)
{
	if (OwnerWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("UIControllerBase: Widget already exists, returning existing widget"));
		return OwnerWidget;
	}

	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UIControllerBase: Invalid world context"));
		return nullptr;
	}

	// 使用传入的类或默认类
	TSubclassOf<UGameWidgetBase> UseClass = InWidgetClass ? InWidgetClass : WidgetClass;
	if (!UseClass)
	{
		UE_LOG(LogTemp, Error, TEXT("UIControllerBase: No widget class specified"));
		return nullptr;
	}

	// 创建Widget
	OwnerWidget = ::CreateWidget<UGameWidgetBase>(World, UseClass);
	if (OwnerWidget)
	{
		// 禁用Widget自动创建Controller
		OwnerWidget->SetAutoCreateController(false);
		// 绑定Controller到Widget
		OwnerWidget->SetController(this);
		UE_LOG(LogTemp, Log, TEXT("UIControllerBase: Created widget %s"), *UseClass->GetName());
	}

	return OwnerWidget;
}

void UUIControllerBase::ShowWidget()
{
	if (OwnerWidget)
	{
		OwnerWidget->ShowWidget();
	}
}

void UUIControllerBase::HideWidget()
{
	if (OwnerWidget)
	{
		OwnerWidget->HideWidget();
	}
}

void UUIControllerBase::DestroyWidget()
{
	if (OwnerWidget)
	{
		// 先保存引用，再解绑
		UGameWidgetBase* WidgetToRemove = OwnerWidget;
		// 从视口移除
		if (WidgetToRemove->IsInViewport())
		{
			WidgetToRemove->RemoveFromParent();
		}
		
		UnbindFromWidget();
	}
}

void UUIControllerBase::AddWidgetToViewport(int32 ZOrder)
{
	if (OwnerWidget)
	{
		OwnerWidget->AddToViewport(ZOrder);
	}
}

void UUIControllerBase::RemoveWidgetFromViewport()
{
	if (OwnerWidget && OwnerWidget->IsInViewport())
	{
		OwnerWidget->RemoveFromParent();
	}
}

bool UUIControllerBase::IsWidgetInViewport() const
{
	if (OwnerWidget)
	{
		return OwnerWidget->IsInViewport();
	}
	return false;
}
