// Fill out your copyright notice in the Description page of Project Settings.


#include "Lamp.h"

#include "Components/PointLightComponent.h"


// Sets default values
ALamp::ALamp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetupAttachment(RootComponent);
	StaticMesh->SetRelativeScale3D(FVector(1.5f, 1.5f, 1.5f));
	
	PointLight = CreateDefaultSubobject<UPointLightComponent>("PointLight");
	PointLight->SetupAttachment(StaticMesh);
	PointLight->SetRelativeLocation(FVector(0.0f, 0.0f, 70.0f));
	PointLight->Intensity = 10000;
	PointLight->SetIntensityUnits(ELightUnits::Unitless);
	PointLight->LightColor = FColor(255, 210, 60);
}

