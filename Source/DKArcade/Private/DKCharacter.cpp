// Fill out your copyright notice in the Description page of Project Settings.


#include "DKCharacter.h"
#include "GameFramework/Controller.h"

// Sets default values
ADKCharacter::ADKCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ADKCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called when a controller possesses this character
void ADKCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	UE_LOG(LogTemp, Log, TEXT("DKCharacter possessed by: %s"), *GetNameSafe(NewController));
}

// Called to bind functionality to input
void ADKCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

