// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CustomMouseUIWidget.generated.h"

class UImage;

UCLASS(Abstract)
class BLASTER_API UCustomMouseUIWidget : public UUserWidget
{
	GENERATED_BODY()
	
	//User Interface objects
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_47;
};
