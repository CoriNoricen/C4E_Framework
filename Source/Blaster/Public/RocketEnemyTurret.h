// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseEnemyTurret.h"
#include "RocketEnemyTurret.generated.h"

class ARocketShot;
class UArrowComponent;

UCLASS()
class BLASTER_API ARocketEnemyTurret : public ABaseEnemyTurret
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARocketEnemyTurret();
	
protected:
	virtual void BeginPlay() override;
	
public:
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Rig01;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> Arrow1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Rig02;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh2;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> Arrow2;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ARocketShot> RocketProjectile;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimelineComponent> RocketTimeline;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCurveFloat> RocketCurve;
	
	//private variables
private:
	bool bPoint = false;
	FOnTimelineFloat OnRocketShaking;
	TObjectPtr<UStaticMeshComponent> StaticMeshRocketCurve;
	
	//public functions
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void RocketShakingTick(float value);
	
	//inheritance
	virtual void GunShake_Implementation() override;
	
	UFUNCTION()
	virtual void GunShakingTick_Implementation(float value) override;
	
protected:
	virtual void Fire() override;
};
