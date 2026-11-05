// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TankedGameModeBase.generated.h"

class UObjectiveUIWidget;
class UMainUIWidget;
class UBaseGameRule;

UCLASS(Abstract)
class BLASTER_API ATankedGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
	//public variables
public:
	UPROPERTY(BlueprintReadWrite)
	TArray<TObjectPtr<UBaseGameRule>> ActiveRules;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UObjectiveUIWidget> ObjectiveUIWidget;
	
	//private variables
private:
	FTimerHandle EndGameTimerHandle;
	TObjectPtr<UObjectiveUIWidget> ObjectiveUIWidgetREF;
	
	//public functions
public:
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintNativeEvent)
	void RegisterGameRules();
	virtual void RegisterGameRules_Implementation();
	
	UFUNCTION(BlueprintPure = false)
	bool CheckRules(int RuleID, bool Successful) const;
	
	UFUNCTION(BlueprintNativeEvent)
	void CreateUIElementsForRules();
	
	UFUNCTION(BlueprintNativeEvent)
	void OnEndTimerComplete();
	
	UFUNCTION(BlueprintCallable)
	void EndGame();
	
	UFUNCTION()
	void OnRuleCompleted(int RuleID, bool Successful);
};
