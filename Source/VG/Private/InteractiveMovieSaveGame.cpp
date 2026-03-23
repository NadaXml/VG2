// Copyright Epic Games, Inc. All Rights Reserved.

#include "InteractiveMovieSaveGame.h"

UInteractiveMovieSaveGame::UInteractiveMovieSaveGame()
{
	SaveName = TEXT("");
	SaveTime = FDateTime::Now();
	ScreenshotPath = TEXT("");
}
