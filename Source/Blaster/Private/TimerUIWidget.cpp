// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerUIWidget.h"

#include "TimerGameRule.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetTextLibrary.h"

void UTimerUIWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	//find timer game rule
	TObjectPtr<UTimerGameRule> TimerGameRule = Cast<UTimerGameRule>(UGameplayStatics::GetGameMode(this)->GetComponentByClass(TimerGameRuleClass));
	if (!TimerGameRule)
		RemoveFromParent();
	
	//bind to timer game rule
	TimerRule = TimerGameRule;
	TimerRule->OnTimerStarted.AddUniqueDynamic(this, &UTimerUIWidget::OnTimerStarted);
	TimerRule->OnTimerTicked.AddUniqueDynamic(this, &UTimerUIWidget::OnTimerTicked);
	TimerRule->OnTimerCompleted.AddUniqueDynamic(this, &UTimerUIWidget::OnTimerEnded);
	
	//set visibility and start timer
	SetVisibility(ESlateVisibility::HitTestInvisible);
	OnTimerStarted();
}

void UTimerUIWidget::OnTimerStarted()
{
	UpdateText(TimerRule->TimerLength);
}

void UTimerUIWidget::OnTimerTicked(float TimeRemaining)
{
	UpdateText(UKismetMathLibrary::Round(TimeRemaining));
}

void UTimerUIWidget::OnTimerEnded()
{
	UpdateText(0);
}

void UTimerUIWidget::UpdateText(float Seconds)
{
	T_TextBlock->SetText(UKismetTextLibrary::AsTimespan_Timespan(UKismetMathLibrary::FromSeconds(Seconds)));
}
