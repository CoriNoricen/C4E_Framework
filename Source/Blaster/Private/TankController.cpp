// Fill out your copyright notice in the Description page of Project Settings.


#include "TankController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Inputable.h"
#include "InputDA.h"
#include "MainUIWidget.h"
#include "Tank.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/KismetSystemLibrary.h"

void ATankController::OnForward(const FInputActionInstance& Instance)
{
	if (UKismetSystemLibrary::DoesImplementInterface(GetPawn(), UInputable::StaticClass()))
	{
		//move forward
		IInputable::Execute_IMove(GetPawn(), Instance.GetValue().Get<float>());
	}
}

void ATankController::OnTurn(const FInputActionInstance& Instance)
{
	if (GetPawn()->Implements<UInputable>())
	{
		//turn
		IInputable::Execute_ITurn(GetPawn(), Instance.GetValue().Get<float>());
	}
}

void ATankController::OnFire(const FInputActionInstance& Instance)
{
	if (GetPawn()->GetClass()->ImplementsInterface(UInputable::StaticClass()))
	{
		//fire primary
		IInputable::Execute_IPrimaryAction(GetPawn(), Instance.GetValue().Get<bool>());
	}
}

void ATankController::OnJump(const FInputActionInstance& Instance)
{
	if (GetPawn()->GetClass()->ImplementsInterface(UInputable::StaticClass()))
	{
		//jump
		IInputable::Execute_IJump(GetPawn(), Instance.GetValue().Get<bool>());
	}
}

void ATankController::OnVacuum(const FInputActionInstance& Instance)
{
	if (GetPawn()->GetClass()->ImplementsInterface(UInputable::StaticClass()))
	{
		//fire secondary
		IInputable::Execute_ISecondaryAction(GetPawn(), Instance.GetValue().Get<bool>());
	}
}

void ATankController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	//return if no pawn
	if (!InPawn)
	{
		UE_LOG(LogTemp, Error, TEXT("Nothing to possess, skipping input mapping"));
		return;
	}
	
	//apply mapping context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (MappingContext)
		{
			Subsystem->ClearAllMappings();
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}
	
	//create mainUI
	if (MainUI)
	{
		MainUIRef = CreateWidget<UMainUIWidget, ATankController*>(this, MainUI.Get());
		MainUIRef->AddToViewport();
		if (ATank* Tank = Cast<ATank>(InPawn))
		{
			TankREF = Tank;
			Tank->OnHealthUpdated.AddUniqueDynamic(MainUIRef, &UMainUIWidget::UpdateHealthBar);
		}
	}
	
	//allow cursor to be seen
	SetShowMouseCursor(true);
}

void ATankController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	//bind actions
	if (UEnhancedInputComponent* PEI = Cast<UEnhancedInputComponent>(InputComponent))
	{
		PEI->BindAction(InputActions->ForwardAction.LoadSynchronous(), ETriggerEvent::Triggered, this, &ATankController::OnForward);
		PEI->BindAction(InputActions->TurnAction.LoadSynchronous(), ETriggerEvent::Triggered, this, &ATankController::OnTurn);
		PEI->BindAction(InputActions->FireAction.LoadSynchronous(), ETriggerEvent::Triggered, this, &ATankController::OnFire);
		PEI->BindAction(InputActions->JumpAction.LoadSynchronous(), ETriggerEvent::Started, this, &ATankController::OnJump);
		PEI->BindAction(InputActions->VacuumAction.LoadSynchronous(), ETriggerEvent::Started, this, &ATankController::OnVacuum);
	}
}
