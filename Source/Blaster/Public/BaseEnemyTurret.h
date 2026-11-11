// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "BaseEnemyTurret.generated.h"

class UTimelineComponent;
class UCascadeParticleSystemComponent;
class ATank;
class UTargetComponent;
class UHealthComponent;
class USphereComponent;
class UBoxComponent;

UCLASS(Abstract)
class BLASTER_API ABaseEnemyTurret : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseEnemyTurret();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UBoxComponent> BoxComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> BasePlate;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> Radius;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> TurretSpin;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UHealthComponent> Health;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UTargetComponent> Target;
	
	//public variables
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<AActor> TankREF;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ATank> TankREFClass;
	
	UPROPERTY(EDitDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UParticleSystem> EnemyDeath;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float FireRate;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	int EncounterID = -1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimelineComponent> GunShakeTimeline;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCurveFloat> GunShakeCurve;
	
	//private variables
private:
	FTimerHandle FireTimerHandle;
	FOnTimelineFloat OnGunShaking;
	
	//public functions
public:
	UFUNCTION()
	void TurretDestroyed(AController* EnemyInstigator, AActor* EnemyCauser);
	
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void GunShake();
	
	UFUNCTION(BlueprintImplementableEvent)
	void TurretFireVFX(AActor* EnemyTarget);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void GunShakingTick(float value);
	
	//private functions
protected:
	virtual void Fire();
};
