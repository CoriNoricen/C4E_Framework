// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UHealthComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsDead = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsInvulnerable = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float currentHealth = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float maxHealth = 50.0f;
	
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	float GetCurrentHealth();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ApplyDamage(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void CheckDeath(AController* instigator, AActor* causer);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool IsDead();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ResetHealth();
};
