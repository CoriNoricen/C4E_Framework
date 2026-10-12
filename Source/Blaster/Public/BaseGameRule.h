// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ActorComponent.h"
#include "BaseGameRule.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRuleCompletedSignature, int, ID, bool, bSuccessful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRuleUpdatedSignature);

UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UBaseGameRule : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UBaseGameRule();

	//public variables
public: 
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int ruleID = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCompleted = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bMajorRule = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class UUserWidget> ruleUI;
	
public: 
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void InitRule(int ID);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void UpdateRuleConditions();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void CompleteRule();
	
	//public delegates
public: 
	UPROPERTY(BlueprintCallable, BlueprintAssignable)
	FRuleCompletedSignature OnRuleCompleted;
	
	UPROPERTY(BlueprintCallable, BlueprintAssignable)
	FRuleUpdatedSignature OnRuleUpdated;
};
