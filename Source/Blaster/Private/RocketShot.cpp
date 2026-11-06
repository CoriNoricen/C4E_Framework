// Fill out your copyright notice in the Description page of Project Settings.


#include "RocketShot.h"

#include "CascadeParticleSystemComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
ARocketShot::ARocketShot()
{
	Sphere->SetSphereRadius(2.0f);
	
	RocketBase = CreateDefaultSubobject<UCascadeParticleSystemComponent>("RocketBase");
	RocketBase->SetupAttachment(Sphere);
	RocketBase->SetComponentTickEnabled(false);
	
	ProjectileMovement->InitialSpeed = 350;
	ProjectileMovement->MaxSpeed = 350;
	
}

void ARocketShot::SphereBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::SphereBeginOverlap_Implementation(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep,
	                                         SweepResult);
	//do once
	if (bHasOverlapped)
		return;
	bHasOverlapped = true;
		
	TArray<AActor*>IgnoredActors;
	IgnoredActors.Add(this);
		
	//find sphere trace using channel
	TArray<FHitResult> HitResults;
	bool bSphereTrace = UKismetSystemLibrary::SphereTraceMulti(GetWorld(), GetActorLocation(), GetActorLocation() + FVector(0.0f, 0.0f, 1.0f), 50, 
		UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel3) /*???*/, false, IgnoredActors, EDrawDebugTrace::None, 
		HitResults, true);
		
	if (!bSphereTrace)
		return;
		
	//apply damage
	for (FHitResult HitActor : HitResults)
	{
		UGameplayStatics::ApplyDamage(HitActor.GetActor(), 5, nullptr, nullptr, nullptr);
	}
		
	//shot emitter
	if (ShotHit)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, ShotHit, GetActorLocation(),
			FRotator(0.0f, 0.0f, 0.0f), BaseHitScale);
	}
		
	//destroy
	Destroy();
}