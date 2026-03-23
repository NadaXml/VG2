// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameWidgetBase.generated.h"

class UUIControllerBase;
class UUISystem;

/**
 * 游戏Widget基类
 * 只处理表现层逻辑，业务逻辑由Controller处理
 */
UCLASS(Blueprintable, BlueprintType, Abstract)
class VG_API UGameWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UGameWidgetBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// UUserWidget接口
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	// 设置控制器
	UFUNCTION(BlueprintCallable, Category = "Game Widget")
	void SetController(UUIControllerBase* InController);

	// 获取控制器
	UFUNCTION(BlueprintPure, Category = "Game Widget")
	UUIControllerBase* GetController() const { return Controller; }

	// 获取控制器（模板版本）
	template<typename T>
	T* GetController() const
	{
		return Cast<T>(Controller);
	}

	// 设置UISystem引用
	UFUNCTION(BlueprintCallable, Category = "Game Widget")
	void SetUISystem(UUISystem* InUISystem);

	// 获取UISystem
	UFUNCTION(BlueprintPure, Category = "Game Widget")
	UUISystem* GetUISystem() const { return UISystem; }

	// 显示Widget
	UFUNCTION(BlueprintCallable, Category = "Game Widget")
	virtual void ShowWidget();

	// 隐藏Widget
	UFUNCTION(BlueprintCallable, Category = "Game Widget")
	virtual void HideWidget();

	// 刷新UI表现（由Controller调用）
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Game Widget")
	void RefreshUI();
	virtual void RefreshUI_Implementation() {}

	// 设置是否自动创建控制器
	UFUNCTION(BlueprintCallable, Category = "Game Widget")
	void SetAutoCreateController(bool bAuto) { bAutoCreateController = bAuto; }

protected:
	// 控制器实例
	UPROPERTY(BlueprintReadOnly, Category = "Game Widget")
	UUIControllerBase* Controller;

	// UISystem引用
	UPROPERTY(BlueprintReadOnly, Category = "Game Widget")
	UUISystem* UISystem;

	// 是否自动创建控制器
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Game Widget")
	bool bAutoCreateController;

	// 自动创建的控制器类
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Game Widget", meta = (EditCondition = "bAutoCreateController"))
	TSubclassOf<UUIControllerBase> AutoControllerClass;

	// 子类实现：Widget构造后的回调
	UFUNCTION(BlueprintNativeEvent, Category = "Game Widget")
	void OnWidgetConstructed();
	virtual void OnWidgetConstructed_Implementation() {}

	// 子类实现：Widget销毁前的回调
	UFUNCTION(BlueprintNativeEvent, Category = "Game Widget")
	void OnWidgetDestroyed();
	virtual void OnWidgetDestroyed_Implementation() {}
};
