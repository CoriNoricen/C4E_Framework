// Fill out your copyright notice in the Description page of Project Settings.


#include "EndReachedGameRule.h"

#include "EndPoint.h"
#include "EndReachedUIWidget.h"
#include "Kismet/GameplayStatics.h"


// Sets default values for this component's properties
UEndReachedGameRule::UEndReachedGameRule()
{
}

void UEndReachedGameRule::InitRule_Implementation(int ID)
{
	Super::InitRule_Implementation(ID);
	
	EndPoint = Cast<AEndPoint>(UGameplayStatics::GetActorOfClass(this, AEndPoint::StaticClass()));
	
	if (EndPoint)
	{
		EndPoint->OnEndReached.AddUniqueDynamic(this, &UEndReachedGameRule::OnEndReached);
	}
}

void UEndReachedGameRule::OnEndReached()
{
	CompleteRule();
}

