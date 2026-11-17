// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseEnemyTurret.h"
#include "MachineGunEnemyTurret.generated.h"

class UArrowComponent;

UCLASS()
class BLASTER_API AMachineGunEnemyTurret : public ABaseEnemyTurret
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMachineGunEnemyTurret();

public:
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> Arrow;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UParticleSystem> MachineGunBeam;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UParticleSystem> MachineGunHit;
	
	UPROPERTY(BlueprintReadOnly)
	FVector TargetPoint;
	
	UPROPERTY(BlueprintReadOnly)
	UParticleSystemComponent* Beam;

public:
	//inheritance
	virtual void GunShake_Implementation() override;
	
	UFUNCTION()
	virtual void GunShakingTick_Implementation(float value) override;
	
protected:
	virtual void Fire() override;
};