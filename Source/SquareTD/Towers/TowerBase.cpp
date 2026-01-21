// Fill out your copyright notice in the Description page of Project Settings.


#include "TowerBase.h"

#include "TowerAttackComponent.h"
#include "TowerTargetComponent.h"

// Sets default values
ATowerBase::ATowerBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<UStaticMeshComponent>("Root");
	SetRootComponent(Root);
	
	TowerMesh = CreateDefaultSubobject<UStaticMeshComponent>("TowerMesh");
	TowerMesh->SetupAttachment(Root);
	
	TowerAttackComponent = CreateDefaultSubobject<UTowerAttackComponent>("TowerAttackComponent");
	TowerTargetComponent = CreateDefaultSubobject<UTowerTargetComponent>("TowerTargetComponent");
}

// Called when the game starts or when spawned
void ATowerBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATowerBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

