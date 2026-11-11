// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameRule.h"
#include "TimerGameRule.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTimerStartedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTimerTickedSignature, float, TimerRemaining);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTimerCompletedSignature);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UTimerGameRule : public UBaseGameRule
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UTimerGameRule();
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	float TimerLength;
	
	//private variables
	FTimerHandle TimerEndedTimerHandle;
	FTimerHandle TimerCheckTimerHandle;
	
	FTimerStartedSignature OnTimerStarted;
	FTimerTickedSignature OnTimerTicked;
	FTimerCompletedSignature OnTimerCompleted;
	
	//inheritance
	virtual void InitRule_Implementation(int ID) override;
	
	//public functions
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TimerCheck();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void TimerEnded();
	
	UFUNCTION(BlueprintCallable)
	void ChangeTimerValue(float SecondsToChange, bool bIsDeducting = true);
};
