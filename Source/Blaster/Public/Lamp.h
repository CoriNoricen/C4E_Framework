// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lamp.generated.h"

class UPointLightComponent;

UCLASS()
class BLASTER_API ALamp : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALamp();
	
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UPointLightComponent> PointLight;
};
