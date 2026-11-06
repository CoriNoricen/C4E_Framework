// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"

#include "BaseShot.h"
#include "TankShot.h"
#include "LightningShot.h"
#include "Electricity.h"
#include "CascadeParticleSystemComponent.h"
#include "HealthComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Camera/CameraComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ATank::ATank()
{
	RootComponent->SetRelativeScale3D(FVector(2.0f, 2.0f, 2.0f));
	GetCapsuleComponent()->SetCapsuleHalfHeight(25.23f);
	GetCapsuleComponent()->SetCapsuleRadius(20);
	
	RotTracks = CreateDefaultSubobject<UArrowComponent>(TEXT("RotTracks"));
	RotTracks->SetupAttachment(RootComponent);
	
	Plane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plane"));
	Plane->SetupAttachment(RotTracks);
	Plane->SetRelativeLocation(FVector(40.0f, 0.0f, 0.0f));
	Plane->SetRelativeRotation(FRotator(0.0f, 90.0f, 0.0f));
	Plane->SetRelativeScale3D(FVector(0.25f, 0.25f, 0.25f));
	
	//spring arm
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RotTracks);
	SpringArm->SetRelativeRotation(FRotator(-70.0f, 0.0f, 0.0f));
	SpringArm->TargetArmLength = 750.0f;
	SpringArm->bDoCollisionTest = true;
	SpringArm->bEnableCameraLag = true;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	
	Track01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track01"));
	Track01->SetupAttachment(RotTracks);
	Track01->SetRelativeLocation(FVector(0.0f, 10.0f, -20.0f));
	
	Treads = CreateDefaultSubobject<UCascadeParticleSystemComponent>(TEXT("Treads"));
	Treads->SetupAttachment(Track01);
	Treads->SetComponentTickEnabled(false);
	
	Track02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track02"));
	Track02->SetupAttachment(RotTracks);
	Track02->SetRelativeLocation(FVector(0.0f, -10.0f, -20.0f));
	
	Treads1 = CreateDefaultSubobject<UCascadeParticleSystemComponent>(TEXT("Treads1"));
	Treads1->SetupAttachment(Track02);
	Treads1->SetComponentTickEnabled(false);
	
	TCore01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TCore01"));
	TCore01->SetupAttachment(RootComponent);
	
	TGun01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun01"));
	TGun01->SetupAttachment(TCore01);
	TGun01->SetRelativeLocation(FVector(0.0f, 15.0f, 0.0f));
	
	W1 = CreateDefaultSubobject<UArrowComponent>(TEXT("W1"));
	W1->SetupAttachment(TGun01);
	W1->SetRelativeLocation(FVector(34.0f, 0.0f, 5.5f));
	W1->ArrowColor = FColor(255.0f, 255.0f, 0.0f);
	W1->ArrowLength = 0.5f;
	
	W2 = CreateDefaultSubobject<UArrowComponent>(TEXT("W2"));
	W2->SetupAttachment(TGun01);
	W2->SetRelativeLocation(FVector(34.0f, 0.0f, -5.5f));
	W2->ArrowColor = FColor(255.0f, 255.0f, 0.0f);
	W2->ArrowLength = 0.5f;
	
	TGun02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun02"));
	TGun02->SetupAttachment(TCore01);
	TGun02->SetRelativeLocation(FVector(0.0f, -15.0f, 0.0f));
	
	W3 = CreateDefaultSubobject<UArrowComponent>(TEXT("W3"));
	W3->SetupAttachment(TGun02);
	W3->SetRelativeLocation(FVector(34.0f, 0.0f, 5.5f));
	W3->ArrowColor = FColor(255.0f, 255.0f, 0.0f);
	W3->ArrowLength = 0.5f;
	
	W4 = CreateDefaultSubobject<UArrowComponent>(TEXT("W4"));
	W4->SetupAttachment(TGun02);
	W4->SetRelativeLocation(FVector(34.0f, 0.0f, -5.5f));
	W4->ArrowColor = FColor(255.0f, 255.0f, 0.0f);
	W4->ArrowLength = 0.5f;
	
	HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
	HealthComp->MaxHealth = 20.0f;
	
	Gun1Recoil = CreateDefaultSubobject<UTimelineComponent>(TEXT("Gun1 Timeline"));
	Gun2Recoil = CreateDefaultSubobject<UTimelineComponent>(TEXT("Gun2 Timeline"));
	
	FiringPoints.Add(W1); FiringPoints.Add(W3); FiringPoints.Add(W2); FiringPoints.Add(W4);
}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();
	
	//set up initial tank values
	SetRespawnPoint(false, FVector(0.0f, 0.0f, 0.0f));
	HealthComp->ResetHealth();
	
	//add delegates
	HealthComp->OnDeath.AddUniqueDynamic(this, &ATank::TankDestroyed);
	HealthComp->OnHealthModified.AddUniqueDynamic(this, &ATank::HealthChangedHandler);
	
	//set up recoil
	if (RecoilCurve)
	{
		OnGun1Update.BindDynamic(this, &ATank::Gun1Tick);
		Gun1Recoil->AddInterpFloat(RecoilCurve, OnGun1Update);
		
		OnGun2Update.BindDynamic(this, &ATank::Gun2Tick);
		Gun2Recoil->AddInterpFloat(RecoilCurve, OnGun2Update);
	}
	
	//set electric array
	UGameplayStatics::GetAllActorsOfClass(this, Electricity, ElectricArray);
}

// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//set up rotation
	ETraceTypeQuery TraceType = UEngineTypes::ConvertToTraceType(ECollisionChannel::ECC_Visibility);
	FHitResult HitResult;
	GetLocalViewingPlayerController()->GetHitResultUnderCursorByChannel(TraceType, true, HitResult);

	FVector NewVector = FVector(HitResult.Location.X, HitResult.Location.Y, TCore01->GetComponentLocation().Z);
	FRotator NewRotation = UKismetMathLibrary::FindLookAtRotation(TCore01->GetComponentLocation(), NewVector);

	TCore01->SetWorldRotation(NewRotation);
}

void ATank::IMove_Implementation(float InputValue)
{
	FVector WorldDirection = UKismetMathLibrary::Conv_RotatorToVector(RotTracks->GetComponentRotation()) * InputValue;
	APawn::AddMovementInput(WorldDirection, 0.5f, false);
}

void ATank::ITurn_Implementation(float InputValue)
{
	RotTracks->AddRelativeRotation(FRotator(0.0f, InputValue * 1.25f, 0.0f));
}

void ATank::IPrimaryAction_Implementation(bool bPressed)
{
	if (!bPressed || HealthComp->IsDead())
		return;
	
	if (bHasFiredPrimary)
		return;
	
	bHasFiredPrimary = true;
	
	FireProjectileFromTurret(TankShot);
	
	//reset fire timer
	GetWorldTimerManager().SetTimer(ResetPrimaryFireTimerHandle, this, &ATank::ResetPrimaryFire, 0.2f);
}

void ATank::ISecondaryAction_Implementation(bool bPressed)
{
	if (!bPressed || HealthComp->IsDead())
		return;
	
	//fire or charge depending
	if (bSecondaryShotCharged)
		FireSecondary();
	else
		Charge();
}

void ATank::IJump_Implementation(bool bPressed)
{
	ACharacter::Jump();
}

void ATank::IUpdateRespawn_Implementation(FVector NewRespawn)
{
	SetRespawnPoint(false, NewRespawn);
}

void ATank::FireSecondary_Implementation()
{
	//prevents it happening multiple times at once
	if (bHasFiredSecondary)
		return;
	
	//almost instant 
	bHasFiredSecondary = true;
	ResetCharge();
	bSecondaryShotCharged = false;
	
	//fire projectile from turret
	FireProjectileFromTurret(ElectricityShot);
}

void ATank::Charge_Implementation()
{
	//spawn system attached
	UNiagaraFunctionLibrary::SpawnSystemAttached(LightningBeam, TCore01, FName("LightningBeam"), 
		FVector(0.0f, 0.0f, 0.0f), FRotator(0.0f, 0.0f, 0.0f), EAttachLocation::KeepRelativeOffset, true);

	//Line trace to see if you have hit electricity
	FVector StartLocation = TCore01->GetComponentLocation();
	FVector EndLocation = TCore01->GetComponentLocation() + TCore01->GetForwardVector() * 500;
	TArray<AActor*> ActorsToIgnore = { this };
	UKismetSystemLibrary::LineTraceSingle(this, StartLocation, EndLocation, UEngineTypes::ConvertToTraceType(ECC_Visibility), 
		false, ActorsToIgnore, EDrawDebugTrace::None, OutHit, true);
	
	if (!OutHit.IsValidBlockingHit())
		return;
	
	//find proof electric array has been charged
	for (AActor* OutActor : ElectricArray)
	{
		if (OutActor == OutHit.GetActor() && !bHasChargedSecondary)
		{
			bHasChargedSecondary = true;
			bSecondaryShotCharged = true;
			
			ResetSecondaryFire();
			break;
		}
	}
}

void ATank::TankDestroyed_Implementation(AController* DestroyedInstigator, AActor* DestroyedCauser)
{
	if (RespawnTimerHandle.IsValid())
		return;
	
	GetCharacterMovement()->DisableMovement();
	RootComponent->SetVisibility(false, true);
	
	//Spawn Emitter next
	UGameplayStatics::SpawnEmitterAtLocation(this, Dead, GetActorLocation(), FRotator(0.0f, 0.0f, 0.0f));
	
	//respawn
	GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &ATank::Respawn, RespawnTime);
}

void ATank::Respawn()
{
	SetActorLocation(RestartPoint);
	HealthComp->ResetHealth();
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	RootComponent->SetVisibility(true, true);
	RespawnTimerHandle.Invalidate();
}

void ATank::SetRespawnPoint(bool UsingOwnPlace, FVector RespawnPoint)
{
	if (UsingOwnPlace)
		RestartPoint = FVector(GetActorLocation().X, GetActorLocation().Y, GetActorLocation().Z + 50.0f);
	else
		RestartPoint = RespawnPoint;
}

void ATank::FireProjectile(UArrowComponent* FiringPoint, TSubclassOf<ABaseShot> Projectile)
{
	if (!Projectile)
		return;
	
	//fire projectile (also set up parameters)
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParameters.Instigator = this;
	FVector SpawnLocation = FiringPoint->GetComponentLocation();
	FRotator SpawnRotation = FiringPoint->GetComponentRotation();
	GetWorld()->SpawnActor(Projectile, &SpawnLocation, &SpawnRotation, SpawnParameters);
	
	//spawn emitter
	if (ShotBase)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ShotBase, SpawnLocation, SpawnRotation);
	}
}

void ATank::ResetPrimaryFire()
{
	bHasFiredPrimary = false;
}

void ATank::ResetSecondaryFire()
{
	bHasFiredSecondary = false;
}

void ATank::ResetCharge()
{
	bHasChargedSecondary = false;
}

void ATank::HealthChangedHandler(bool bPositive, float newHealth, float healthDelta, float healthRatio)
{
	OnHealthUpdated.Broadcast(healthRatio);
}

void ATank::Gun1Tick(float value)
{
	TGun01->SetRelativeLocation(FVector(value, 15.0f, 0.0f));
}

void ATank::Gun2Tick(float value)
{
	TGun02->SetRelativeLocation(FVector(value, -15.0f, 0.0f));
}

void ATank::FireProjectileFromTurret(TSubclassOf<ABaseShot> Projectile)
{
	//fires projectile
	FireProjectile(FiringPoints[ArrowTracker], Projectile);
	
	//gun recoil
	if (ArrowTracker % 2 == 0)
		Gun1Recoil->PlayFromStart();
	else
		Gun2Recoil->PlayFromStart();
	
	//find next shooting location
	ArrowTracker++;
	if (ArrowTracker == 4)
		ArrowTracker = 0;
}
