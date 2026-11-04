// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TankShot.h"
#include "LightningShot.generated.h"

class UNiagaraComponent;

UCLASS()
class BLASTER_API ALightningShot : public ABaseShot
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALightningShot();
	
public:
	//electricity component
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UNiagaraComponent> NiagaraComponent;
};
