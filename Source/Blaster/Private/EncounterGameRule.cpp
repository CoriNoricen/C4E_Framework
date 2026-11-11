// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterGameRule.h"

#include "EncounterManagerSubsystem.h"
#include "EncountersUIWidget.h"


// Sets default values for this component's properties
UEncounterGameRule::UEncounterGameRule()
{
}

void UEncounterGameRule::InitRule_Implementation(int ID)
{
	Super::InitRule_Implementation(ID);
	
	//add to encounter manager
	if (UWorld* World = GetWorld())
	{
		UEncounterManagerSubsystem* SubSystem = World->GetSubsystem<UEncounterManagerSubsystem>();
		SubSystem->OnEncountersCompleted.AddUniqueDynamic(this, &UEncounterGameRule::CompleteRule);
	}
}

