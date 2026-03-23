// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "InteractiveMovieData.h"
#include "InteractiveMovieSaveGame.generated.h"

/**
 * 互动影游存档类
 * 继承自 USaveGame，用于序列化游戏状态
 */
UCLASS()
class VG_API UInteractiveMovieSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UInteractiveMovieSaveGame();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save Game")
	FString SaveName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save Game")
	FGlobalGameState GameState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save Game")
	FDateTime SaveTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save Game")
	FString ScreenshotPath;
};
