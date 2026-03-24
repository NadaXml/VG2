// Copyright Epic Games, Inc. All Rights Reserved.

#include "StoryDataManager.h"
#include "JsonObjectConverter.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "FileMediaSource.h"
#include "UObject/ConstructorHelpers.h"

UStoryDataManager::UStoryDataManager()
{
	CurrentNodeID = TEXT("");
}

void UStoryDataManager::Initialize()
{
	UE_LOG(LogTemp, Log, TEXT("StoryDataManager Initialized"));
	NodeIndex.Empty();
}

bool UStoryDataManager::LoadStoryData(const FString& FilePath)
{
	FString FileContent;
	if (!FFileHelper::LoadFileToString(FileContent, *FilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load story data from: %s"), *FilePath);
		return false;
	}

	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(FileContent);

	if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to parse JSON from: %s"), *FilePath);
		return false;
	}

	Scenes.Empty();
	NodeIndex.Empty();

	// 解析场景数组
	const TArray<TSharedPtr<FJsonValue>>* ScenesArrayPtr = nullptr;
	if (!JsonObject->TryGetArrayField(TEXT("Scenes"), ScenesArrayPtr))
	{
		UE_LOG(LogTemp, Error, TEXT("Missing 'Scenes' array in JSON"));
		return false;
	}

	for (const auto& SceneValue : *ScenesArrayPtr)
	{
		TSharedPtr<FJsonObject> SceneObj = SceneValue->AsObject();
		FStoryScene Scene;

		// 使用 JsonObjectConverter 自动解析基础字段
		FJsonObjectConverter::JsonObjectToUStruct(SceneObj.ToSharedRef(), FStoryScene::StaticStruct(), &Scene);

		// 手动处理节点中的特殊字段
		const TArray<TSharedPtr<FJsonValue>>* NodesArrayPtr = nullptr;
		if (SceneObj->TryGetArrayField(TEXT("Nodes"), NodesArrayPtr))
		{
			Scene.Nodes.Empty();
			for (const auto& NodeValue : *NodesArrayPtr)
			{
				TSharedPtr<FJsonObject> NodeObj = NodeValue->AsObject();
				FStoryNode Node;
				FJsonObjectConverter::JsonObjectToUStruct(NodeObj.ToSharedRef(), FStoryNode::StaticStruct(), &Node);

				// 处理视频数据中的枚举和 MediaSource
				const TSharedPtr<FJsonObject>* VideoDataObjPtr = nullptr;
				if (NodeObj->TryGetObjectField(TEXT("VideoData"), VideoDataObjPtr))
				{
					// 枚举字符串转换
					FString PlayerTypeStr;
					if ((*VideoDataObjPtr)->TryGetStringField(TEXT("PlayerType"), PlayerTypeStr))
					{
						Node.VideoData.PlayerType = StoryDataHelper::StringToPlayerType(PlayerTypeStr);
					}

					// 加载 MediaSource 资产
					FString MediaSourcePath;
					if ((*VideoDataObjPtr)->TryGetStringField(TEXT("MediaSourcePath"), MediaSourcePath) && !MediaSourcePath.IsEmpty())
					{
						Node.VideoData.MediaSource = LoadObject<UFileMediaSource>(nullptr, *MediaSourcePath);
						if (Node.VideoData.MediaSource)
						{
							UE_LOG(LogTemp, Log, TEXT("Loaded MediaSource: %s"), *MediaSourcePath);
						}
						else
						{
							UE_LOG(LogTemp, Warning, TEXT("Failed to load MediaSource: %s"), *MediaSourcePath);
						}
					}
				}

				// 处理 Interactions 数组中的枚举类型
				const TArray<TSharedPtr<FJsonValue>>* InteractionsArrayPtr = nullptr;
				if (NodeObj->TryGetArrayField(TEXT("Interactions"), InteractionsArrayPtr))
				{
					Node.Interactions.Empty();
					for (const auto& InteractionValue : *InteractionsArrayPtr)
					{
						TSharedPtr<FJsonObject> InteractionObj = InteractionValue->AsObject();
						FVideoInteraction Interaction;
						FJsonObjectConverter::JsonObjectToUStruct(InteractionObj.ToSharedRef(), FVideoInteraction::StaticStruct(), &Interaction);

						// 枚举字符串转换
						FString InteractionTypeStr;
						if (InteractionObj->TryGetStringField(TEXT("InteractionType"), InteractionTypeStr))
						{
							Interaction.InteractionType = StoryDataHelper::StringToInteractionType(InteractionTypeStr);
						}

						Node.Interactions.Add(Interaction);
					}
				}

				Scene.Nodes.Add(Node);
				NodeIndex.Add(Node.NodeID, Node);
			}
		}

		UE_LOG(LogTemp, Log, TEXT(" AddScneId %s"), *Scene.SceneID);
		
		Scenes.Add(Scene.SceneID, Scene);
	}

	UE_LOG(LogTemp, Log, TEXT("Loaded %d scenes with %d nodes"), Scenes.Num(), NodeIndex.Num());
	return true;
}

bool UStoryDataManager::SaveStoryData(const FString& FilePath)
{
	TSharedPtr<FJsonObject> RootObject = MakeShareable(new FJsonObject);
	TArray<TSharedPtr<FJsonValue>> ScenesArray;

	for (const auto& ScenePair : Scenes)
	{
		const FStoryScene& Scene = ScenePair.Value;
		TSharedPtr<FJsonObject> SceneObj = MakeShareable(new FJsonObject);

		// 使用 JsonObjectConverter 自动序列化基础字段
		FJsonObjectConverter::UStructToJsonObject(FStoryScene::StaticStruct(), &Scene, SceneObj.ToSharedRef(), 0, 0);

		// 手动处理节点中的特殊字段
		TArray<TSharedPtr<FJsonValue>> NodesArray;
		for (const FStoryNode& Node : Scene.Nodes)
		{
			TSharedPtr<FJsonObject> NodeObj = MakeShareable(new FJsonObject);
			FJsonObjectConverter::UStructToJsonObject(FStoryNode::StaticStruct(), &Node, NodeObj.ToSharedRef(), 0, 0);

			// 处理视频数据中的枚举和 MediaSource
			TSharedPtr<FJsonObject> VideoDataObj = MakeShareable(new FJsonObject);
			FJsonObjectConverter::UStructToJsonObject(FVideoData::StaticStruct(), &const_cast<FVideoData&>(Node.VideoData), VideoDataObj.ToSharedRef(), 0, 0);

			// 覆盖枚举字段为字符串
			VideoDataObj->SetStringField(TEXT("PlayerType"), StoryDataHelper::PlayerTypeToString(Node.VideoData.PlayerType));

			// 保存 MediaSource 资产路径
			if (Node.VideoData.MediaSource)
			{
				VideoDataObj->SetStringField(TEXT("MediaSourcePath"), Node.VideoData.MediaSource->GetPathName());
			}
			else
			{
				VideoDataObj->RemoveField(TEXT("MediaSourcePath"));
			}

			// 移除 UObject 指针字段（无法序列化）
			VideoDataObj->RemoveField(TEXT("MediaSource"));

			// 更新节点中的 VideoData
			NodeObj->SetObjectField(TEXT("VideoData"), VideoDataObj);

			// 处理 Interactions 数组中的枚举类型
			TArray<TSharedPtr<FJsonValue>> InteractionsArray;
			for (const FVideoInteraction& Interaction : Node.Interactions)
			{
				TSharedPtr<FJsonObject> InteractionObj = MakeShareable(new FJsonObject);
				FJsonObjectConverter::UStructToJsonObject(FVideoInteraction::StaticStruct(), &const_cast<FVideoInteraction&>(Interaction), InteractionObj.ToSharedRef(), 0, 0);

				// 覆盖枚举字段为字符串
				InteractionObj->SetStringField(TEXT("InteractionType"), StoryDataHelper::InteractionTypeToString(Interaction.InteractionType));

				InteractionsArray.Add(MakeShareable(new FJsonValueObject(InteractionObj)));
			}
			NodeObj->SetArrayField(TEXT("Interactions"), InteractionsArray);

			NodesArray.Add(MakeShareable(new FJsonValueObject(NodeObj)));
		}

		// 更新场景中的 Nodes 数组
		SceneObj->SetArrayField(TEXT("Nodes"), NodesArray);

		ScenesArray.Add(MakeShareable(new FJsonValueObject(SceneObj)));
	}

	RootObject->SetArrayField(TEXT("Scenes"), ScenesArray);

	// 格式化输出
	FString OutputString;
	TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&OutputString);
	FJsonSerializer::Serialize(RootObject.ToSharedRef(), Writer);

	if (!FFileHelper::SaveStringToFile(OutputString, *FilePath))
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save story data to: %s"), *FilePath);
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("Saved story data to: %s"), *FilePath);
	return true;
}

FStoryScene UStoryDataManager::GetScene(const FString& SceneID) const
{
	if (Scenes.Contains(SceneID))
	{
		return Scenes[SceneID];
	}
	UE_LOG(LogTemp, Warning, TEXT("Scene not found: %s"), *SceneID);
	return FStoryScene();
}

FStoryNode UStoryDataManager::GetNode(const FString& NodeID) const
{
	if (NodeIndex.Contains(NodeID))
	{
		return NodeIndex[NodeID];
	}
	UE_LOG(LogTemp, Warning, TEXT("Node not found: %s"), *NodeID);
	return FStoryNode();
}

FStoryNode UStoryDataManager::GetCurrentNode() const
{
	if (!CurrentNodeID.IsEmpty())
	{
		return GetNode(CurrentNodeID);
	}
	return FStoryNode();
}

void UStoryDataManager::AddScene(const FStoryScene& Scene)
{
	Scenes.Add(Scene.SceneID, Scene);
	for (const FStoryNode& Node : Scene.Nodes)
	{
		NodeIndex.Add(Node.NodeID, Node);
	}
}

bool UStoryDataManager::AddNodeToScene(const FString& SceneID, const FStoryNode& Node)
{
	if (Scenes.Contains(SceneID))
	{
		Scenes[SceneID].Nodes.Add(Node);
		NodeIndex.Add(Node.NodeID, Node);
		return true;
	}
	return false;
}

TArray<FStoryScene> UStoryDataManager::GetAllScenes() const
{
	TArray<FStoryScene> Result;
	Scenes.GenerateValueArray(Result);
	return Result;
}

bool UStoryDataManager::HasNode(const FString& NodeID) const
{
	return NodeIndex.Contains(NodeID);
}

bool UStoryDataManager::HasScene(const FString& SceneID) const
{
	return Scenes.Contains(SceneID);
}

void UStoryDataManager::SetCurrentNode(const FString& NodeID)
{
	CurrentNodeID = NodeID;
}

void UStoryDataManager::ClearAllData()
{
	Scenes.Empty();
	NodeIndex.Empty();
	CurrentNodeID = TEXT("");
}

FStoryNode UStoryDataManager::GetSceneStartNode(const FString& SceneID) const
{
	if (Scenes.Contains(SceneID))
	{
		const FString& StartNodeID = Scenes[SceneID].StartNodeID;
		return GetNode(StartNodeID);
	}
	return FStoryNode();
}
