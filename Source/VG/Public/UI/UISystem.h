// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UISystem.generated.h"

class UUIControllerBase;
class UGameWidgetBase;

/**
 * UI系统管理器
 * 管理所有UI控制器，提供全局UI服务
 */
UCLASS(BlueprintType)
class VG_API UUISystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// USubsystem接口
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// 注册控制器
	UFUNCTION(BlueprintCallable, Category = "UI System")
	void RegisterController(FName ControllerName, UUIControllerBase* Controller);

	// 注销控制器
	UFUNCTION(BlueprintCallable, Category = "UI System")
	void UnregisterController(FName ControllerName);

	// 获取控制器
	UFUNCTION(BlueprintCallable, Category = "UI System")
	UUIControllerBase* GetController(FName ControllerName) const;

	// 获取控制器（模板版本）
	template<typename T>
	T* GetController(FName ControllerName) const
	{
		return Cast<T>(GetController(ControllerName));
	}

	// 创建并注册控制器
	UFUNCTION(BlueprintCallable, Category = "UI System", meta = (WorldContext = "WorldContextObject"))
	UUIControllerBase* CreateController(UObject* WorldContextObject, FName ControllerName, TSubclassOf<UUIControllerBase> ControllerClass);

	// 创建Widget并绑定控制器
	UFUNCTION(BlueprintCallable, Category = "UI System", meta = (WorldContext = "WorldContextObject"))
	UGameWidgetBase* CreateWidgetWithController(
		UObject* WorldContextObject,
		TSubclassOf<UGameWidgetBase> WidgetClass,
		TSubclassOf<UUIControllerBase> ControllerClass,
		FName ControllerName
	);

	// 获取所有控制器名称
	UFUNCTION(BlueprintCallable, Category = "UI System")
	TArray<FName> GetAllControllerNames() const;

	// 清理所有控制器
	UFUNCTION(BlueprintCallable, Category = "UI System")
	void ClearAllControllers();

private:
	// 控制器映射表
	UPROPERTY()
	TMap<FName, UUIControllerBase*> Controllers;
};
