// Fill out your copyright notice in the Description page of Project Settings.


#include "TankShot.h"

#include "Kismet/GameplayStatics.h"
#include "Misc/MapErrors.h"


// Sets default values
ATankShot::ATankShot()
{
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	RootComponent = Sphere;
	Sphere->SetSphereRadius(5.0f);
	Sphere->SetEnableGravity(false);
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetupAttachment(Sphere);
	StaticMesh->SetRelativeScale3D(FVector(5.0f, 5.0f, 5.0f));
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	ProjectileMovement->InitialSpeed = 500.0f;
	ProjectileMovement->MaxSpeed = 500.0f;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
}

// Called when the game starts or when spawned
void ATankShot::BeginPlay()
{
	Super::BeginPlay();
	
	Sphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &ATankShot::SphereBeginOverlap);
	GetWorld()->GetTimerManager().SetTimer(KillShotTimerHandle, this, &ATankShot::KillShot, 0.75f);
}

void ATankShot::SphereBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult)
{
	//do once
	if (bHasOverlapped)
		return;
	bHasOverlapped = true;
	
	//apply damage
	UGameplayStatics::ApplyDamage(OtherActor, 5.0f, GetInstigatorController(), this, NULL);
	
	//tank shot emitter
	if (TankShotHit)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, TankShotHit, GetActorLocation(),
			FRotator(0.0f, 0.0f, 0.0f), FVector(0.5f, 0.5f, 0.5f));
	}
	
	//destroy
	Destroy();
}

void ATankShot::KillShot_Implementation()
{
	//tank shot emitter
	if (TankShotFail)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, TankShotFail, GetActorLocation(), GetActorRotation());
	}
	
	//destroy
	Destroy();
}

