// Fill out your copyright notice in the Description page of Project Settings.


#include "EndReachedUIWidget.h"

#include "BaseGameRule.h"
#include "Kismet/GameplayStatics.h"
#include "EndPoint.h"
#include "EndReachedGameRule.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameModeBase.h"

void UEndReachedUIWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	TObjectPtr<AEndPoint> EndActor = Cast<AEndPoint>(UGameplayStatics::GetActorOfClass(GetWorld(), EndPointClass));
	
	if (EndActor)
		EndPoint = EndActor;
	else
	{
		RemoveFromParent();
		return;
	}
	
	//CHANGE TO END REACHED RULE ONCE CONVERTED --------------------------------------------------------------------------------------------------
	if (!UGameplayStatics::GetGameMode(this)->GetComponentByClass(UEndReachedGameRule::StaticClass()))
	{
		RemoveFromParent();
		return;
	}
	
	T_TextBlock->SetText(FText::FromString("Find the Exit!"));
	
	if (EndPoint->bAutoActivate)
		SetVisibility(ESlateVisibility::HitTestInvisible);
	else
	{
		SetVisibility(ESlateVisibility::Collapsed);
		EndPoint->OnEndActivated.AddUniqueDynamic(this, &UEndReachedUIWidget::OnEndActivated);
	}
}

void UEndReachedUIWidget::OnEndActivated()
{
	SetVisibility(ESlateVisibility::HitTestInvisible);
}
