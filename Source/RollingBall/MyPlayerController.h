
// Fill out your copyright notice in the Description page of Project Settings.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h" // SIEMPRE el último include del .h

class UInputMappingContext;
class UUserWidget;

UCLASS()
class ROLLINGBALL_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	void OnLoseLife();
	void UpdateScore();

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateUILives(int32 NewLives);

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateUIScore(int32 NewScore);

	UFUNCTION(BlueprintCallable, Category="Data")
	int32 GetCurrentScore() const { return CurrentScore; }

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

private:
	UPROPERTY(EditAnywhere, Category="Inputs")
	UInputMappingContext* MyMappingContext = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Data", meta=(AllowPrivateAccess="true"))
	int32 CurrentLives = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Data", meta=(AllowPrivateAccess="true"))
	int32 CurrentScore = 0;

	UPROPERTY(EditAnywhere, Category="Widget")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

	UPROPERTY(EditAnywhere, Category="Widget")
	TSubclassOf<UUserWidget> WinWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category="Data")
	int32 ScoreToWin = 5;

	void GameOver();
	void WinGame();
};
