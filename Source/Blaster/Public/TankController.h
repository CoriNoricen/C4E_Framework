// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TankController.generated.h"

class UInputDA;
struct FInputActionInstance;
class UInputAction;
class UInputMappingContext;
class ATank;
class UMainUIWidget;

UCLASS(Abstract)
class BLASTER_API ATankController : public APlayerController
{
	GENERATED_BODY()
	
	//mapping and inputs
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TObjectPtr<UInputMappingContext> MappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TObjectPtr<UInputDA> InputActions;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = UserInterface)
	TSubclassOf<UMainUIWidget> MainUI;

	//private variables
private:
	TObjectPtr<UMainUIWidget> MainUIRef;
	ATank* TankREF;	
	
	//private functions
	void OnForward(const FInputActionInstance& Instance);
	void OnTurn(const FInputActionInstance& Instance);
	void OnFire(const FInputActionInstance& Instance);
	void OnJump(const FInputActionInstance& Instance);
	void OnVacuum(const FInputActionInstance& Instance);
	
	//protected functions
protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;
};
