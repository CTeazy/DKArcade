// Fill out your copyright notice in the Description page of Project Settings.


#include "DKGameMode.h"
#include "DKCharacter.h"
#include "DKPlayerController.h"


ADKGameMode::ADKGameMode()
{
	DefaultPawnClass = ADKCharacter::StaticClass();

	PlayerControllerClass = ADKPlayerController::StaticClass();
};
