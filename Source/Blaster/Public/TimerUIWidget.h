// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RuleUIWidget.h"
#include "TimerUIWidget.generated.h"

class UTimerGameRule;

UCLASS(Abstract)
class BLASTER_API UTimerUIWidget : public URuleUIWidget
{
	GENERATED_BODY()
	
	//inheritance
protected:
	virtual void NativeConstruct() override;
	
	//public variables
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UTimerGameRule> TimerGameRuleClass;
	
	//private variables
private:
	TObjectPtr<UTimerGameRule> TimerRule;
	
	//public functions
public:
	UFUNCTION()
	void OnTimerStarted();
	
	UFUNCTION()
	void OnTimerTicked(float TimeRemaining);
	
	UFUNCTION()
	void OnTimerEnded();
	
	//private functions
private:
	void UpdateText(float Seconds);
};
