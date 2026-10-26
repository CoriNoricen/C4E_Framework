// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CascadeParticleSystemComponent.h"
#include "HealthComponent.h"
#include "GameFramework/Character.h"
#include "Inputable.h"
#include "LightningShot.h"
#include "TankShot.h"
#include "Components/TimelineComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "Tank.generated.h"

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
	
public:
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
	
	//variables
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health = 50.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector RestartPoint = FVector(0.0f, 0.0f, 0.0f);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RespawnTime = 2.0f;
	
	//not public
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTimerHandle RespawnTimerHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bSecondaryShotCharged = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AActor*> ElectricArray;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> Electricity;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ATankShot> TankShot;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ALightningShot> ElectricityShot;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UParticleSystem> ShotBase;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UParticleSystem> Dead;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UNiagaraSystem> LightningBeam;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UTimelineComponent> Gun1Recoil;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UTimelineComponent> Gun2Recoil;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCurveFloat> RecoilCurve;
	
private:
	bool bHasFiredPrimary = false;
	
	bool bHasFiredSecondary = true;
	
	bool bHasChargedSecondary = false;
	
	int ArrowTracker = 0;
	
	TArray<TObjectPtr<UArrowComponent>> FiringPoints;
	
	FTimerHandle ResetPrimaryFireTimerHandle;
	
	FHitResult OutHit;
	
	//functions from blueprint
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void FireProjectile(UArrowComponent* FiringPoint, TSubclassOf<AActor> Projectile);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetPrimaryFire();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void FireSecondary();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetSecondaryFire();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void Charge();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetCharge();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TankDestroyed(AController* DestroyedInstigator, AActor* DestroyedCauser);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void Respawn();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SetRespawnPoint(bool UsingOwnPlace, FVector RespawnPoint);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void HealthChangedHandler(bool bPosiitve, float newHealth, float healthDelta, float healthRatio);
	
	UFUNCTION()
	void Gun1Tick(float value);
	
	UFUNCTION()
	void Gun2Tick(float value);
	
	FOnTimelineFloat OnGun1Update;
	FOnTimelineFloat OnGun2Update;
	
private:
	void FireProjectileFromTurret(TSubclassOf<AActor> Projectile);
	
	//public delegates
public:
	FHealthUpdatedSignature OnHealthUpdated;
};
