// Fill out your copyright notice in the Description page of Project Settings.


#include "TankedGameModeBase.h"

#include "BaseGameRule.h"
#include "MainUIWidget.h"
#include "ObjectiveUIWidget.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/KismetSystemLibrary.h"

void ATankedGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	//register game rules from child
	RegisterGameRules();
	
	if (ActiveRules.IsEmpty())
		return;
	
	//initialise rules
	for (int i = 0; i < ActiveRules.Num(); i++)
	{
		ActiveRules[i]->InitRule(i);
		ActiveRules[i]->OnRuleCompleted.AddUniqueDynamic(this, &ATankedGameModeBase::OnRuleCompleted);
	}
	
	//create UI elements
	CreateUIElementsForRules();
}

void ATankedGameModeBase::RegisterGameRules_Implementation()
{
	//TO BE OVERRIDDEN
	//tried assigning variables in class defaults but children cannot find values
	//parent only finds it in reduced editor (not full blueprint editor)
}

bool ATankedGameModeBase::CheckRules(int RuleID, bool Successful) const
{
	if (!Successful)
		return false;
	
	if (ActiveRules[RuleID].Get()->bMajorRule)
		return true;
	else
	{
		//Check if rule is a major rule
		for (UBaseGameRule* Rule : ActiveRules)
		{
			if (!Rule->bMajorRule)
				return false;
		}
		return true;
	}
}

void ATankedGameModeBase::CreateUIElementsForRules_Implementation()
{
	if (!ObjectiveUIWidget)
		return;
	
	//create UI and initialise
	ObjectiveUIWidgetREF = CreateWidget<UObjectiveUIWidget, UWorld*>(GetWorld(), ObjectiveUIWidget.Get());
	ObjectiveUIWidgetREF->InitRules(ActiveRules);
	ObjectiveUIWidgetREF->AddToViewport();
}

void ATankedGameModeBase::OnEndTimerComplete_Implementation()
{
	//end game
	GetWorld()->GetTimerManager().ClearTimer(EndGameTimerHandle);
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, true);
}

void ATankedGameModeBase::EndGame()
{
	//begin timer to end game
	GetWorld()->GetTimerManager().SetTimer(EndGameTimerHandle, this, &ATankedGameModeBase::OnEndTimerComplete, 0.2f, false);
}

void ATankedGameModeBase::OnRuleCompleted(int RuleID, bool Successful)
{
	if (CheckRules(RuleID, Successful))
		EndGame();
}