// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "BoxTrigger.generated.h"

class UInputable;

UCLASS(Abstract)
class BLASTER_API ABoxTrigger : public ATriggerBox
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABoxTrigger();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//public variables
public:
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	int EncounterID = -1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UInputable> InputableInterface;
	
	//private variables
private:
	bool bHasOverlapped = false;
	
	//public functions
public:
	UFUNCTION()
	void OnEncounterTriggered(AActor* OverlappedActor, AActor* OtherActor);
};
