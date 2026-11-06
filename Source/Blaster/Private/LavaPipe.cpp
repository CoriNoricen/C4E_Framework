// Fill out your copyright notice in the Description page of Project Settings.


#include "LavaPipe.h"

#include "Components/RectLightComponent.h"


// Sets default values
ALavaPipe::ALavaPipe()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetRelativeScale3D(FVector(2, 2, 2));
	StaticMesh->SetMobility(EComponentMobility::Static);
	StaticMesh->SetGenerateOverlapEvents(false);
	RootComponent = StaticMesh;
	
	RectLight = CreateDefaultSubobject<URectLightComponent>("RectLight");
	RectLight->SetupAttachment(RootComponent);
	RectLight->SetRelativeLocation(FVector(0.0f, 41.67f, 0.0f));
	RectLight->SetRelativeRotation(FRotator(0.0f, 90.0f, 90.0f));
	RectLight->Intensity = 2500;
	RectLight->SetIntensityUnits(ELightUnits::Unitless);
	RectLight->LightColor = FColor(255, 65, 6.5f);
	RectLight->SourceWidth = 120;
	RectLight->SourceHeight = 120;
}

