// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputMappingContext.h"
#include "TankController.generated.h"

class ATank;
class UMainUIWidget;
/**
 * 
 */
UCLASS(Abstract)
class BLASTER_API ATankController : public APlayerController
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputMappingContext> MappingContext;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> ForwardAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> TurnAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> FireAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> JumpAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> VacuumAction;
	
	//UI Setup variables
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = UserInterface)
	TSubclassOf<UMainUIWidget> MainUI;
	UPROPERTY(VisibleAnywhere, category = UserInterface)
	TObjectPtr<UMainUIWidget> MainUIRef;
	
private:
	void OnForward(const FInputActionInstance& Instance);
	void OnTurn(const FInputActionInstance& Instance);
	void OnFire(const FInputActionInstance& Instance);
	void OnJump(const FInputActionInstance& Instance);
	void OnVacuum(const FInputActionInstance& Instance);
	
protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;
	
private:
	ATank* TankREF;
};
