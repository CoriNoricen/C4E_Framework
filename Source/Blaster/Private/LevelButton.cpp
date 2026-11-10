// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelButton.h"

#include "Interactable.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"


// Sets default values
ALevelButton::ALevelButton()
{
	CylinderMesh = CreateDefaultSubobject<UStaticMeshComponent>("CylinderMesh");
	CylinderMesh->SetupAttachment(RootComponent);
	CylinderMesh->SetRelativeScale3D(FVector(2, 2, 0.2f));
	
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	Sphere->SetupAttachment(CylinderMesh);
	Sphere->SetRelativeScale3D(FVector(1.5f, 1.5f, 15));
	
	PointLight = CreateDefaultSubobject<UPointLightComponent>("PointLight");
	PointLight->SetupAttachment(CylinderMesh);
	PointLight->SetRelativeLocation(FVector(0, 0, 10));
	PointLight->Intensity = 500;
	PointLight->SetIntensityUnits(ELightUnits::Unitless);
	PointLight->SetLightColor(FColor(255, 0, 0));
	
	Sphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &ALevelButton::OnBeginOverlap);
	Sphere->OnComponentEndOverlap.AddUniqueDynamic(this, &ALevelButton::OnEndOverlap);
}

void ALevelButton::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bIsPressed)
		return;
	
	ButtonPressed();
	
	for (AActor* Actor : LinkedActors)
	{
		IInteractable::Execute_IInteract(Actor, nullptr, bIsPressed);
	}
}

void ALevelButton::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	TArray<AActor*> OverlappedActors;
	Sphere->GetOverlappingActors(OverlappedActors);
	if (OverlappedActors.Num() != 0)
		return;
	
	ButtonReset();
	
	for (AActor* Actor : LinkedActors)
	{
		IInteractable::Execute_IInteract(Actor, nullptr, bIsPressed);
	}
}

void ALevelButton::ButtonPressed()
{
	CylinderMesh->SetMaterial(0, ActiveMaterial);
	PointLight->SetLightColor(FColor(0, 255, 0));
	bIsPressed = true;
}

void ALevelButton::ButtonReset()
{
	CylinderMesh->SetMaterial(0, InactiveMaterial);
	PointLight->SetLightColor(FColor(255, 0, 0));
	bIsPressed = false;
}

