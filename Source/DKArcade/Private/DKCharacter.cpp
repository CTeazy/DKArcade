// Fill out your copyright notice in the Description page of Project Settings.


#include "DKCharacter.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"

// Sets default values
ADKCharacter::ADKCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	GetCharacterMovement()->SetPlaneConstraintEnabled(true);
	GetCharacterMovement()->SetPlaneConstraintNormal(FVector(1.0f, 0.0f, 0.0f));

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

	APlayerController* PC = Cast<APlayerController>(GetController());

	if (PC)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());

		if (Subsystem && PlayerMappingContext)
		{
			Subsystem->AddMappingContext(PlayerMappingContext, 0);

			UE_LOG(LogTemp, Log, TEXT("Player mapping context added successfully."));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Input subsystem or mapping context missing."));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayerController unavailable during input setup."));
	}

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);

	if (!EnhancedInput)
	{
		UE_LOG(LogTemp, Warning, TEXT("Enhanced Input Component not found."));
		return;
	}

	if (MoveAction)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADKCharacter::Move);
	}

	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);

		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	}

	if (ClimbAction)
	{
		EnhancedInput->BindAction(ClimbAction, ETriggerEvent::Triggered, this, &ADKCharacter::Climb);
	}

	UE_LOG(LogTemp, Log, TEXT("Input binding setup completed."));

}

void ADKCharacter::Move(const FInputActionValue& Value)
{
	const float MovementValue = Value.Get<float>();

	AddMovementInput(FVector(0.0f, 1.0f, 0.0f), MovementValue);
}

void ADKCharacter::Climb(const FInputActionValue& Value)
{
	const float ClimbValue = Value.Get<float>();

	UE_LOG(LogTemp, Log, TEXT("Climb input: %.1f"), ClimbValue);
}

