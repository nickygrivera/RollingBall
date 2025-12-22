// Fill out your copyright notice in the Description page of Project Settings.

#include "ExitTrigger.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "MyPlayerController.h"

AExitTrigger::AExitTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Root);

	Trigger->SetCollisionProfileName(TEXT("Trigger"));
	Trigger->SetGenerateOverlapEvents(true);
}

void AExitTrigger::BeginPlay()
{
	Super::BeginPlay();
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AExitTrigger::OnTriggerBegin);
}

void AExitTrigger::OnTriggerBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
								  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
								  bool bFromSweep, const FHitResult& SweepResult)
{
	if (bWon || !OtherActor) return;

	// Solo el jugador (tag)
	if (!OtherActor->ActorHasTag(PlayerTag)) return;

	AMyPlayerController* PC = Cast<AMyPlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	if (!PC) return;

	const int32 Score = PC->GetCurrentScore();

	if (Score >= RequiredScore)
	{
		Win();
	}
	else if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1, 2.f, FColor::Yellow,
			FString::Printf(TEXT("Te faltan runas: %d/%d"), Score, RequiredScore)
		);
	}
}

void AExitTrigger::Win()
{
	bWon = true;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 4.f, FColor::Green, TEXT("¡HAS ESCAPADO DEL CASTILLO!"));
	}

	UGameplayStatics::SetGamePaused(GetWorld(), true);
}
