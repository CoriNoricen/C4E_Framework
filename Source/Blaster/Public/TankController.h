// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TankController.generated.h"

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
	TObjectPtr<UInputAction> ForwardAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TObjectPtr<UInputAction> TurnAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TObjectPtr<UInputAction> FireAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = Input)
	TObjectPtr<UInputAction> VacuumAction;
	
	//public variables
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, category = UserInterface)
	TSubclassOf<UMainUIWidget> MainUI;

	//private variables
private:
	TObjectPtr<UMainUIWidget> MainUIRef;
	
	void OnForward(const FInputActionInstance& Instance);
	void OnTurn(const FInputActionInstance& Instance);
	void OnFire(const FInputActionInstance& Instance);
	void OnJump(const FInputActionInstance& Instance);
	void OnVacuum(const FInputActionInstance& Instance);
	
	ATank* TankREF;
	
	//protected variables
protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;
};
