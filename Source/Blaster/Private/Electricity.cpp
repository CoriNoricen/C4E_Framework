// Fill out your copyright notice in the Description page of Project Settings.


#include "Electricity.h"

#include "NiagaraComponent.h"
#include "Components/BoxComponent.h"


// Sets default values
AElectricity::AElectricity()
{
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
	RootComponent = BoxComponent;
	BoxComponent->SetBoxExtent(FVector(32, 60, 250));
	BoxComponent->SetVisibility(false);
	
	Lightning = CreateDefaultSubobject<UNiagaraComponent>("Lightning");
	Lightning->SetupAttachment(RootComponent);
	
	LightningBurst = CreateDefaultSubobject<UNiagaraComponent>("LightningBurst");
	LightningBurst->SetupAttachment(RootComponent);
}
