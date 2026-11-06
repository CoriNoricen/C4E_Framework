// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseShot.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ABaseShot::ABaseShot()
{
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	RootComponent = Sphere;
	Sphere->SetEnableGravity(false);
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->SetupAttachment(Sphere);
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
	ProjectileMovement->ProjectileGravityScale = 0.0f;
}

// Called when the game starts or when spawned
void ABaseShot::BeginPlay()
{
	Super::BeginPlay();
	
	Sphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &ABaseShot::SphereBeginOverlap);
}

void ABaseShot::Destroyed()
{
	Super::Destroyed();
	
	//play particle system at end of lifespan
	KillShot();
}

void ABaseShot::SphereBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
                                                  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult)
{
	
	//do once
	if (bHasOverlapped)
		return;
	bHasOverlapped = true;
	
	//apply damage
	UGameplayStatics::ApplyDamage(OtherActor, BaseDamage, GetInstigatorController(), this, nullptr);
	
	//shot emitter
	if (ShotHit)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, ShotHit, GetActorLocation(),
			FRotator(0.0f, 0.0f, 0.0f), BaseHitScale);
	}
	
	//destroy
	Destroy();
}

void ABaseShot::KillShot_Implementation()
{
	//shot emitter
	if (ShotFail)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, ShotFail, GetActorLocation(), GetActorRotation());
	}
	
	//destroy
	Destroy();
}