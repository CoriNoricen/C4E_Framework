// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelButton.generated.h"

class USphereComponent;
class UPointLightComponent;

UCLASS()
class BLASTER_API ALevelButton : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALevelButton();
	
	//components of body
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> CylinderMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> Sphere;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UPointLightComponent> PointLight;

	//public variables
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	TArray<TObjectPtr<AActor>> LinkedActors;
	
	UPROPERTY(EditDefaultsOnly, category = ButtonMaterials)
	TObjectPtr<UMaterialInterface> ActiveMaterial;
	
	UPROPERTY(EditDefaultsOnly, category = ButtonMaterials)
	TObjectPtr<UMaterialInterface> InactiveMaterial;
	
	//private variables
private:
	bool bIsPressed = false;
	
	//public functions
public:
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	UFUNCTION(BlueprintCallable)
	void ButtonPressed();
	
	UFUNCTION(BlueprintCallable)
	void ButtonReset();
};
