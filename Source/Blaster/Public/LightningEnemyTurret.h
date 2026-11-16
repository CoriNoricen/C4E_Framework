// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseEnemyTurret.h"
#include "LightningEnemyTurret.generated.h"

class UArrowComponent;

UCLASS()
class BLASTER_API ALightningEnemyTurret : public ABaseEnemyTurret
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALightningEnemyTurret();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Rig01;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UParticleSystemComponent> LightningCharge1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Rig02;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UParticleSystemComponent> LightningCharge2;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UParticleSystem> LightningBlast;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UParticleSystem> LightningHit;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimelineComponent> LightningTimeline;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCurveFloat> LightningCurve;
	
	UPROPERTY(BlueprintReadOnly)
	float FXBuildupValueLT1 = 0;
	
	UPROPERTY(BlueprintReadOnly)
	float FXBuildupValueLT2 = 0;
	
	//private variables
private:
	FOnTimelineFloat OnLightningBuilding;
	FTimerHandle FireTimerHandle;
	
	//public functions
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void LightningBuildingTick(float value);
	
	//inheritance
	virtual void GunShake_Implementation() override;
	
	UFUNCTION()
	virtual void GunShakingTick_Implementation(float value) override;
	
protected:
	virtual void Fire() override;
};
