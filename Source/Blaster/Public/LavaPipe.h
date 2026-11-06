// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LavaPipe.generated.h"

class URectLightComponent;

UCLASS(Abstract)
class BLASTER_API ALavaPipe : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALavaPipe();
	
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<URectLightComponent> RectLight;
};
