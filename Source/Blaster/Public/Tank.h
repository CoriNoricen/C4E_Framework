// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Inputable.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Character.h"
#include "Tank.generated.h"

class AElectricity;
class ABaseShot;
class UTimelineComponent;
class UNiagaraSystem;
class ALightningShot;
class ATankShot;
class UHealthComponent;
class UCascadeParticleSystemComponent;
class UCameraComponent;
class USpringArmComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHealthUpdatedSignature, float, HealthRatio);

UCLASS(Abstract)
class BLASTER_API ATank : public ACharacter, public IInputable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATank();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	//inheritance 
	virtual void IMove_Implementation(float InputValue) override;
	virtual void ITurn_Implementation(float InputValue) override;
	virtual void IPrimaryAction_Implementation(bool bPressed) override;
	virtual void ISecondaryAction_Implementation(bool bPressed) override;
	virtual void IJump_Implementation(bool bPressed) override;
	virtual void IUpdateRespawn_Implementation(FVector NewRespawn) override;
	
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> RotTracks;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Plane;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USpringArmComponent> SpringArm;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCameraComponent> Camera;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Track01;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCascadeParticleSystemComponent> Treads;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> Track02;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCascadeParticleSystemComponent> Treads1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> TCore01;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> TGun01;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> W1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> W2;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> TGun02;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> W3;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UArrowComponent> W4;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UHealthComponent> HealthComp;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float Health = 50.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float RespawnTime = 2.0f;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<AActor*> ElectricArray;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<AElectricity> Electricity;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ATankShot> TankShot;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<ALightningShot> ElectricityShot;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UParticleSystem> ShotBase;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UParticleSystem> Dead;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UNiagaraSystem> LightningBeam;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimelineComponent> Gun1Recoil;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimelineComponent> Gun2Recoil;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCurveFloat> RecoilCurve;
	
	//private variables
private:
	bool bHasFiredPrimary = false;
	bool bHasFiredSecondary = true;
	
	bool bHasChargedSecondary = false;
	bool bSecondaryShotCharged = false;
	
	int ArrowTracker = 0;
	FVector RestartPoint = FVector(0.0f, 0.0f, 0.0f);
	TArray<TObjectPtr<UArrowComponent>> FiringPoints;
	
	FTimerHandle RespawnTimerHandle;
	FTimerHandle ResetPrimaryFireTimerHandle;	
	
	FOnTimelineFloat OnGun1Update;
	FOnTimelineFloat OnGun2Update;
	
	FHitResult OutHit;
	
	//public functions
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void FireSecondary();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void Charge();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TankDestroyed(AController* DestroyedInstigator, AActor* DestroyedCauser);
	
	UFUNCTION(BlueprintCallable)
	void Respawn();
	
	UFUNCTION(BlueprintCallable)
	void SetRespawnPoint(bool UsingOwnPlace, FVector RespawnPoint);
	
	UFUNCTION(BlueprintCallable)
	void FireProjectile(UArrowComponent* FiringPoint, TSubclassOf<ABaseShot> Projectile);
	
	UFUNCTION(BlueprintCallable)
	void ResetPrimaryFire();
	
	UFUNCTION(BlueprintCallable)
	void ResetSecondaryFire();
	
	UFUNCTION(BlueprintCallable)
	void ResetCharge();
	
	UFUNCTION()
	void HealthChangedHandler(bool bPositive, float newHealth, float healthDelta, float healthRatio);
	
	UFUNCTION()
	void Gun1Tick(float value);
    	
	UFUNCTION()
	void Gun2Tick(float value);
	
	//private functions
private:
	void FireProjectileFromTurret(TSubclassOf<ABaseShot> Projectile);
	
	//public delegates
public:
	FHealthUpdatedSignature OnHealthUpdated;
};
