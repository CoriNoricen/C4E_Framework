// Fill out your copyright notice in the Description page of Project Settings.


#include "EndPoint.h"

#include "Inputable.h"
#include "Components/SphereComponent.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
AEndPoint::AEndPoint()
{
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	Sphere->SetSphereRadius(100);
	RootComponent = Sphere;
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetupAttachment(Sphere);
	StaticMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 5.0f));
	StaticMesh->SetRelativeScale3D(FVector(100, 100, 10));
	
	//bind to begin overlap
	Sphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &AEndPoint::OnBeginOverlap);
}

// Called when the game starts or when spawned
void AEndPoint::BeginPlay()
{
	Super::BeginPlay();
	
	//sets visibility
	StaticMesh->SetVisibility(bAutoActivate);
	
	//set collision and broadcast if necessary
	if (bAutoActivate)
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		OnEndActivated.ExecuteIfBound();
	}
	else
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AEndPoint::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{	
	//broadcast if player
	if (UKismetSystemLibrary::DoesImplementInterface(OtherActor, UInputable::StaticClass()))
 		OnEndReached.ExecuteIfBound();
}

void AEndPoint::IInteract_Implementation(APawn* InteractorPawn, bool bIsPressed)
{
	if (bAutoActivate)
		return;
	
	//set visibility and collision 
	StaticMesh->SetVisibility(true);
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	
	//broadcast
	OnEndActivated.ExecuteIfBound();
}

