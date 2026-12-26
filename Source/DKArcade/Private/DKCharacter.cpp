// Fill out your copyright notice in the Description page of Project Settings.


#include "DKCharacter.h"
#include "DKLadder.h"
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

		EnhancedInput->BindAction(ClimbAction, ETriggerEvent::Completed, this, &ADKCharacter::StopClimbMovement);

		EnhancedInput->BindAction(ClimbAction, ETriggerEvent::Canceled, this, &ADKCharacter::StopClimbMovement);
	}

	UE_LOG(LogTemp, Log, TEXT("Input binding setup completed."));

}

void ADKCharacter::Move(const FInputActionValue& Value)
{
	if (bIsClimbing)
	{
		return;
	}

	const float MovementValue = Value.Get<float>();

	AddMovementInput(FVector(0.0f, 1.0f, 0.0f), MovementValue);
}

void ADKCharacter::Climb(const FInputActionValue& Value)
{
	const float ClimbValue = Value.Get<float>();

	UE_LOG(LogTemp, Warning, TEXT("Climb input: %.1f | Ladder valid: %s | IsClimbing: %s"), ClimbValue, IsValid(AvailableLadder.Get()) ? TEXT("YES") : TEXT("NO"), bIsClimbing ? TEXT("YES") : TEXT("NO"));

	if (!IsValid(AvailableLadder.Get()))
	{
		StopClimbing();
		return;
	}

	if (FMath::IsNearlyZero(ClimbValue))
	{
		StopClimbMovement();
		return;
	}

	if (!bIsClimbing)
	{
		StartClimbing();
	}

	if (bIsClimbing)
	{
		AddMovementInput(FVector::UpVector, ClimbValue);
	}
}

void ADKCharacter::SetAvailableLadder(ADKLadder* Ladder)
{
	if (IsValid(Ladder))
	{
		AvailableLadder = Ladder;

		UE_LOG(LogTemp, Log, TEXT("Available ladder registered: %s"), *GetNameSafe(AvailableLadder.Get()));
	}
}

void ADKCharacter::ClearAvailableLadder(ADKLadder* Ladder)
{
	if (AvailableLadder.Get() == Ladder)
	{
		AvailableLadder = nullptr;

		StopClimbing();

		UE_LOG(LogTemp, Log, TEXT("Available ladder cleared"));
	}
}

void ADKCharacter::StartClimbing()
{
	if (bIsClimbing || !IsValid(AvailableLadder.Get()))
	{
		return;
	}

	bIsClimbing = true;

	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	GetCharacterMovement()->MaxFlySpeed = 150.0f;

	UE_LOG(LogTemp, Log, TEXT("Climbing started."));
}

void ADKCharacter::StopClimbing()
{
	if (!bIsClimbing)
	{
		return;
	}

	bIsClimbing = false;

	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->SetMovementMode(MOVE_Falling);

	UE_LOG(LogTemp, Log, TEXT("Climbing ended."));
}

void ADKCharacter::StopClimbMovement()
{
	if (bIsClimbing)
	{
		GetCharacterMovement()->StopMovementImmediately();
	}
}
