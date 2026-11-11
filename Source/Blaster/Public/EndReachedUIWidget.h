// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RuleUIWidget.h"
#include "EndReachedUIWidget.generated.h"

class AEndPoint;

UCLASS(Abstract)
class BLASTER_API UEndReachedUIWidget : public URuleUIWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	
	//public variables
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<AEndPoint> EndPointClass;
	
	//private variables
private:
	TObjectPtr<AEndPoint> EndPoint;
	int TotalTargets = 0;
	
	//public functions
public:
	UFUNCTION()
	void OnEndActivated();
};
