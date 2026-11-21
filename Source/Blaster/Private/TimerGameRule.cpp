// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerGameRule.h"

#include "TimerUIWidget.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values for this component's properties
UTimerGameRule::UTimerGameRule()
{
}

void UTimerGameRule::InitRule_Implementation(int ID)
{
	Super::InitRule_Implementation(ID);
	
	//start timers
	GetWorld()->GetTimerManager().SetTimer(TimerEndedTimerHandle, this, &UTimerGameRule::TimerEnded, TimerLength);
	GetWorld()->GetTimerManager().SetTimer(TimerCheckTimerHandle, this, &UTimerGameRule::TimerCheck, 1, true);
	OnTimerStarted.ExecuteIfBound();
}

void UTimerGameRule::TimerCheck_Implementation()
{
	//tick down every second
	float TimeRemaining = UKismetSystemLibrary::K2_GetTimerRemainingTimeHandle(this, TimerEndedTimerHandle);
	if (TimeRemaining > 0)
		OnTimerTicked.ExecuteIfBound(TimeRemaining);
}

void UTimerGameRule::TimerEnded_Implementation()
{
	//end timer and call complete rule
	UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, TimerCheckTimerHandle);
	OnTimerCompleted.ExecuteIfBound();
	CompleteRule();
}

void UTimerGameRule::ChangeTimerValue(float SecondsToChange, bool bIsDeducting)
{
	if (bIsDeducting)
		SecondsToChange *= -1;

	if (float TimeRemaining = UKismetSystemLibrary::K2_GetTimerRemainingTimeHandle(this, TimerEndedTimerHandle); TimeRemaining > 0)
	{
		GetWorld()->GetTimerManager().SetTimer(TimerEndedTimerHandle, this, &UTimerGameRule::TimerEnded, TimeRemaining + SecondsToChange);
	}
}

