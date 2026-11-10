// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "EncounterManagerSubsystem.generated.h"

class UTargetComponent;
struct FEncounter;
class ATriggerBox;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEncounterStartedSignature, int, TotalTargets);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTargetCountUpdatedSignature, int, TargetCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEncounterEndedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEncountersCompletedSignature);

UCLASS()
class BLASTER_API UEncounterManagerSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
	//public functions
public:
	// Initialise instance
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	// Deinitialise instance
	virtual void Deinitialize() override;
	
	void AddEncounterTrigger(int EncounterID, TObjectPtr<ATriggerBox> TriggerBox);
	void AddLevelEncounterActor(int EncounterID, TObjectPtr<AActor> Actor, TObjectPtr<UTargetComponent> TargetComponent);
	void AddLevelEncounterInteractor(int EncounterID, TObjectPtr<AActor> Actor, bool bStartInteractor);
	
	UFUNCTION()
	void OnEncounterTriggered(AActor* OverlappedActor, AActor* OtherActor);
	
	UFUNCTION()
	void OnTargetDestroyed();
	
	//public delegates
	UPROPERTY(BlueprintAssignable)
	FEncounterStartedSignature OnEncounterStarted;
	
	UPROPERTY(BlueprintAssignable)
	FTargetCountUpdatedSignature OnTargetCountUpdated;
	
	UPROPERTY(BlueprintAssignable)
	FEncounterEndedSignature OnEncounterEnded;
	
	UPROPERTY(BlueprintAssignable)
	FEncountersCompletedSignature OnEncountersCompleted;
	
	//private functions
private:
	void BeginPlayComplete();
	
	void ActivateEncounter(int EncounterID);
	void EncounterCompleted();
	
	void EnableTarget(TObjectPtr<AActor> TargetActor);
	void DisableTarget(TObjectPtr<AActor> TargetActor);
	
	//private variables
private:
	friend class FSubsystemCollectionBase;
	FSubsystemCollectionBase* InternalOwningSubsystem;
	
	TMap<int, TObjectPtr<FEncounter>> MapEncounters;
	TMap<int, TArray<TObjectPtr<ATriggerBox>>> EncounterTriggers;
	
	int CurrentTargetCount = 0;
	TArray<int> CompletedEncounters;
	
	int TargetEncounter;
};
