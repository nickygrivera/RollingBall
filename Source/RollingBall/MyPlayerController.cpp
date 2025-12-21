// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPlayerController.h"

#include "Ball.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "GameFramework/GameModeBase.h"

void AMyPlayerController::OnLoseLife()
{
	if (CurrentLives > 1)
	{
		
		CurrentLives--;
		UpdateUILives(CurrentLives);
		
		UnPossess();
		GetWorld()->GetAuthGameMode()->RestartPlayer(this);//respawnea al jugador
	} else
	{
		GameOver();
	}
}

void AMyPlayerController::GameOver()
{
	
	bShowMouseCursor = true;


	auto MyWidget = CreateWidget(this, GameOverWidgetClass);
	MyWidget->AddToViewport();
}

void AMyPlayerController::UpdateScore()
{
	CurrentScore++;
	UpdateUIScore(CurrentScore);
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	auto Input = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	Input->AddMappingContext(MyMappingContext, 0);
}

void AMyPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ABall* BallPawn = Cast<ABall>(InPawn);
	BallPawn->SetBallController(this);
}