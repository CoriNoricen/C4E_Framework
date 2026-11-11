// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseEnemyTurret.h"

#include "EncounterManagerSubsystem.h"
#include "HealthComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Tank.h"
#include "TargetComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ABaseEnemyTurret::ABaseEnemyTurret()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
	BoxComponent->SetWorldScale3D(FVector(2.5f, 2.5f, 2.5f));
	BoxComponent->SetBoxExtent(FVector(15.0f, 15.0f, 30.0f));
	RootComponent = BoxComponent;
	
	BasePlate = CreateDefaultSubobject<UStaticMeshComponent>("BasePlate");
	BasePlate->SetupAttachment(BoxComponent);
	BasePlate->SetRelativeLocation(FVector(0.0f, 0.0f, -30.0f));
	BasePlate->SetGenerateOverlapEvents(false);
	
	Radius = CreateDefaultSubobject<USphereComponent>("Radius");
	Radius->SetupAttachment(BasePlate);
	Radius->SetRelativeLocation(FVector(0.0f, 0.0f, 30.0f));
	Radius->SetRelativeScale3D(FVector(7.5f, 7.5f, 7.5f));
	
	TurretSpin = CreateDefaultSubobject<UStaticMeshComponent>("TurretSpin");
	TurretSpin->SetupAttachment(BasePlate);
	TurretSpin->SetRelativeLocation(FVector(0.0f, 0.0f, 7.0f));
	
	Health = CreateDefaultSubobject<UHealthComponent>("Health");
	Target = CreateDefaultSubobject<UTargetComponent>("Target");
	
	GunShakeTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("Gun Shake Timeline"));
	
	//assign events
	Radius->OnComponentBeginOverlap.AddUniqueDynamic(this, &ABaseEnemyTurret::BeginOverlap);
	Radius->OnComponentEndOverlap.AddUniqueDynamic(this, &ABaseEnemyTurret::EndOverlap);
}

// Called when the game starts or when spawned
void ABaseEnemyTurret::BeginPlay()
{
	Super::BeginPlay();
	
	//sort health
	Health->ResetHealth();
	Health->OnDeath.AddUniqueDynamic(this, &ABaseEnemyTurret::TurretDestroyed);
	
	//set up recoil
	if (GunShakeCurve)
	{
		OnGunShaking.BindDynamic(this, &ABaseEnemyTurret::GunShakingTick);
		GunShakeTimeline->AddInterpFloat(GunShakeCurve, OnGunShaking);
	}
	
	if (UWorld* World = GetWorld())
	{
		UEncounterManagerSubsystem* SubSystem = World->GetSubsystem<UEncounterManagerSubsystem>();
		SubSystem->AddLevelEncounterActor(EncounterID, this, Target);
	}
}

// Called every frame
void ABaseEnemyTurret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!TankREF)
		return;
	
	float YawRotation = UKismetMathLibrary::RInterpTo(
		TurretSpin->GetComponentRotation(), 
		UKismetMathLibrary::FindLookAtRotation(TurretSpin->GetComponentLocation(), TankREF->GetActorLocation()),
		UGameplayStatics::GetWorldDeltaSeconds(this), 2.0f).Yaw;
	TurretSpin->SetWorldRotation(FRotator(0.0f, YawRotation, 0.0f));
}

void ABaseEnemyTurret::TurretDestroyed(AController* EnemyInstigator, AActor* EnemyCauser)
{
	if (!EnemyDeath)
		return;
	
	//spawn emitter
	UGameplayStatics::SpawnEmitterAtLocation(this, EnemyDeath, GetActorLocation());
	
	//destroy 
	Destroy();
}

void ABaseEnemyTurret::BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//set tank reference
	if (TankREF == nullptr)
		TankREF = UGameplayStatics::GetActorOfClass(this, TankREFClass);
	
	if (OtherActor != TankREF)
		return;
	
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ABaseEnemyTurret::Fire, FireRate, true);
}

void ABaseEnemyTurret::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(this, FireTimerHandle);
	TankREF = nullptr;
}

void ABaseEnemyTurret::GunShake_Implementation()
{
	//To be overridden in children
}

void ABaseEnemyTurret::GunShakingTick_Implementation(float value)
{
	//To be overridden in children
}

void ABaseEnemyTurret::Fire()
{
	//Put additional functionality in children here
	TurretFireVFX(TankREF);
	GunShake();
}

