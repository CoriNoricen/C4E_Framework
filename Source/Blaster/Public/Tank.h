// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CascadeParticleSystemComponent.h"
#include "HealthComponent.h"
#include "GameFramework/Character.h"
#include "Inputable.h"
#include "TankShot.h"
#include "Tank.generated.h"

class UCameraComponent;
class USpringArmComponent;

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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTimerHandle RespawnTimerHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bSecondaryShotCharged = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<AActor*> ElectricArray;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ATankShot> TankShot;
	
private:
	bool bHasFiredPrimary = false;
	
	bool bHasFiredSecondary = true;
	
	int ArrowTracker = 0;
	
	TArray<TObjectPtr<UArrowComponent>> FiringPoints;
	
	//functions from blueprint
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void FireProjectile(UArrowComponent* FiringPoint, bool Gun01, TSubclassOf<AActor> Projectile);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetPrimaryFire();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void FireSecondary();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetSecondaryFire();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void Charge();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ChargeStopSearching();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetCharge();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TankDestroyed(AController* DestroyedInstigator, AActor* DestroyedCauser);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void Respawn();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void CreateHUD();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SetRespawnPoint(bool UsingOwnPlace, FVector RespawnPoint);
	
private:
	void FireProjectileFromTurret(TSubclassOf<AActor> Projectile);
};
