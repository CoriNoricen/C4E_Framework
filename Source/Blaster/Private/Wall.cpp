// Fill out your copyright notice in the Description page of Project Settings.


#include "Wall.h"

#include "Components/BoxComponent.h"


// Sets default values
AWall::AWall()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
	BoxComponent->SetupAttachment(StaticMesh);
	BoxComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 80.0f));
	BoxComponent->SetBoxExtent(FVector(50.0f, 50.0f, 30.0f));
	BoxComponent->SetVisibility(false);
}

