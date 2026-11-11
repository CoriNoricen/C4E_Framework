// Fill out your copyright notice in the Description page of Project Settings.


#include "RocketEnemyTurret.h"


// Sets default values
ARocketEnemyTurret::ARocketEnemyTurret()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void ARocketEnemyTurret::GunShake_Implementation()
{
	Super::GunShake_Implementation();
	
	GunShakeTimeline->PlayFromStart();
	
	if (bPoint)
		//set static mesh variable for tick
		
	//RocketShakeTimeline->PlayFromStart();
}

void ARocketEnemyTurret::GunShakingTick_Implementation(float value)
{
	Super::GunShakingTick_Implementation(value);
	
	TurretSpin->SetRelativeLocationAndRotation(FVector(0, 0, value + 7), 
		FRotator(0 - value, TurretSpin->GetRelativeRotation().Yaw,  0));
}