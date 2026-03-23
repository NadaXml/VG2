// Copyright Epic Games, Inc. All Rights Reserved.

#include "VGGameState.h"
#include "Net/UnrealNetwork.h"

AVGGameState::AVGGameState()
{
	CurrentSceneID = TEXT("");
	CurrentNodeID = TEXT("");
	CurrentChapter = 1;
}

void AVGGameState::AddFlag(const FString& Flag)
{
	if (!ActiveFlags.Contains(Flag))
	{
		ActiveFlags.Add(Flag);
		OnFlagAdded.Broadcast(Flag);
	}
}

void AVGGameState::RemoveFlag(const FString& Flag)
{
	if (ActiveFlags.Contains(Flag))
	{
		ActiveFlags.Remove(Flag);
	}
}

bool AVGGameState::HasFlag(const FString& Flag) const
{
	return ActiveFlags.Contains(Flag);
}

bool AVGGameState::HasAllFlags(const TArray<FString>& Flags) const
{
	for (const FString& Flag : Flags)
	{
		if (!ActiveFlags.Contains(Flag))
		{
			return false;
		}
	}
	return true;
}

void AVGGameState::AddAffection(const FString& CharacterID, int32 Amount)
{
	// 查找现有角色索引
	int32 Index = CharacterKeys.IndexOfByKey(CharacterID);
	int32 NewValue = 0;

	if (Index != INDEX_NONE)
	{
		// 角色已存在，更新值
		NewValue = CharacterValues[Index] + Amount;
		CharacterValues[Index] = NewValue;
	}
	else
	{
		// 新角色，添加到数组
		NewValue = Amount;
		CharacterKeys.Add(CharacterID);
		CharacterValues.Add(NewValue);
	}

	OnAffectionChanged.Broadcast(CharacterID, NewValue);
}

int32 AVGGameState::GetAffection(const FString& CharacterID) const
{
	int32 Index = CharacterKeys.IndexOfByKey(CharacterID);
	if (Index != INDEX_NONE)
	{
		return CharacterValues[Index];
	}
	return 0;
}

void AVGGameState::ResetGameState()
{
	CurrentSceneID = TEXT("");
	CurrentNodeID = TEXT("");
	CurrentChapter = 1;
	ActiveFlags.Empty();
	CharacterKeys.Empty();
	CharacterValues.Empty();
}

void AVGGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AVGGameState, CurrentSceneID);
	DOREPLIFETIME(AVGGameState, CurrentNodeID);
	DOREPLIFETIME(AVGGameState, CurrentChapter);
	DOREPLIFETIME(AVGGameState, ActiveFlags);
	DOREPLIFETIME(AVGGameState, CharacterKeys);
	DOREPLIFETIME(AVGGameState, CharacterValues);
}
