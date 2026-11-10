// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameStructs.generated.h"

class UTargetComponent;

USTRUCT(BlueprintType)
struct FEncounter
{
	GENERATED_BODY()
	
public:
	//encounter number NOT NEEDED?
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	int EncounterID;
	
	//enemies to kill before encounter ends
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<AActor*> EncounterActors;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<TObjectPtr<UTargetComponent>> EncounterTargetComponents;
	
	//NOT NEEDED?
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	bool bStartSpawned;
	
	//triggered at start
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<AActor*> StartInteractors;
	
	//triggered at end
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<AActor*> EndInteractors;
};