// Copyright Epic Games, Inc. All Rights Reserved.

#include "GameStateManager.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

UGameStateManager::UGameStateManager()
{
	DefaultSaveSlotName = TEXT("DefaultSave");
}

void UGameStateManager::Initialize()
{
	ResetGameState();
	UE_LOG(LogTemp, Log, TEXT("GameStateManager Initialized"));
}

FGlobalGameState UGameStateManager::GetGlobalState() const
{
	return GameState;
}

void UGameStateManager::SetGlobalState(const FGlobalGameState& NewState)
{
	GameState = NewState;
}

void UGameStateManager::AddFlag(const FString& FlagName)
{
	if (!GameState.ActiveFlags.Contains(FlagName))
	{
		GameState.ActiveFlags.Add(FlagName);
		OnFlagChanged.Broadcast(FlagName);
		UE_LOG(LogTemp, Log, TEXT("Flag added: %s"), *FlagName);
	}
}

void UGameStateManager::RemoveFlag(const FString& FlagName)
{
	if (GameState.ActiveFlags.Contains(FlagName))
	{
		GameState.ActiveFlags.Remove(FlagName);
		OnFlagChanged.Broadcast(FlagName);
		UE_LOG(LogTemp, Log, TEXT("Flag removed: %s"), *FlagName);
	}
}

bool UGameStateManager::HasFlag(const FString& FlagName) const
{
	return GameState.ActiveFlags.Contains(FlagName);
}

bool UGameStateManager::HasAllFlags(const TArray<FString>& RequiredFlags) const
{
	for (const FString& Flag : RequiredFlags)
	{
		if (!GameState.ActiveFlags.Contains(Flag))
		{
			return false;
		}
	}
	return true;
}

void UGameStateManager::SetVariable(const FString& VariableName, int32 Value)
{
	GameState.Variables.Add(VariableName, Value);
	OnVariableChanged.Broadcast(VariableName);
}

int32 UGameStateManager::GetVariable(const FString& VariableName, int32 DefaultValue) const
{
	if (GameState.Variables.Contains(VariableName))
	{
		return GameState.Variables[VariableName];
	}
	return DefaultValue;
}

void UGameStateManager::IncrementVariable(const FString& VariableName, int32 Amount)
{
	int32 CurrentValue = GetVariable(VariableName, 0);
	SetVariable(VariableName, CurrentValue + Amount);
}

void UGameStateManager::UpdateCharacterState(const FString& CharacterID, const FCharacterState& State)
{
	GameState.CharacterStates.Add(CharacterID, State);
}

FCharacterState UGameStateManager::GetCharacterState(const FString& CharacterID) const
{
	if (GameState.CharacterStates.Contains(CharacterID))
	{
		return GameState.CharacterStates[CharacterID];
	}
	return FCharacterState();
}

void UGameStateManager::AddAffection(const FString& CharacterID, int32 Amount)
{
	if (!GameState.CharacterStates.Contains(CharacterID))
	{
		FCharacterState NewState;
		NewState.CharacterID = CharacterID;
		GameState.CharacterStates.Add(CharacterID, NewState);
	}

	GameState.CharacterStates[CharacterID].AffectionLevel += Amount;

	int32 NewValue = GameState.CharacterStates[CharacterID].AffectionLevel;
	OnAffectionChanged.Broadcast(CharacterID, NewValue);
	UE_LOG(LogTemp, Log, TEXT("Affection for %s changed to: %d"), *CharacterID, NewValue);
}

void UGameStateManager::SetAffection(const FString& CharacterID, int32 Amount)
{
	if (!GameState.CharacterStates.Contains(CharacterID))
	{
		FCharacterState NewState;
		NewState.CharacterID = CharacterID;
		GameState.CharacterStates.Add(CharacterID, NewState);
	}

	GameState.CharacterStates[CharacterID].AffectionLevel = Amount;

	int32 NewValue = GameState.CharacterStates[CharacterID].AffectionLevel;
	OnAffectionChanged.Broadcast(CharacterID, NewValue);
}

int32 UGameStateManager::GetAffection(const FString& CharacterID) const
{
	if (GameState.CharacterStates.Contains(CharacterID))
	{
		return GameState.CharacterStates[CharacterID].AffectionLevel;
	}
	return 0;
}

void UGameStateManager::SetCurrentScene(const FString& SceneID)
{
	GameState.CurrentSceneID = SceneID;
}

FString UGameStateManager::GetCurrentScene() const
{
	return GameState.CurrentSceneID;
}

void UGameStateManager::SetCurrentNode(const FString& NodeID)
{
	GameState.CurrentNodeID = NodeID;
}

FString UGameStateManager::GetCurrentNode() const
{
	return GameState.CurrentNodeID;
}

void UGameStateManager::SetChapter(int32 Chapter)
{
	GameState.CurrentChapter = Chapter;
	OnChapterChanged.Broadcast(Chapter);
}

int32 UGameStateManager::GetChapter() const
{
	return GameState.CurrentChapter;
}

void UGameStateManager::MarkSceneCompleted(const FString& SceneID)
{
	if (!GameState.CompletedScenes.Contains(SceneID))
	{
		GameState.CompletedScenes.Add(SceneID);
		UE_LOG(LogTemp, Log, TEXT("Scene completed: %s"), *SceneID);
	}
}

bool UGameStateManager::IsSceneCompleted(const FString& SceneID) const
{
	return GameState.CompletedScenes.Contains(SceneID);
}

void UGameStateManager::ResetGameState()
{
	GameState = FGlobalGameState();
	GameState.LastPlayTime = FDateTime::Now();
	UE_LOG(LogTemp, Log, TEXT("Game state reset"));
}

FString UGameStateManager::ExportToJSON() const
{
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);

	JsonObject->SetStringField(TEXT("CurrentSceneID"), GameState.CurrentSceneID);
	JsonObject->SetStringField(TEXT("CurrentNodeID"), GameState.CurrentNodeID);
	JsonObject->SetNumberField(TEXT("CurrentChapter"), GameState.CurrentChapter);
	JsonObject->SetNumberField(TEXT("TotalPlayTime"), GameState.TotalPlayTime);

	TArray<TSharedPtr<FJsonValue>> FlagsArray;
	for (const FString& Flag : GameState.ActiveFlags)
	{
		FlagsArray.Add(MakeShareable(new FJsonValueString(Flag)));
	}
	JsonObject->SetArrayField(TEXT("ActiveFlags"), FlagsArray);

	TArray<TSharedPtr<FJsonValue>> CompletedScenesArray;
	for (const FString& Scene : GameState.CompletedScenes)
	{
		CompletedScenesArray.Add(MakeShareable(new FJsonValueString(Scene)));
	}
	JsonObject->SetArrayField(TEXT("CompletedScenes"), CompletedScenesArray);

	TSharedPtr<FJsonObject> CharactersObj = MakeShareable(new FJsonObject);
	for (const auto& CharacterPair : GameState.CharacterStates)
	{
		const FString& CharacterID = CharacterPair.Key;
		const FCharacterState& State = CharacterPair.Value;

		TSharedPtr<FJsonObject> CharObj = MakeShareable(new FJsonObject);
		CharObj->SetStringField(TEXT("CharacterID"), State.CharacterID);
		CharObj->SetStringField(TEXT("CharacterName"), State.CharacterName);
		CharObj->SetNumberField(TEXT("AffectionLevel"), State.AffectionLevel);
		CharObj->SetBoolField(TEXT("bIsUnlocked"), State.bIsUnlocked);
		CharObj->SetBoolField(TEXT("bIsMet"), State.bIsMet);

		CharactersObj->SetObjectField(CharacterID, CharObj);
	}
	JsonObject->SetObjectField(TEXT("CharacterStates"), CharactersObj);

	TSharedPtr<FJsonObject> VariablesObj = MakeShareable(new FJsonObject);
	for (const auto& VarPair : GameState.Variables)
	{
		VariablesObj->SetNumberField(VarPair.Key, VarPair.Value);
	}
	JsonObject->SetObjectField(TEXT("Variables"), VariablesObj);

	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

	return OutputString;
}

bool UGameStateManager::ImportFromJSON(const FString& JSONString)
{
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JSONString);

	if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to parse game state JSON"));
		return false;
	}

	GameState.CurrentSceneID = JsonObject->GetStringField(TEXT("CurrentSceneID"));
	GameState.CurrentNodeID = JsonObject->GetStringField(TEXT("CurrentNodeID"));
	GameState.CurrentChapter = JsonObject->GetIntegerField(TEXT("CurrentChapter"));
	GameState.TotalPlayTime = JsonObject->GetNumberField(TEXT("TotalPlayTime"));

	GameState.ActiveFlags.Empty();
	const TArray<TSharedPtr<FJsonValue>>& FlagsArray = JsonObject->GetArrayField(TEXT("ActiveFlags"));
	for (const auto& FlagValue : FlagsArray)
	{
		GameState.ActiveFlags.Add(FlagValue->AsString());
	}

	GameState.CompletedScenes.Empty();
	const TArray<TSharedPtr<FJsonValue>>& CompletedArray = JsonObject->GetArrayField(TEXT("CompletedScenes"));
	for (const auto& SceneValue : CompletedArray)
	{
		GameState.CompletedScenes.Add(SceneValue->AsString());
	}

	GameState.CharacterStates.Empty();
	TSharedPtr<FJsonObject> CharactersObj = JsonObject->GetObjectField(TEXT("CharacterStates"));
	for (const auto& CharPair : CharactersObj->Values)
	{
		TSharedPtr<FJsonObject> CharObj = CharPair.Value->AsObject();
		FCharacterState State;

		State.CharacterID = CharObj->GetStringField(TEXT("CharacterID"));
		State.CharacterName = CharObj->GetStringField(TEXT("CharacterName"));
		State.AffectionLevel = CharObj->GetIntegerField(TEXT("AffectionLevel"));
		State.bIsUnlocked = CharObj->GetBoolField(TEXT("bIsUnlocked"));
		State.bIsMet = CharObj->GetBoolField(TEXT("bIsMet"));

		GameState.CharacterStates.Add(State.CharacterID, State);
	}

	GameState.Variables.Empty();
	TSharedPtr<FJsonObject> VariablesObj = JsonObject->GetObjectField(TEXT("Variables"));
	for (const auto& VarPair : VariablesObj->Values)
	{
		GameState.Variables.Add(VarPair.Key, VarPair.Value->AsNumber());
	}

	UE_LOG(LogTemp, Log, TEXT("Game state imported successfully"));
	return true;
}
