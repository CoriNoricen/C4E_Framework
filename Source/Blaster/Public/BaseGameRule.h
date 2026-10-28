// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BaseGameRule.generated.h"

class UUserWidget;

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
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bMajorRule = false;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly)
	bool bCompleted = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UUserWidget> RuleUI;
	
	//public functions TURN PROTECTED BOTH
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable) 
	void InitRule(int ID);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void CompleteRule();
	
	//public delegates TO PROTECTED
public: 
	UPROPERTY(BlueprintAssignable)
	FRuleCompletedSignature OnRuleCompleted;
	
private:
	int RuleID = 0;
};
