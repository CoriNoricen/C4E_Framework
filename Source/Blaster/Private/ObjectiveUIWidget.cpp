// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectiveUIWidget.h"

#include "BaseGameRule.h"
#include "Components/VerticalBox.h"
#include "Kismet/KismetSystemLibrary.h"

void UObjectiveUIWidget::InitRules(TArray<UBaseGameRule*> ActiveRules)
{
	for (UBaseGameRule*& Rule : ActiveRules)
	{
		if (UKismetSystemLibrary::IsValidClass(Rule->RuleUI))
		{
			TObjectPtr<UUserWidget> ChildWidget = CreateWidget<UUserWidget, UWorld*>(GetWorld(), Rule->RuleUI);
			ObjectivesPanel->AddChildToVerticalBox(ChildWidget);
		}
	}
}
