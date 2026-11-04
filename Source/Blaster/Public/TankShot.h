// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseShot.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "TankShot.generated.h"

UCLASS(Abstract)
class BLASTER_API ATankShot : public ABaseShot
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATankShot();
};
