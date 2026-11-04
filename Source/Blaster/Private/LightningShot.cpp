// Fill out your copyright notice in the Description page of Project Settings.


#include "LightningShot.h"

#include "NiagaraComponent.h"


// Sets default values
ALightningShot::ALightningShot()
{
	InitialLifeSpan = 5.0f;
	
	NiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>("NiagaraComponent");
	NiagaraComponent->SetupAttachment(StaticMesh);
	NiagaraComponent->SetRelativeScale3D(FVector(0.125f, 0.125f, 0.125f));
	
	Sphere->SetSphereRadius(5.0f);
	
	StaticMesh->SetRelativeScale3D(FVector(5.0f, 5.0f, 5.0f));
	
	ProjectileMovement->InitialSpeed = 750.0f;
	ProjectileMovement->MaxSpeed = 750.0f;	
	
	BaseDamage = 100.0f;
	BaseHitScale = FVector(3, 3, 3);
}
