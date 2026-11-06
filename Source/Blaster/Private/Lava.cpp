// Fill out your copyright notice in the Description page of Project Settings.


#include "Lava.h"

#include "MovieSceneSequenceID.h"
#include "NiagaraDataInterfaceEmitterBinding.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
ALava::ALava()
{
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>("StaticMesh");
	StaticMesh->Mobility = EComponentMobility::Static;
	RootComponent = StaticMesh;
	
	StaticMesh->OnComponentBeginOverlap.AddUniqueDynamic(this, &ALava::BeginOverlap);
	StaticMesh->OnComponentEndOverlap.AddUniqueDynamic(this, &ALava::EndOverlap);
}

void ALava::BeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	DamagedActor = OtherActor;
	//take damage looping
	GetWorldTimerManager().SetTimer(TakeDamageTimerHandle, this, &ALava::TakeDamage, 0.2f, true);
}

void ALava::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	//delay before stopping damage
	GetWorldTimerManager().SetTimer(StopDamageTimerHandle, this, &ALava::StopDamage, WaitToStopDamage);
}

void ALava::TakeDamage_Implementation()
{
	UGameplayStatics::ApplyDamage(DamagedActor, BaseDamage, nullptr, this, nullptr);
}

void ALava::StopDamage_Implementation()
{
	UKismetSystemLibrary::K2_ClearAndInvalidateTimerHandle(GetWorld(), TakeDamageTimerHandle);
	StopDamageTimerHandle.Invalidate();
}
