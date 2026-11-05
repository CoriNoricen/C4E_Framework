// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameStructs.generated.h"

USTRUCT(BlueprintType)
struct FEncounter
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	int EncounterID;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<AActor*> EncounterActors;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	bool bStartSpawned;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<AActor*> StartInteractors;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<AActor*> EndInteractors;
};