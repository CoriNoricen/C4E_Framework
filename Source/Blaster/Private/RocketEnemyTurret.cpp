// Fill out your copyright notice in the Description page of Project Settings.


#include "RocketEnemyTurret.h"

#include "MaterialStatsCommon.h"
#include "RocketShot.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values
ARocketEnemyTurret::ARocketEnemyTurret()
{
	Rig01 = CreateDefaultSubobject<UStaticMeshComponent>("Rig01");
	Rig01->SetupAttachment(TurretSpin);
	Rig01->SetRelativeLocation(FVector(0, 20, 29));
	Rig01->SetRelativeRotation(FRotator(0, 180, 0));
	
	StaticMesh1 = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh1");
	StaticMesh1->SetupAttachment(Rig01);
	StaticMesh1->SetRelativeLocation(FVector(0, -2, 0));
	StaticMesh1->SetRelativeRotation(FRotator(0, -180, 0));
	
	Arrow1 = CreateDefaultSubobject<UArrowComponent>("Arrow1");
	Arrow1->SetupAttachment(StaticMesh1);
	Arrow1->SetRelativeLocation(FVector(10, -1, 0));
	Arrow1->SetRelativeRotation(FRotator(0, -3, 0));
	Arrow1->ArrowSize = 0.2f;
	
	Rig02 = CreateDefaultSubobject<UStaticMeshComponent>("Rig02");
	Rig02->SetupAttachment(TurretSpin);
	Rig02->SetRelativeLocation(FVector(0, -20, 29));
	
	StaticMesh2 = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh2");
	StaticMesh2->SetupAttachment(Rig02);
	StaticMesh2->SetRelativeLocation(FVector(0, -2, 0));
	
	Arrow2 = CreateDefaultSubobject<UArrowComponent>("Arrow2");
	Arrow2->SetupAttachment(StaticMesh2);
	Arrow2->SetRelativeLocation(FVector(10, 1, 0));
	Arrow2->SetRelativeRotation(FRotator(0, 3, 0));
	Arrow2->ArrowSize = 0.2f;
	
	RocketTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("Rocket Timeline"));
}

void ARocketEnemyTurret::BeginPlay()
{
	Super::BeginPlay();
	
	//set up recoil
	if (RocketCurve)
	{
		OnRocketShaking.BindDynamic(this, &ARocketEnemyTurret::RocketShakingTick);
		RocketTimeline->AddInterpFloat(RocketCurve, OnRocketShaking);
	}
}

void ARocketEnemyTurret::RocketShakingTick_Implementation(float value)
{
	StaticMeshRocketCurve->SetRelativeLocation(FVector(0, value, 0));
}

void ARocketEnemyTurret::GunShake_Implementation()
{
	Super::GunShake_Implementation();
	
	GunShakeTimeline->PlayFromStart();
	
	//set static mesh variable for tick
	if (bPoint)
		StaticMeshRocketCurve = StaticMesh1;
	else
		StaticMeshRocketCurve = StaticMesh2;
		
	RocketTimeline->PlayFromStart();
}

void ARocketEnemyTurret::GunShakingTick_Implementation(float value)
{
	Super::GunShakingTick_Implementation(value);
	
	TurretSpin->SetRelativeLocationAndRotation(FVector(0, 0, value + 7), 
		FRotator(0 - value, TurretSpin->GetRelativeRotation().Yaw,  0));
}

void ARocketEnemyTurret::Fire()
{
	Super::Fire();
	
	FActorSpawnParameters SpawnParams;
	//SpawnParams.
	
	//spawn projectile at point
	if (bPoint)
	{
		bPoint = false;
		
		FVector LookTarget = 
			FVector(TankREF->GetActorLocation().X, TankREF->GetActorLocation().Y, TankREF->GetActorLocation().Z - 20);
		//Arrow1 returning nullptr
		FRotator Rot = FRotator(UKismetMathLibrary::FindLookAtRotation(Arrow2->GetComponentLocation(), LookTarget).Pitch, 
			Arrow2->GetComponentRotation().Yaw, Arrow2->GetComponentRotation().Roll);
		ARocketShot* Projectile = GetWorld()->SpawnActor<ARocketShot>(RocketProjectile, Arrow2->GetComponentLocation(), Rot);
		if (Projectile)
			Projectile->SetActorScale3D(BoxComponent->GetComponentScale());
	}
	else
	{
		bPoint = true;
		
		FVector LookTarget = 
			FVector(TankREF->GetActorLocation().X, TankREF->GetActorLocation().Y, TankREF->GetActorLocation().Z - 20);
		FRotator Rot = FRotator(UKismetMathLibrary::FindLookAtRotation(Arrow1->GetComponentLocation(), LookTarget).Pitch, 
			Arrow1->GetComponentRotation().Yaw, Arrow1->GetComponentRotation().Roll);
		ARocketShot* Projectile = GetWorld()->SpawnActor<ARocketShot>(RocketProjectile, Arrow1->GetComponentLocation(), Rot);
		if (Projectile)
			Projectile->SetActorScale3D(BoxComponent->GetComponentScale());
	}
	
	GunShake();
}
