// Fill out your copyright notice in the Description page of Project Settings.


#include "TankShot.h"

#include "Kismet/GameplayStatics.h"
#include "Misc/MapErrors.h"


// Sets default values
ATankShot::ATankShot()
{
	Sphere->SetSphereRadius(5.0f);
	
	StaticMesh->SetRelativeScale3D(FVector(5.0f, 5.0f, 5.0f));
	
	ProjectileMovement->InitialSpeed = 500.0f;
	ProjectileMovement->MaxSpeed = 500.0f;
	
	BaseHitScale = FVector(0.5f, 0.5f, 0.5f);
}

