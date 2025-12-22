
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExitTrigger.generated.h"

class UBoxComponent;

UCLASS()
class ROLLINGBALL_API AExitTrigger : public AActor
{
	GENERATED_BODY()

public:
	AExitTrigger();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* Trigger;

	UPROPERTY(EditAnywhere, Category="Exit")
	int32 RequiredScore = 4;

	UPROPERTY(EditAnywhere, Category="Exit")
	FName PlayerTag = "Player";

private:
	bool bWon = false;

	UFUNCTION()
	void OnTriggerBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);

	void Win();
};
