// Fill out your copyright notice in the Description page of Project Settings.


#include "LightningEnemyTurret.h"

#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"


// Sets default values
ALightningEnemyTurret::ALightningEnemyTurret()
{
	Rig01 = CreateDefaultSubobject<UStaticMeshComponent>("Rig01");
	Rig01->SetupAttachment(TurretSpin);
	Rig01->SetRelativeLocation(FVector(0, 22, 29));
	Rig01->SetRelativeRotation(FRotator(0, 180, 0));
	
	LightningCharge1 = CreateDefaultSubobject<UParticleSystemComponent>("LightningCharge1");
	LightningCharge1->SetupAttachment(Rig01);
	LightningCharge1->SetRelativeLocation(FVector(0, -5, 0));
	LightningCharge1->SetRelativeRotation(FRotator(0, -180, 0));
	LightningCharge1->SetRelativeScale3D(FVector(1, 0.5f, 1));
	LightningCharge1->SetComponentTickEnabled(false);
	
	Rig02 = CreateDefaultSubobject<UStaticMeshComponent>("Rig02");
	Rig02->SetupAttachment(TurretSpin);
	Rig02->SetRelativeLocation(FVector(0, -22, 29));
	
	LightningCharge2 = CreateDefaultSubobject<UParticleSystemComponent>("LightningCharge2");
	LightningCharge2->SetupAttachment(Rig02);
	LightningCharge2->SetRelativeLocation(FVector(0, -2.5f, 0));
	LightningCharge2->SetRelativeScale3D(FVector(1, 0.5f, 1));
	LightningCharge2->SetComponentTickEnabled(false);
	
	LightningTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("Lightning Timeline"));
}

// Called when the game starts or when spawned
void ALightningEnemyTurret::BeginPlay()
{
	Super::BeginPlay();
	
	//set up recoil
	if (LightningCurve)
	{
		OnLightningBuilding.BindDynamic(this, &ALightningEnemyTurret::LightningBuildingTick);
		LightningTimeline->AddInterpFloat(LightningCurve, OnLightningBuilding);
	}
}

void ALightningEnemyTurret::LightningBuildingTick_Implementation(float value)
{
	TurretSpin->SetRelativeLocationAndRotation(FVector(0, 0, (value * 5) + 7), 
		FRotator(-value, TurretSpin->GetRelativeRotation().Yaw, 0));
	
	TurretFireVFX(nullptr);
}

void ALightningEnemyTurret::GunShake_Implementation()
{
	Super::GunShake_Implementation();
	
	UGameplayStatics::SpawnEmitterAtLocation(this, LightningBlast, GetActorLocation());
	UGameplayStatics::ApplyDamage(TankREF, 50, nullptr, nullptr, nullptr);
	UGameplayStatics::SpawnEmitterAttached(LightningHit, nullptr);
}

void ALightningEnemyTurret::GunShakingTick_Implementation(float value)
{
	Super::GunShakingTick_Implementation(value);
	
	//set values for lightning tick
	FXBuildupValueLT1 = value * 40;
	FXBuildupValueLT2 = value * 300;
}

void ALightningEnemyTurret::Fire()
{
	//Super::Fire();
	
	//set timer for fire/damage
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ALightningEnemyTurret::GunShake_Implementation, 0.8f);
	
	//FX Buildup
	GunShakeTimeline->PlayFromStart();
	//Turret Movement
	LightningTimeline->PlayFromStart();

}

