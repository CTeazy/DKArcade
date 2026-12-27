// Fill out your copyright notice in the Description page of Project Settings.


#include "DKLadder.h"
#include "DKCharacter.h"
#include "DKLadder.h"
#include "Components/CapsuleComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

// Sets default values
ADKLadder::ADKLadder()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));

	SetRootComponent(SceneRoot);

	LadderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LadderMesh"));

	LadderMesh->SetupAttachment(SceneRoot);


	ClimbVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("ClimbVolume"));

	ClimbVolume->SetupAttachment(SceneRoot);

	LadderMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ClimbVolume->SetBoxExtent(FVector(50.0f, 50.0f, 150.0f));

	ClimbVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	ClimbVolume->SetCollisionResponseToAllChannels(ECR_Ignore);

	ClimbVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	ClimbVolume->SetGenerateOverlapEvents(true);
}

// Called when the game starts or when spawned
void ADKLadder::BeginPlay()
{
	Super::BeginPlay();

	ClimbVolume->OnComponentBeginOverlap.AddDynamic(this, &ADKLadder::OnClimbVolumeBeginOverlap);

	ClimbVolume->OnComponentEndOverlap.AddDynamic(this, &ADKLadder::OnClimbVolumeEndOverlap);
	
}

void ADKLadder::OnClimbVolumeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ADKCharacter* Character = Cast<ADKCharacter>(OtherActor);

	if (Character && OtherComp == Character->GetCapsuleComponent())
	{
		UE_LOG(LogTemp, Log, TEXT("Character entered ladder: %s"), *GetName());

		Character->SetAvailableLadder(this);
	}
}

void ADKLadder::OnClimbVolumeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ADKCharacter* Character = Cast<ADKCharacter>(OtherActor);

	if (Character && OtherComp == Character->GetCapsuleComponent())
	{
		UE_LOG(LogTemp, Log, TEXT("Character exited ladder: %s"), *GetName());

		Character->ClearAvailableLadder(this);
	}
}

AActor* ADKLadder::GetUpperPlatform() const
{
	return UpperPlatform.Get();
}
