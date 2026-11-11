// Fill out your copyright notice in the Description page of Project Settings.


#include "EncountersUIWidget.h"

#include "EncounterManagerSubsystem.h"
#include "Components/TextBlock.h"


void UEncountersUIWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	//add to encounter manager
	if (UWorld* World = GetWorld())
	{
		UEncounterManagerSubsystem* SubSystem = World->GetSubsystem<UEncounterManagerSubsystem>();
		SubSystem->OnEncounterStarted.AddUniqueDynamic(this, &UEncountersUIWidget::OnEncounterStarted);
		SubSystem->OnEncounterEnded.AddUniqueDynamic(this, &UEncountersUIWidget::OnEncounterEnded);
		SubSystem->OnTargetCountUpdated.AddUniqueDynamic(this, &UEncountersUIWidget::OnTargetCountUpdated);
	}
}

void UEncountersUIWidget::OnEncounterStarted(int TotalTargets)
{
	TotalTargetsUI = TotalTargets;

	T_TextBlock->SetText(FText::FromString(FString::Printf(TEXT("Encounter: %d/%d"), TotalTargets, TotalTargetsUI)));
	SetVisibility(ESlateVisibility::Visible);
}

void UEncountersUIWidget::OnTargetCountUpdated(int TargetCount)
{
	T_TextBlock->SetText(FText::FromString(FString::Printf(TEXT("Encounter: %d/%d"), TargetCount, TotalTargetsUI)));
}

void UEncountersUIWidget::OnEncounterEnded()
{
	T_TextBlock->SetText(FText::FromString("Encounter Completed!"));
	GetWorld()->GetTimerManager().SetTimer(TextDisappearsTimerHandle, this, &UEncountersUIWidget::TextDisappears, 1);
}

void UEncountersUIWidget::TextDisappears()
{
	SetVisibility(ESlateVisibility::Collapsed);
}
