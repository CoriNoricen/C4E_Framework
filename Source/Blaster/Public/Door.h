// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "Components/TimelineComponent.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

class UTimelineComponent;
class URectLightComponent;

UCLASS()
class BLASTER_API ADoor : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADoor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//components of body
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> DoorMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<URectLightComponent> DoorLightOne;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<URectLightComponent> DoorLightTwo;
	
	//public variables
	//ReadWrite for puzzle Reasons
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DoorOpenOffset;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	int NumButtons = 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UTimelineComponent> DoorTimeline;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCurveFloat> DoorCurve;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	int EncounterID = -1;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	bool bEncounterAtStart = false;
	
	//private variables
private:
	FVector DoorClosedPosition;
	bool bIsOpen = false;
	int CurrentNumButtons = 0;
	
	FOnTimelineFloat OnDoorMoving;
	
	//public functions
public:
	UFUNCTION(BlueprintCallable)
	void DoorNumChange(bool bIsIncreasing);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OpenDoor();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void CloseDoor();
	
	UFUNCTION()
	void DoorMovingTick(float value);
	
	//inheritance
	UFUNCTION()
	virtual void IInteract_Implementation(APawn* InteractorPawn, bool bIsPressed) override;
};
