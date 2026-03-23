// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "InteractiveMovieData.h"
#include "UObject/NoExportTypes.h"
#include "GameStateManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFlagChanged, const FString&, FlagName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVariableChanged, const FString&, VariableName);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnChapterChanged, int32, NewChapter);

/**
 * 游戏状态管理器
 * 负责管理全局游戏状态、标志位、角色好感度等
 */
UCLASS(BlueprintType, Blueprintable)
class VG_API UGameStateManager : public UObject
{
	GENERATED_BODY()

public:
	UGameStateManager();

	// 初始化游戏状态
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void Initialize();

	// 获取全局状态
	UFUNCTION(BlueprintCallable, Category = "Game State")
	FGlobalGameState GetGlobalState() const;

	// 设置全局状态
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetGlobalState(const FGlobalGameState& NewState);

	// 添加标志位
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void AddFlag(const FString& FlagName);

	// 移除标志位
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void RemoveFlag(const FString& FlagName);

	// 检查标志位是否存在
	UFUNCTION(BlueprintCallable, Category = "Game State")
	bool HasFlag(const FString& FlagName) const;

	// 检查所有必需标志位
	UFUNCTION(BlueprintCallable, Category = "Game State")
	bool HasAllFlags(const TArray<FString>& RequiredFlags) const;

	// 设置变量值
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetVariable(const FString& VariableName, int32 Value);

	// 获取变量值
	UFUNCTION(BlueprintCallable, Category = "Game State")
	int32 GetVariable(const FString& VariableName, int32 DefaultValue = 0) const;

	// 增加变量值
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void IncrementVariable(const FString& VariableName, int32 Amount = 1);

	// 更新角色状态
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void UpdateCharacterState(const FString& CharacterID, const FCharacterState& State);

	// 获取角色状态
	UFUNCTION(BlueprintCallable, Category = "Game State")
	FCharacterState GetCharacterState(const FString& CharacterID) const;

	// 增加角色好感度
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void AddAffection(const FString& CharacterID, int32 Amount);

	// 设置角色好感度
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetAffection(const FString& CharacterID, int32 Amount);

	// 获取角色好感度
	UFUNCTION(BlueprintCallable, Category = "Game State")
	int32 GetAffection(const FString& CharacterID) const;

	// 设置当前场景
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetCurrentScene(const FString& SceneID);

	// 获取当前场景
	UFUNCTION(BlueprintCallable, Category = "Game State")
	FString GetCurrentScene() const;

	// 设置当前节点
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetCurrentNode(const FString& NodeID);

	// 获取当前节点
	UFUNCTION(BlueprintCallable, Category = "Game State")
	FString GetCurrentNode() const;

	// 设置章节
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetChapter(int32 Chapter);

	// 获取章节
	UFUNCTION(BlueprintCallable, Category = "Game State")
	int32 GetChapter() const;

	// 标记场景为已完成
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void MarkSceneCompleted(const FString& SceneID);

	// 检查场景是否已完成
	UFUNCTION(BlueprintCallable, Category = "Game State")
	bool IsSceneCompleted(const FString& SceneID) const;

	// 重置游戏状态
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void ResetGameState();

	// 导出为JSON
	UFUNCTION(BlueprintCallable, Category = "Game State")
	FString ExportToJSON() const;

	// 从JSON导入
	UFUNCTION(BlueprintCallable, Category = "Game State")
	bool ImportFromJSON(const FString& JSONString);

public:
	// 事件：标志位改变
	UPROPERTY(BlueprintAssignable, Category = "Game State Events")
	FOnFlagChanged OnFlagChanged;

	// 事件：变量改变
	UPROPERTY(BlueprintAssignable, Category = "Game State Events")
	FOnVariableChanged OnVariableChanged;

	// 事件：好感度改变
	UPROPERTY(BlueprintAssignable, Category = "Game State Events")
	FOnAffectionChanged OnAffectionChanged;

	// 事件：章节改变
	UPROPERTY(BlueprintAssignable, Category = "Game State Events")
	FOnChapterChanged OnChapterChanged;

protected:
	// 全局游戏状态
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game State")
	FGlobalGameState GameState;

	// 存档槽名称
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game State")
	FString DefaultSaveSlotName;
};
