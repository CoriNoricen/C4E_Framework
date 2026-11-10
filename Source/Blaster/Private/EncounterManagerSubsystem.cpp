// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterManagerSubsystem.h"

#include "GameStructs.h"
#include "Inputable.h"
#include "Interactable.h"
#include "TargetComponent.h"
#include "Engine/TriggerBox.h"
#include "Kismet/KismetSystemLibrary.h"

void UEncounterManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	GetWorld()->OnWorldBeginPlay.AddUObject(this, &UEncounterManagerSubsystem::BeginPlayComplete);
}

void UEncounterManagerSubsystem::Deinitialize()
{
	Super::Deinitialize();
	TArray<int> EncounterKeys;
	MapEncounters.GetKeys(EncounterKeys);
	for (int EncounterKey : EncounterKeys)
	{
		MapEncounters[EncounterKey].Empty();
	}
}

void UEncounterManagerSubsystem::AddEncounterTrigger(int EncounterID, ATriggerBox* TriggerBox)
{
	//ensure valid box
	if (EncounterID < 0)
		return;
	
	EncounterTriggers.FindOrAdd(EncounterID).Add(TriggerBox);
	TriggerBox->OnActorBeginOverlap.AddUniqueDynamic(this, &UEncounterManagerSubsystem::OnEncounterTriggered);
}

void UEncounterManagerSubsystem::AddLevelEncounterActor(int EncounterID, AActor* Actor, TObjectPtr<UTargetComponent> TargetComponent)
{
}

void UEncounterManagerSubsystem::AddLevelEncounterInteractor(int EncounterID, AActor* Actor, bool bStartInteractor)
{
}

void UEncounterManagerSubsystem::BeginPlayComplete()
{
}

void UEncounterManagerSubsystem::OnEncounterTriggered(AActor* OverlappedActor, AActor* OtherActor)
{
	TArray<int> TriggerKeys;
	EncounterTriggers.GetKeys(TriggerKeys);
	
	for (int TriggerKey : TriggerKeys)
	{
		for (ATriggerBox* TriggerBox : EncounterTriggers.Find(TriggerKey))
		{
			if (TriggerBox == OverlappedActor)
			{
				ActivateEncounter(TriggerKey);
				OverlappedActor->SetActorEnableCollision(false);
			}
		}
	}
}

void UEncounterManagerSubsystem::ActivateEncounter(int EncounterID)
{
	if (CompletedEncounters.Contains(EncounterID))
		return;
	
	TArray<int> EncounterKeys;
	MapEncounters.GetKeys(EncounterKeys);
	for (int EncounterKey : EncounterKeys)
	{
		if (EncounterKey == EncounterID)
		{
			TargetEncounter = EncounterID;
			break;
		}
	}
	
	if (TargetEncounter < 0)
		return;
	
	for (FEncounter Encounter : MapEncounters.Find(TargetEncounter))
	{
		for (TObjectPtr<UTargetComponent> TargetComponent : Encounter.EncounterTargetComponents)
		{
			TargetComponent->OnTargetDestroyed.AddUniqueDynamic(this, &UEncounterManagerSubsystem::OnTargetDestroyed);
			CurrentTargetCount++;
			TargetComponent->ActivateTarget();
		}
	}
	
	OnEncounterStarted.Broadcast(CurrentTargetCount);
	
	for (FEncounter Encounter : EncounterTriggers.Find(TargetEncounter))
		for (AActor* Actor : Encounter.StartInteractors)
			IInteractable::Execute_IInteract(Actor, nullptr, true);
}

void UEncounterManagerSubsystem::EncounterCompleted()
{
	CurrentTargetCount = 0;
	CompletedEncounters.Add(TargetEncounter);
	
	OnEncounterEnded.Broadcast();
	
	for (FEncounter Encounter : EncounterTriggers.Find(TargetEncounter))
		for (AActor* Actor : Encounter.EndInteractors)
			IInteractable::Execute_IInteract(Actor, nullptr, true);
	
	if (MapEncounters.Num() == CompletedEncounters.Num())
		OnEncountersCompleted.Broadcast();
}

void UEncounterManagerSubsystem::EnableTarget(AActor* TargetActor)
{
	TargetActor->SetActorTickEnabled(true);
	TargetActor->SetActorHiddenInGame(false);
}

void UEncounterManagerSubsystem::DisableTarget(AActor* TargetActor)
{	
	TargetActor->SetActorTickEnabled(false);
	TargetActor->SetActorHiddenInGame(true);
}

void UEncounterManagerSubsystem::OnTargetDestroyed()
{
	CurrentTargetCount--;
	if (CurrentTargetCount <= 0)
		EncounterCompleted();
	else
		OnTargetCountUpdated.Broadcast(CurrentTargetCount);
}
