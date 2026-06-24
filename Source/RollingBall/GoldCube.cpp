// Fill out your copyright notice in the Description page of Project Settings.


#include "GoldCube.h"

// Sets default values
AGoldCube::AGoldCube()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	MyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MyMesh"));
	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));

	RootComponent = SceneComponent;
	MyMesh->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AGoldCube::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGoldCube::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	AddActorWorldRotation(MyRotator * DeltaTime);
}