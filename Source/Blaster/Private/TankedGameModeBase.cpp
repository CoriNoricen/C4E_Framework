// Fill out your copyright notice in the Description page of Project Settings.


#include "TankedGameModeBase.h"

#include "Kismet/KismetSystemLibrary.h"

void ATankedGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	RegisterGameRules();
	
	if (ActiveRules.IsEmpty())
		return;
	
	for (int i = 0; i < ActiveRules.Num(); i++)
	{
		ActiveRules[i]->InitRule(i);
		ActiveRules[i]->OnRuleCompleted.AddUniqueDynamic(this, &ATankedGameModeBase::OnRuleCompleted);
	}
	
	CreateUIElementsForRules();
}

void ATankedGameModeBase::RegisterGameRules_Implementation()
{
	
}

void ATankedGameModeBase::OnEndTimerComplete_Implementation()
{
	GetWorld()->GetTimerManager().ClearTimer(EndGameTimerHandle);
	
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, true);
}

void ATankedGameModeBase::CreateUIElementsForRules_Implementation()
{
	
}

void ATankedGameModeBase::OnRuleCompleted_Implementation(int ruleID, bool successful)
{
	
}

bool ATankedGameModeBase::CheckRules_Implementation(int ruleID, bool successful)
{
	return true;
}

void ATankedGameModeBase::EndGame_Implementation()
{
	GetWorld()->GetTimerManager().SetTimer(EndGameTimerHandle, this, &ATankedGameModeBase::OnEndTimerComplete, 0.2f, false);
}
