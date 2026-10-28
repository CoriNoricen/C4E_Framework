// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"

#include "VectorUtil.h"
#include "Kismet/KismetMathLibrary.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent() { }


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	GetOwner()->OnTakeAnyDamage.AddUniqueDynamic(this, &UHealthComponent::ApplyDamage);
}

void UHealthComponent::ResetHealth_Implementation()
{
	CurrentHealth = MaxHealth;
	bIsDead = false;
	
	OnHealthModified.Broadcast(false, CurrentHealth, 0.0f, 1.0f);
}

bool UHealthComponent::IsDead()
{
	return bIsDead;
}

void UHealthComponent::CheckDeath(AController* instigator, AActor* causer)
{
	if (CurrentHealth <= 0.0f)
		bIsDead = true;
	
	if (IsDead())
		OnDeath.Broadcast(instigator, causer);
}

void UHealthComponent::ApplyDamage_Implementation(AActor* DamagedActor, float Damage, const class UDamageType* DamageType, 
													class AController* InstigatedBy, AActor* DamageCauser)
{
	//UE_LOG(LogTemp, Warning, TEXT("ApplyDamage called"));
	if (IsDead())
		return;

	//UE_LOG(LogTemp, Warning, TEXT("damage applied %f"), Damage);
	CurrentHealth = UKismetMathLibrary::FClamp(CurrentHealth - (UKismetMathLibrary::FClamp(Damage - Armour, 0.0f, Damage)), 0.0f, MaxHealth);
	OnHealthModified.Broadcast(CurrentHealth > 0.0f, CurrentHealth, Damage, CurrentHealth / MaxHealth);
	CheckDeath(InstigatedBy, DamageCauser);
}

float UHealthComponent::GetCurrentHealth()
{
	return CurrentHealth;
}

