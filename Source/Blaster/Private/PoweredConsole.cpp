// Fill out your copyright notice in the Description page of Project Settings.


#include "PoweredConsole.h"

#include "Interactable.h"
#include "LightningShot.h"
#include "ViewportInteractionTypes.h"
#include "Components/RectLightComponent.h"
#include "Dataflow/DataflowSelection.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
APoweredConsole::APoweredConsole()
{
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Console"));
	StaticMesh->SetupAttachment(RootComponent);
	
	RectLight = CreateDefaultSubobject<URectLightComponent>(TEXT("Rect Light"));
	RectLight->SetupAttachment(StaticMesh);
	RectLight->SetRelativeLocation(FVector(35.0f, 0.0f, 50.0f));
	RectLight->SetRelativeRotation(FRotator(-30.0f, 180.0f, 0.0f));
	RectLight->Intensity = 500.0f;
	RectLight->IntensityUnits = ELightUnits::Unitless;
	RectLight->SetLightColor(FLinearColor(1.0f, 0.0f, 0.0f));
	RectLight->SourceWidth = 130.0f;
	RectLight->SourceHeight = 50.0f;
	
}

void APoweredConsole::BeginPlay()
{
	Super::BeginPlay();
	
	StaticMesh->OnComponentBeginOverlap.AddDynamic(this, &APoweredConsole::OnStaticMeshBeginOverlap);
}

void APoweredConsole::OnStaticMeshBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->IsA<ALightningShot>() && !bIsPressed)
	{
		ConsolePowerOn();
		
		for (AActor* Actor : ActorArray)
		{
			IInteractable::Execute_IInteract(Actor, nullptr, bIsPressed);
		}
	}
}

void APoweredConsole::ConsolePowerOn_Implementation()
{
	StaticMesh->SetMaterial(0, ConsolePowerMaterial);
	RectLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.0f));
	bIsPressed = true;
}

