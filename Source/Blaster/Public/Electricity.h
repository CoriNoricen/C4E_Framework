// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Electricity.generated.h"

class UNiagaraComponent;
class UBoxComponent;

UCLASS(Abstract)
class BLASTER_API AElectricity : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AElectricity();
	
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UBoxComponent> BoxComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UNiagaraComponent> Lightning;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UNiagaraComponent> LightningBurst;
};
