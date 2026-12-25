// Fill out your copyright notice in the Description page of Project Settings.


#include "DKPlayerController.h"
#include "DKStageCamera.h"
#include "Kismet/GameplayStatics.h"

ADKPlayerController::ADKPlayerController()
{
	bAutoManageActiveCameraTarget = false;
}

void ADKPlayerController::BeginPlay()
{
	Super::BeginPlay();

	AActor* StageCamera = UGameplayStatics::GetActorOfClass(GetWorld(), ADKStageCamera::StaticClass());

	if (StageCamera)
	{
		SetViewTarget(StageCamera);

		UE_LOG(LogTemp, Log, TEXT("Stage camera assigned successfully."));

	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Stage camera not found."));
	}
}

