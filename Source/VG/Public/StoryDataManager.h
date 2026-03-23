// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "InteractiveMovieData.h"
#include "UObject/NoExportTypes.h"
#include "StoryDataManager.generated.h"

// 前向声明
class UFileMediaSource;

/**
 * 故事数据管理器
 * 负责加载、存储和管理所有故事数据
 */
UCLASS(BlueprintType, Blueprintable)
class VG_API UStoryDataManager : public UObject
{
	GENERATED_BODY()

public:
	UStoryDataManager();

	// 初始化数据管理器
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	void Initialize();

	// 加载故事数据
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	bool LoadStoryData(const FString& FilePath);

	// 保存故事数据
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	bool SaveStoryData(const FString& FilePath);

	// 获取场景
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	FStoryScene GetScene(const FString& SceneID) const;

	// 获取节点
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	FStoryNode GetNode(const FString& NodeID) const;

	// 获取当前节点
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	FStoryNode GetCurrentNode() const;

	// 添加场景
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	void AddScene(const FStoryScene& Scene);

	// 添加节点到场景
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	bool AddNodeToScene(const FString& SceneID, const FStoryNode& Node);

	// 获取所有场景
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	TArray<FStoryScene> GetAllScenes() const;

	// 检查节点是否存在
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	bool HasNode(const FString& NodeID) const;

	// 检查场景是否存在
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	bool HasScene(const FString& SceneID) const;

	// 设置当前节点
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	void SetCurrentNode(const FString& NodeID);

	// 清空数据
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	void ClearAllData();

	// 获取场景起始节点
	UFUNCTION(BlueprintCallable, Category = "Story Data")
	FStoryNode GetSceneStartNode(const FString& SceneID) const;

protected:
	// 存储所有场景数据
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Story Data")
	TMap<FString, FStoryScene> Scenes;

	// 当前节点ID
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Story Data")
	FString CurrentNodeID;

	// 节点索引（用于快速查找）
	UPROPERTY()
	TMap<FString, FStoryNode> NodeIndex;
};
