// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "UIControllerBase.generated.h"

class UGameWidgetBase;
class UUISystem;

/**
 * UI控制器基类
 * 处理业务逻辑，通过数据驱动控制Widget表现
 * 支持Controller主动创建和管理Widget
 */
UCLASS(Blueprintable, BlueprintType, Abstract)
class VG_API UUIControllerBase : public UObject
{
	GENERATED_BODY()

public:
	UUIControllerBase();

	// 重写GetWorld以支持从Outer链获取World
	virtual UWorld* GetWorld() const override;

	// 初始化控制器
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	virtual void Initialize();

	// 清理控制器
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	virtual void Cleanup();

	// 绑定到Widget
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void BindToWidget(UGameWidgetBase* InWidget);

	// 从Widget解绑
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void UnbindFromWidget();

	// 获取绑定的Widget
	UFUNCTION(BlueprintPure, Category = "UI Controller")
	UGameWidgetBase* GetOwnerWidget() const { return OwnerWidget; }

	// 获取UISystem
	UFUNCTION(BlueprintPure, Category = "UI Controller")
	UUISystem* GetUISystem() const;

	// 获取控制器名称
	UFUNCTION(BlueprintPure, Category = "UI Controller")
	FName GetControllerName() const { return ControllerName; }

	// 设置控制器名称
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void SetControllerName(FName InName) { ControllerName = InName; }

	// 是否已初始化
	UFUNCTION(BlueprintPure, Category = "UI Controller")
	bool IsInitialized() const { return bInitialized; }

	// ========== Widget管理接口 ==========

	// 创建并绑定Widget
	UFUNCTION(BlueprintCallable, Category = "UI Controller", meta = (WorldContext = "WorldContextObject"))
	virtual UGameWidgetBase* CreateWidget(UObject* WorldContextObject, TSubclassOf<UGameWidgetBase> InWidgetClass = nullptr);

	// 显示Widget
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void ShowWidget();

	// 隐藏Widget
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void HideWidget();

	// 销毁Widget
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void DestroyWidget();

	// 添加Widget到视口
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void AddWidgetToViewport(int32 ZOrder = 0);

	// 从视口移除Widget
	UFUNCTION(BlueprintCallable, Category = "UI Controller")
	void RemoveWidgetFromViewport();

	// Widget是否已创建
	UFUNCTION(BlueprintPure, Category = "UI Controller")
	bool HasWidget() const { return OwnerWidget != nullptr; }

	// Widget是否在视口中
	UFUNCTION(BlueprintPure, Category = "UI Controller")
	bool IsWidgetInViewport() const;

protected:
	// 绑定的Widget
	UPROPERTY(BlueprintReadOnly, Category = "UI Controller")
	UGameWidgetBase* OwnerWidget;

	// Widget类（子类可覆盖）
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI Controller")
	TSubclassOf<UGameWidgetBase> WidgetClass;

	// 控制器名称（用于标识）
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI Controller")
	FName ControllerName;

	// 是否已初始化
	UPROPERTY(BlueprintReadOnly, Category = "UI Controller")
	bool bInitialized;

	// 子类实现：Widget绑定后的回调
	UFUNCTION(BlueprintNativeEvent, Category = "UI Controller")
	void OnWidgetBound();
	virtual void OnWidgetBound_Implementation() {}

	// 子类实现：Widget解绑前的回调
	UFUNCTION(BlueprintNativeEvent, Category = "UI Controller")
	void OnWidgetUnbound();
	virtual void OnWidgetUnbound_Implementation() {}

	// 子类实现：初始化回调
	UFUNCTION(BlueprintNativeEvent, Category = "UI Controller")
	void OnInit();
	virtual void OnInit_Implementation() {}

	// 子类实现：清理回调
	UFUNCTION(BlueprintNativeEvent, Category = "UI Controller")
	void OnCleanup();
	virtual void OnCleanup_Implementation() {}
};
