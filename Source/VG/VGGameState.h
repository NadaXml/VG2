// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "InteractiveMovieData.h"
#include "VGGameState.generated.h"

UCLASS()
class VG_API AVGGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AVGGameState();

	// 获取当前场景ID
	UFUNCTION(BlueprintCallable, Category = "Story State")
	FString GetCurrentSceneID() const { return CurrentSceneID; }

	// 设置当前场景ID
	UFUNCTION(BlueprintCallable, Category = "Story State")
	void SetCurrentSceneID(const FString& SceneID) { CurrentSceneID = SceneID; }

	// 获取当前节点ID
	UFUNCTION(BlueprintCallable, Category = "Story State")
	FString GetCurrentNodeID() const { return CurrentNodeID; }

	// 设置当前节点ID
	UFUNCTION(BlueprintCallable, Category = "Story State")
	void SetCurrentNodeID(const FString& NodeID) { CurrentNodeID = NodeID; }

	// 获取当前章节
	UFUNCTION(BlueprintCallable, Category = "Story State")
	int32 GetCurrentChapter() const { return CurrentChapter; }

	// 设置当前章节
	UFUNCTION(BlueprintCallable, Category = "Story State")
	void SetCurrentChapter(int32 Chapter) { CurrentChapter = Chapter; }

	// 添加标志位
	UFUNCTION(BlueprintCallable, Category = "Story State")
	void AddFlag(const FString& Flag);

	// 移除标志位
	UFUNCTION(BlueprintCallable, Category = "Story State")
	void RemoveFlag(const FString& Flag);

	// 检查标志位是否存在
	UFUNCTION(BlueprintCallable, Category = "Story State")
	bool HasFlag(const FString& Flag) const;

	// 检查是否拥有所有标志位
	UFUNCTION(BlueprintCallable, Category = "Story State")
	bool HasAllFlags(const TArray<FString>& Flags) const;

	// 添加好感度
	UFUNCTION(BlueprintCallable, Category = "Story State")
	void AddAffection(const FString& CharacterID, int32 Amount);

	// 获取角色好感度
	UFUNCTION(BlueprintCallable, Category = "Story State")
	int32 GetAffection(const FString& CharacterID) const;

	// 重置游戏状态
	UFUNCTION(BlueprintCallable, Category = "Story State")
	void ResetGameState();

protected:
	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Story State")
	FString CurrentSceneID;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Story State")
	FString CurrentNodeID;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Story State")
	int32 CurrentChapter;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Story State")
	TArray<FString> ActiveFlags;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Story State")
	TArray<FString> CharacterKeys;

	UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Story State")
	TArray<int32> CharacterValues;

public:
	// 事件：场景改变
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnSceneChanged OnSceneChanged;

	// 事件：节点改变
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnNodeChanged OnNodeChanged;

	// 事件：标志位添加
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnFlagAdded OnFlagAdded;

	// 事件：好感度改变
	UPROPERTY(BlueprintAssignable, Category = "Story Events")
	FOnAffectionChanged OnAffectionChanged;
};
