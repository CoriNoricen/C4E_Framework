// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RuleUIWidget.generated.h"

class UTextBlock;

UCLASS()
class BLASTER_API URuleUIWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	
	//User Interface objects
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> T_TextBlock;
};
