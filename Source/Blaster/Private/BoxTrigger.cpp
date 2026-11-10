// Fill out your copyright notice in the Description page of Project Settings.


#include "BoxTrigger.h"

#include "EncounterManagerSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Inputable.h"


// Sets default values
ABoxTrigger::ABoxTrigger()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ABoxTrigger::BeginPlay()
{
	Super::BeginPlay();
	
	this->OnActorBeginOverlap.AddUniqueDynamic(this, &ABoxTrigger::OnEncounterTriggered);
	
	//add to encounter manager
	if (UWorld* World = GetWorld())
	{
		UEncounterManagerSubsystem* SubSystem = World->GetSubsystem<UEncounterManagerSubsystem>();
		SubSystem->AddEncounterTrigger(EncounterID, this);
	}
}

void ABoxTrigger::OnEncounterTriggered(AActor* OverlappedActor, AActor* OtherActor)
{
	//less computational power so goes first
	if (bHasOverlapped)
 		return;
	
	if (!UKismetSystemLibrary::DoesImplementInterface(OtherActor, UInputable::StaticClass()))
		return;
	
	//update respawn
	bHasOverlapped = true;
	IInputable::Execute_IUpdateRespawn(OtherActor, OverlappedActor->GetActorLocation());
}

