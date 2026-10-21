// Fill out your copyright notice in the Description page of Project Settings.


#include "Barrel.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ABarrel::ABarrel()
{
 	Collider = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = Collider;
	Collider->SetBoxExtent(FVector(30.0f, 30.0f, 50.0f));
	Collider->SetSimulatePhysics(true);
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(Collider);
	StaticMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -50.0f));
}

