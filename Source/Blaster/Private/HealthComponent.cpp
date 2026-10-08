// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"

#include "VectorUtil.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
}

void UHealthComponent::ResetHealth_Implementation()
{
	currentHealth = maxHealth;
	bIsDead = false;
	bIsInvulnerable = false;
}

bool UHealthComponent::IsDead_Implementation()
{
	return bIsDead;
}

void UHealthComponent::CheckDeath_Implementation(AController* instigator, AActor* causer)
{
	if (currentHealth <= 0.0f)
	{
		bIsDead = true;
	}
	//todo event dispatcher call here
}

void UHealthComponent::ApplyDamage_Implementation(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, 
													class AController* InstigatedBy, AActor* DamageCauser)
{
	if (!(bIsDead || bIsInvulnerable))
	{
		float clampedHealth = UKismetMathLibrary::FClamp(currentHealth - Damage, 0.0f, maxHealth);
		currentHealth = clampedHealth;
	}
}

float UHealthComponent::GetCurrentHealth_Implementation()
{
	return currentHealth;
}

