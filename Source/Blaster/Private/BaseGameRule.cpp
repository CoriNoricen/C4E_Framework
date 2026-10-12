// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseGameRule.h"


// Sets default values for this component's properties
UBaseGameRule::UBaseGameRule()
{
	
}

void UBaseGameRule::CompleteRule_Implementation()
{
	OnRuleCompleted.Broadcast(ruleID, bCompleted);
}

void UBaseGameRule::UpdateRuleConditions_Implementation()
{
	
}

void UBaseGameRule::InitRule_Implementation(int ID)
{
	ruleID = ID;
}

