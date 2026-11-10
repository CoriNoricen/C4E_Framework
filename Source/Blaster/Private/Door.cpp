// Fill out your copyright notice in the Description page of Project Settings.


#include "Door.h"

#include "EncounterManagerSubsystem.h"
#include "Components/RectLightComponent.h"
#include "Components/TimelineComponent.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ADoor::ADoor()
{
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>("DoorMesh");
	DoorMesh->SetWorldScale3D(FVector(0.85f, 2, 3));
	RootComponent = DoorMesh;
	
	DoorLightOne = CreateDefaultSubobject<URectLightComponent>("DoorLightOne");
	DoorLightOne->SetupAttachment(DoorMesh);
	DoorLightOne->SetRelativeLocation(FVector(55, 0, 0));
	DoorLightOne->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
	DoorLightOne->Intensity = 2000;
	DoorLightOne->SetIntensityUnits(ELightUnits::Unitless);
	DoorLightOne->SetLightColor(FColor(255, 200, 55));
	DoorLightOne->SetSourceWidth(150);
	DoorLightOne->SetSourceHeight(250);
	
	DoorLightTwo = CreateDefaultSubobject<URectLightComponent>("DoorLightTwo");
	DoorLightTwo->SetupAttachment(DoorMesh);
	DoorLightTwo->SetRelativeLocation(FVector(-55, 0, 0));
	DoorLightTwo->Intensity = 2000;
	DoorLightTwo->SetIntensityUnits(ELightUnits::Unitless);
	DoorLightTwo->SetLightColor(FColor(255, 200, 55));
	DoorLightTwo->SetSourceWidth(150);
	DoorLightTwo->SetSourceHeight(250);
	
	DoorTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("Door Timeline"));
}

// Called when the game starts or when spawned
void ADoor::BeginPlay()
{
	Super::BeginPlay();
	
	DoorClosedPosition = DoorMesh->GetRelativeLocation();
	//set up recoil
	if (DoorCurve)
	{
		OnDoorMoving.BindDynamic(this, &ADoor::DoorMovingTick);
		DoorTimeline->AddInterpFloat(DoorCurve, OnDoorMoving);
	}
	
	//add to encounter manager
	if (UWorld* World = GetWorld())
	{
		UEncounterManagerSubsystem* SubSystem = World->GetSubsystem<UEncounterManagerSubsystem>();
		SubSystem->AddLevelEncounterInteractor(EncounterID, this, bEncounterAtStart);
	}
}

void ADoor::DoorNumChange(bool bIsIncreasing)
{
	if (bIsIncreasing)
		CurrentNumButtons++;
	else
		CurrentNumButtons--;
	
	//clamp to help prevent errors
	CurrentNumButtons = UKismetMathLibrary::Clamp(CurrentNumButtons, 0, NumButtons);
		
	if (CurrentNumButtons == NumButtons && !bIsOpen)
		OpenDoor();
	else if (CurrentNumButtons == 0 && bIsOpen)
		CloseDoor();
}

void ADoor::OpenDoor_Implementation()
{
	DoorTimeline->PlayFromStart();
	bIsOpen = true;
}

void ADoor::CloseDoor_Implementation()
{
	DoorTimeline->Reverse();
	bIsOpen = false;
}

void ADoor::DoorMovingTick(float value)
{
	RootComponent->SetRelativeLocation(UKismetMathLibrary::VLerp(DoorClosedPosition, DoorClosedPosition + DoorOpenOffset, value));
}

void ADoor::IInteract_Implementation(APawn* InteractorPawn, bool bIsPressed)
{
	DoorNumChange(bIsPressed);
}

