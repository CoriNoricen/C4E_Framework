// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RuleUIWidget.h"
#include "EncountersUIWidget.generated.h"

UCLASS(Abstract)
class BLASTER_API UEncountersUIWidget : public URuleUIWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	
	//private variables
private:
	int TotalTargetsUI = 0;
	FTimerHandle TextDisappearsTimerHandle;
	
	//public functions
public:
	UFUNCTION()
	void OnEncounterStarted(int TotalTargets);
	
	UFUNCTION()
	void OnTargetCountUpdated(int TargetCount);
	
	UFUNCTION()
	void OnEncounterEnded();
	
	//private functions
private:
	void TextDisappears();	
};
