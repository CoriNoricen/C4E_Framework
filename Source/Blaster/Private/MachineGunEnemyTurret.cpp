// Fill out your copyright notice in the Description page of Project Settings.


#include "MachineGunEnemyTurret.h"

#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
AMachineGunEnemyTurret::AMachineGunEnemyTurret()
{
	Arrow = CreateDefaultSubobject<UArrowComponent>("Arrow");
	Arrow->SetupAttachment(TurretSpin);
	Arrow->SetRelativeLocation(FVector(32.0f, 0.0f, 16.0f));
	Arrow->ArrowSize = 0.2f;
}

void AMachineGunEnemyTurret::GunShake_Implementation()
{
	Super::GunShake_Implementation();
	
	GunShakeTimeline->PlayFromStart();
}

void AMachineGunEnemyTurret::GunShakingTick_Implementation(float value)
{
	Super::GunShakingTick_Implementation(value);
	
	TurretSpin->SetRelativeLocationAndRotation(FVector(0, 0, value + 7), 
		FRotator(-value, TurretSpin->GetRelativeRotation().Yaw, 0));
}

void AMachineGunEnemyTurret::Fire()
{
	//Super::Fire();
	
	//line trace
	TArray<AActor*> IgnoredActors = {};
	FHitResult OutHit;
	bool HitObject = UKismetSystemLibrary::LineTraceSingle(this, 
		Arrow->GetComponentLocation(), 
		Arrow->GetComponentLocation() + (Arrow->GetForwardVector() * 500), 
		ETraceTypeQuery::TraceTypeQuery1, false, IgnoredActors, 
		EDrawDebugTrace::None, OutHit, true);
	
	//spawn beam
	Beam = UGameplayStatics::SpawnEmitterAtLocation(this, MachineGunBeam, Arrow->GetComponentLocation(),
		FRotator(0, 0, 0), BoxComponent->GetComponentScale());
	
	//set beam target point and apply damage if hit
	if (HitObject)
	{
		TargetPoint = OutHit.ImpactPoint;
		
		UGameplayStatics::ApplyDamage(OutHit.GetActor(), 2.0f, nullptr, 
			nullptr, nullptr);
		UGameplayStatics::SpawnEmitterAtLocation(this, MachineGunHit, TargetPoint,
			FRotator(0, 0, 0), FVector(0.25f, 0.25f, 0.25f));
	}
	else
	{
		TargetPoint = Arrow->GetComponentLocation() + (Arrow->GetForwardVector() * 500);
	}
	
	TurretFireVFX(nullptr);
	GunShake();
}

