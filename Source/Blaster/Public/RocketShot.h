// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseShot.h"
#include "RocketShot.generated.h"

class UCascadeParticleSystemComponent;

UCLASS(Abstract)
class BLASTER_API ARocketShot : public ABaseShot
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARocketShot();
	
	//components of body
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCascadeParticleSystemComponent> RocketBase;
	
	virtual void SphereBeginOverlap_Implementation(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult &SweepResult) override;
};