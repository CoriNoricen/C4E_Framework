// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"

#include "VectorUtil.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{

}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	GetOwner()->OnTakeAnyDamage.AddUniqueDynamic(this, &UHealthComponent::ApplyDamage);
}

void UHealthComponent::ResetHealth_Implementation()
{
	currentHealth = maxHealth;
	bIsDead = false;
	bIsInvulnerable = false;
	
	OnHealthModified.Broadcast(false, currentHealth, 0.0f, 1.0f);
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
	
	if (bIsDead)
	{
		OnDeath.Broadcast(instigator, causer);
	}
}

void UHealthComponent::ApplyDamage_Implementation(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, 
													class AController* InstigatedBy, AActor* DamageCauser)
{
	//UE_LOG(LogTemp, Warning, TEXT("applydamage called"));
	if (bIsDead || bIsInvulnerable)
		return;

	//UE_LOG(LogTemp, Warning, TEXT("damage applied %f"), Damage);
	currentHealth = UKismetMathLibrary::FClamp(currentHealth - (UKismetMathLibrary::FClamp(Damage - Armour, 0.0f, Damage)), 0.0f, maxHealth);
	OnHealthModified.Broadcast(currentHealth > 0.0f, currentHealth, Damage, currentHealth / maxHealth);
	CheckDeath(InstigatedBy, DamageCauser);
}

float UHealthComponent::GetCurrentHealth_Implementation()
{
	return currentHealth;
}

