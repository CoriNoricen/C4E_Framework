// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseShot.generated.h"

class USphereComponent;
class UProjectileMovementComponent;

UCLASS(Abstract)
class BLASTER_API ABaseShot : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseShot();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
public:
	virtual void Destroyed() override;
	
	//components of body
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> Sphere;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	
	//particles
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UParticleSystem> ShotFail;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UParticleSystem> ShotHit;
	
	//variables
protected:
	bool bHasOverlapped = false;
	
public:
	//functions
	UFUNCTION(blueprintNativeEvent, BlueprintCallable)
	void KillShot();
	virtual void KillShot_Implementation();
	
	UFUNCTION(blueprintNativeEvent, BlueprintCallable)
	void SphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	                                UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	virtual void SphereBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float BaseDamage = 5.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FVector BaseHitScale = FVector(1, 1, 1);
};
