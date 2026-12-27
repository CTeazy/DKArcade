// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DKCharacter.generated.h"

class ADKLadder;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;


UCLASS()
class DKARCADE_API ADKCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ADKCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> PlayerMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ClimbAction;
	
	// Tracks the ladder currently available for climbing
	UPROPERTY()
	TObjectPtr<ADKLadder> AvailableLadder = nullptr;

	// Tracks whether the character is actively climbing
	UPROPERTY(Transient)
	bool bIsClimbing = false;
	
	//Tracks the platform temporarily ignored during climbing.
	UPROPERTY(Transient)
	TObjectPtr<AActor> IgnoredClimbPlatform = nullptr;

	void Move(const FInputActionValue& Value);
	void Climb(const FInputActionValue& Value);
	void StartClimbing();
	void StopClimbing();
	void StopClimbMovement();
	void IgnoreClimbPlatform();
	void RestoreClimbPlatform();
	bool HasClearedUpperPlatform() const;
	bool IsBelowClimbPlatform() const;
	bool CanStartAscending() const;

	UFUNCTION()
	void OnClimbMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity);

public:	
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void SetAvailableLadder(ADKLadder* Ladder);

	void ClearAvailableLadder(ADKLadder* Ladder);

};
