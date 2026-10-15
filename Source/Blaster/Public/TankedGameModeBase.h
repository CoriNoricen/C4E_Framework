// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameRule.h"
#include "GameFramework/GameModeBase.h"
#include "TankedGameModeBase.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class BLASTER_API ATankedGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TObjectPtr<UBaseGameRule>> ActiveRules;
	
private:
	FTimerHandle EndGameTimerHandle;
	
public:
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnRuleCompleted(int ruleID, bool successful);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void EndGame();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void RegisterGameRules();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool CheckRules(int ruleID, bool successful);
	
	UFUNCTION(BlueprintNativeEvent)
	void CreateUIElementsForRules();
	
public:
	UFUNCTION(BlueprintNativeEvent)
	void OnEndTimerComplete();
};
