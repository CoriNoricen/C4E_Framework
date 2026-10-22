// Fill out your copyright notice in the Description page of Project Settings.


#include "PoweredConsole.h"

#include "Components/RectLightComponent.h"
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
	
	//StaticMesh->OnComponentBeginOverlap.AddDynamic(this, &APoweredConsole::OnStaticMeshBeginOverlap);
}

void APoweredConsole::OnStaticMeshBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                                              UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//if (UGameplayStatics::IsA<AActor>(OtherActor));
}

void APoweredConsole::ConsolePowerOn_Implementation()
{
	
}

