// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lava.generated.h"

UCLASS(Abstract)
class BLASTER_API ALava : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALava();
	
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	//public functions
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	UFUNCTION(BlueprintNativeEvent)
	void TakeDamage();
	
	UFUNCTION(BlueprintNativeEvent)
	void StopDamage();
	
	//public variables
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseDamage = 0.9f;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float WaitToStopDamage = 0.2f;
	
	//private variables
private:
	TObjectPtr<AActor> DamagedActor;
	
	FTimerHandle TakeDamageTimerHandle;
	FTimerHandle StopDamageTimerHandle;
};
