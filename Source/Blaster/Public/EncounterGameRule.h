// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameRule.h"
#include "EncounterGameRule.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UEncounterGameRule : public UBaseGameRule
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEncounterGameRule();

	//inheritance
	virtual void InitRule_Implementation(int ID) override;
};
