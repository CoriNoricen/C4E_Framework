// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ObjectiveUIWidget.generated.h"

class UBaseGameRule;
class UVerticalBox;

UCLASS(Abstract)
class BLASTER_API UObjectiveUIWidget : public UUserWidget
{
	GENERATED_BODY()
	
	//User Interface objects
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> ObjectivesPanel;
	
	//public functions
public:
	UFUNCTION(Blueprintable)
	void InitRules(TArray<UBaseGameRule*> ActiveRules);
};
