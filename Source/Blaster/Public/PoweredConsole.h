// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PoweredConsole.generated.h"

class URectLightComponent;

UCLASS(Abstract)
class BLASTER_API APoweredConsole : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APoweredConsole();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//components of body
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<URectLightComponent> RectLight;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UMaterialInstance* ConsolePowerMaterial;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<AActor*> ActorArray;
	
	//private variables
private:
	bool bIsPressed = false;
	TSubclassOf<AActor> ProjectileCheck;
	
public:
	UFUNCTION(BlueprintNativeEvent, BluePrintCallable)
	void OnStaticMeshBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ConsolePowerOn();
};
