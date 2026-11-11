// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "Engine/DataAsset.h"
#include "InputDA.generated.h"

UCLASS(Abstract)
class BLASTER_API UInputDA : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TSoftObjectPtr<UInputAction> ForwardAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TSoftObjectPtr<UInputAction> TurnAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TSoftObjectPtr<UInputAction> FireAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TSoftObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TSoftObjectPtr<UInputAction> VacuumAction;
};
