// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseEnemyTurret.h"
#include "RocketEnemyTurret.generated.h"

UCLASS()
class BLASTER_API ARocketEnemyTurret : public ABaseEnemyTurret
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARocketEnemyTurret();
	
	//components of body
	
	
	
	//private variables
private:
	bool bPoint = false;
	
	//inheritance
public:
	virtual void GunShake_Implementation() override;
	virtual void GunShakingTick_Implementation(float value) override;
};
