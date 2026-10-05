// Fill out your copyright notice in the Description page of Project Settings.


#include "MyFirstActor.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AMyFirstActor::AMyFirstActor()
{
 	_collider = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = _collider;
	
	_staticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	_staticMesh->SetupAttachment(_collider);
}

