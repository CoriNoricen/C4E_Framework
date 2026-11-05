// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TargetComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTargetDestroyedSignature);

UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UTargetComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UTargetComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	//public variables
public:
	UPROPERTY(BlueprintCallable, BlueprintAssignable)
	FTargetDestroyedSignature OnTargetDestroyed;
	
	//public functions
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void ActivateTarget();
	
	UFUNCTION()
	void OnOwnerDestroyed(AActor* DestroyedActor);
};
