// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"

#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"

// Sets default values
ATank::ATank()
{
 	_capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Component"));
 	RootComponent = _capsule;
	
	_arrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Arrow Component"));
	_arrow->SetupAttachment(_capsule);
	
	_mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	_mesh->SetupAttachment(_capsule);
	
	_rotTracks = CreateDefaultSubobject<UArrowComponent>(TEXT("RotTracks"));
	_rotTracks->SetupAttachment(_capsule);
	
	_plane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plane"));
	_plane->SetupAttachment(_rotTracks);
	
	_track01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track01"));
	_track01->SetupAttachment(_rotTracks);
	
	_track02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track02"));
	_track02->SetupAttachment(_rotTracks);
	
	_springArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	_springArm->SetupAttachment(_capsule);
	
	_camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	_camera->SetupAttachment(_springArm);
	
	_tCore01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TCore01"));
	_tCore01->SetupAttachment(_capsule);
	
	_tGun01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun01"));
	_tGun01->SetupAttachment(_tCore01);
	
	_w1 = CreateDefaultSubobject<UArrowComponent>(TEXT("W1"));
	_w1->SetupAttachment(_tGun01);
	
	_w2 = CreateDefaultSubobject<UArrowComponent>(TEXT("W2"));
	_w2->SetupAttachment(_tGun01);
	
	_tGun02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun02"));
	_tGun02->SetupAttachment(_tCore01);
	
	_w3 = CreateDefaultSubobject<UArrowComponent>(TEXT("W3"));
	_w3->SetupAttachment(_tGun02);
	
	_w4 = CreateDefaultSubobject<UArrowComponent>(TEXT("W4"));
	_w4->SetupAttachment(_tGun02);
}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

