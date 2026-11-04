// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseGameRule.h"
#include "Blueprint/UserWidget.h"

// Sets default values for this component's properties
UBaseGameRule::UBaseGameRule() { }

void UBaseGameRule::CompleteRule_Implementation()
{
	bCompleted = true;
	
	//broadcast delegate
	OnRuleCompleted.Broadcast(RuleID, bCompleted);
}

void UBaseGameRule::InitRule_Implementation(int ID)
{
	//set ID
	RuleID = ID;
}


