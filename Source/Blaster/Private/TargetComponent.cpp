// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetComponent.h"


// Sets default values for this component's properties
UTargetComponent::UTargetComponent()
{
}


// Called when the game starts
void UTargetComponent::BeginPlay()
{
	Super::BeginPlay();
	
	//bind event
	GetOwner()->OnDestroyed.AddUniqueDynamic(this, &UTargetComponent::OnOwnerDestroyed);
}

void UTargetComponent::OnOwnerDestroyed(AActor* DestroyedActor)
{
	//call event
	OnTargetDestroyed.ExecuteIfBound();
}

