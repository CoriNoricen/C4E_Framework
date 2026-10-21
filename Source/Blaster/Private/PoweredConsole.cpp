// Fill out your copyright notice in the Description page of Project Settings.


#include "PoweredConsole.h"

#include "Components/RectLightComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
APoweredConsole::APoweredConsole()
{
	StaticMesh->OnComponentBeginOverlap.AddDynamic(this, &APoweredConsole::OnStaticMeshBeginOverlap);
	
	RectLight->SetActorRelativeLocation(FVector(35.0f, 0.0f, 50.0f));
	RectLight->SetActorRotation(FRotator(-30.0f, 180.0f, 0.0f));
	RectLight->RectLightComponent->Intensity = 500.0f;
	RectLight->RectLightComponent->IntensityUnits = ELightUnits::Unitless;
	RectLight->SetLightColor(FLinearColor(1.0f, 0.0f, 0.0f));
	RectLight->RectLightComponent->SourceWidth = 130.0f;
	RectLight->RectLightComponent->SourceHeight = 50.0f;
	
}

void APoweredConsole::OnStaticMeshBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (UGameplayStatics::IsA<AActor>(OtherActor));
}

void APoweredConsole::ConsolePowerOn_Implementation()
{
	
}

