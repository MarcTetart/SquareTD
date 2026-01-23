// Fill out your copyright notice in the Description page of Project Settings.


#include "FoeBase.h"


// Sets default values
AFoeBase::AFoeBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;	
	FoeMesh = CreateDefaultSubobject<UStaticMeshComponent>("FoeMesh");

}

// Called when the game starts or when spawned
void AFoeBase::BeginPlay()
{
	Super::BeginPlay();
	Init();
	
}

// Called every frame
void AFoeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFoeBase::Init()
{
	CheckingPath();
	GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &AFoeBase::MoveStep, 1.f / 30.f, true);
}

void AFoeBase::CheckingPath()
{
	if (!Path)
	{
		UE_LOG(LogTemp, Warning, TEXT("Path is NULL"));
	}
}

void AFoeBase::AdvanceWaypoint()
{
}

void AFoeBase::MoveStep()
{
}

