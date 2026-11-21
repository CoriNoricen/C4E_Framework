// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterManagerSubsystem.h"

#include "GameStructs.h"
#include "Inputable.h"
#include "Interactable.h"
#include "TargetComponent.h"
#include "DynamicMesh/DynamicMesh3.h"
#include "Engine/TriggerBox.h"
#include "Kismet/KismetSystemLibrary.h"

void UEncounterManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	//play once begin play finishes
	GetWorld()->OnWorldBeginPlay.AddUObject(this, &UEncounterManagerSubsystem::BeginPlayComplete);
}

void UEncounterManagerSubsystem::Deinitialize()
{
	Super::Deinitialize();
	
	//deinitialise encounters
	TArray<int> EncounterKeys;
	MapEncounters.GetKeys(EncounterKeys);
	for (int EncounterKey : EncounterKeys)
	{
		MapEncounters.Remove(EncounterKey);
	}
	
	//deinitialise triggers
	TArray<int> EncounterTriggerKeys;
	EncounterTriggers.GetKeys(EncounterTriggerKeys);
	for (int EncounterKey : EncounterTriggerKeys)
	{
		EncounterTriggers.Remove(EncounterKey);
	}
}

void UEncounterManagerSubsystem::AddEncounterTrigger(int EncounterID, TObjectPtr<ATriggerBox> TriggerBox)
{
	//ensure valid box
	if (EncounterID < 0)
		return;
	
	//add trigger and bind to overlap
	EncounterTriggers.FindOrAdd(EncounterID).Add(TriggerBox);
	TriggerBox->OnActorBeginOverlap.AddUniqueDynamic(this, &UEncounterManagerSubsystem::OnEncounterTriggered);
}

void UEncounterManagerSubsystem::AddLevelEncounterActor(int EncounterID, TObjectPtr<AActor> Actor, TObjectPtr<UTargetComponent> TargetComponent)
{
	//ensure valid box
	if (EncounterID < 0)
		return;
	
	TObjectPtr<FEncounter> Encounter = MapEncounters.FindOrAdd(EncounterID);
	if (!Encounter)
	{
		Encounter = new FEncounter();
	}
	Encounter->EncounterActors.Add(Actor);
	Encounter->EncounterTargetComponents.Add(TargetComponent);
	
	MapEncounters[EncounterID] = Encounter;
}

void UEncounterManagerSubsystem::AddLevelEncounterInteractor(int EncounterID, TObjectPtr<AActor> Actor, bool bStartInteractor)
{
	//ensure valid box
	if (EncounterID < 0)
		return;
	
	TObjectPtr<FEncounter> Encounter = MapEncounters.FindOrAdd(EncounterID);
	if (!Encounter)
	{
		Encounter = new FEncounter();
	}
	if (bStartInteractor)
		Encounter->StartInteractors.Add(Actor);
	else
		Encounter->EndInteractors.Add(Actor);
	
	MapEncounters[EncounterID] = Encounter;
}

void UEncounterManagerSubsystem::BeginPlayComplete()
{
}

void UEncounterManagerSubsystem::OnEncounterTriggered(AActor* OverlappedActor, AActor* OtherActor)
{
	TArray<int> TriggerKeys;
	EncounterTriggers.GetKeys(TriggerKeys);
	//activate the encounter based on which trigger was activated
	for (int TriggerKey : TriggerKeys)
	{
		for (TObjectPtr<ATriggerBox> TriggerBox : EncounterTriggers[TriggerKey])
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
		
	if (EncounterID < 0)
		return;
	
	//find target encounter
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
	
	//activate every enemy
	TObjectPtr<FEncounter> Encounter = MapEncounters[TargetEncounter];
	for (TObjectPtr<UTargetComponent> TargetComponent : Encounter->EncounterTargetComponents)
	{
		TargetComponent->OnTargetDestroyed.BindUObject(this, &UEncounterManagerSubsystem::OnTargetDestroyed);
		CurrentTargetCount++;
		TargetComponent->ActivateTarget();
	}
	
	//broadcast encounter started
	OnEncounterStarted.ExecuteIfBound(CurrentTargetCount);
	
	//start interactors activated
	for (TObjectPtr<AActor> Actor : Encounter->StartInteractors)
		IInteractable::Execute_IInteract(Actor, nullptr, true);
}

void UEncounterManagerSubsystem::EncounterCompleted()
{
	//add to completed encounters
	CurrentTargetCount = 0;
	CompletedEncounters.Add(TargetEncounter);
	
	//broadcast that encounter has ended
	OnEncounterEnded.ExecuteIfBound();
	
	//trigger end interactions
	TObjectPtr<FEncounter> Encounter = MapEncounters[TargetEncounter];
	for (TObjectPtr<AActor> Actor : Encounter->EndInteractors)
		IInteractable::Execute_IInteract(Actor, nullptr, true);
	
	//check if all have been completed
	if (MapEncounters.Num() == CompletedEncounters.Num())
		OnEncountersCompleted.ExecuteIfBound();
}

void UEncounterManagerSubsystem::EnableTarget(TObjectPtr<AActor> TargetActor)
{
	TargetActor->SetActorTickEnabled(true);
	TargetActor->SetActorHiddenInGame(false);
}

void UEncounterManagerSubsystem::DisableTarget(TObjectPtr<AActor> TargetActor)
{	
	TargetActor->SetActorTickEnabled(false);
	TargetActor->SetActorHiddenInGame(true);
}

void UEncounterManagerSubsystem::OnTargetDestroyed()
{
	//update encounter targets
	CurrentTargetCount--;
	if (CurrentTargetCount <= 0)
		EncounterCompleted();
	else
		OnTargetCountUpdated.ExecuteIfBound(CurrentTargetCount);
}
