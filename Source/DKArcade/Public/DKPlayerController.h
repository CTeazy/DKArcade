// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DKPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class DKARCADE_API ADKPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ADKPlayerController();

protected:
	virtual void BeginPlay() override;
	
};
