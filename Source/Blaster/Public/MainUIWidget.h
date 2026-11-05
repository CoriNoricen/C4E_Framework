// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainUIWidget.generated.h"

class UProgressBar;

UCLASS(Abstract)
class BLASTER_API UMainUIWidget : public UUserWidget
{
	GENERATED_BODY()
	
	//User Interface objects
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;
	
	//public functions
public:
	UFUNCTION(Blueprintable)
	void UpdateHealthBar(float newHealthRatio);
};
