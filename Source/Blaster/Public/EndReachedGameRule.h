// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameRule.h"
#include "EndReachedGameRule.generated.h"


class AEndPoint;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UEndReachedGameRule : public UBaseGameRule
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEndReachedGameRule();
	
	//private
private:
	TObjectPtr<AEndPoint> EndPoint;
	
public:
	//inheritance
	virtual void InitRule_Implementation(int ID) override;
	
	UFUNCTION()
	void OnEndReached();
};
