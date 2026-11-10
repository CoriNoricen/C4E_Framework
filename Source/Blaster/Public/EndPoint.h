// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "EndPoint.generated.h"

class USphereComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndReachedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndActivatedSignature);

UCLASS(Abstract)
class BLASTER_API AEndPoint : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEndPoint();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//components of body
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USphereComponent> Sphere;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UStaticMeshComponent> StaticMesh;
	
	//public variables
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly)
	bool bAutoActivate = true;
	
	//delegates
	UPROPERTY(BlueprintAssignable)
	FOnEndReachedSignature OnEndReached;
	
	UPROPERTY(BlueprintAssignable)
	FOnEndActivatedSignature OnEndActivated;
	
	//public functions
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	//inherited functions
	virtual void IInteract_Implementation(APawn* InteractorPawn, bool bIsPressed) override;
};
