// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChoiceButtonWidget.generated.h"

class UButton;
class UTextBlock;
class UGameWidgetBase;

/**
 * 选择按钮控件
 */
UCLASS()
class VG_API UChoiceButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	// 设置选择文本
	UFUNCTION(BlueprintCallable, Category = "Choice")
	void SetChoiceText(const FString& Text);

	// 设置选择索引
	UFUNCTION(BlueprintCallable, Category = "Choice")
	void SetChoiceIndex(int32 Index);

	// 设置父级 Widget（支持新的GameWidgetBase）
	UFUNCTION(BlueprintCallable, Category = "Choice")
	void SetOwnerWidget(class UGameWidgetBase* Owner);

protected:
	// 按钮控件（需在蓝图中命名为 ChoiceButton）
	UPROPERTY(meta = (BindWidget))
	UButton* ChoiceButton;

	// 文本控件（需在蓝图中命名为 ChoiceText）
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ChoiceText;

private:
	int32 ChoiceIndex = 0;
	TWeakObjectPtr<UGameWidgetBase> OwnerWidget;

	UFUNCTION()
	void OnButtonClicked();
};
