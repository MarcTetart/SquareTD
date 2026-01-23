// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FoeBase.generated.h"

class APathLoopActor;

UCLASS()
class SQUARETD_API AFoeBase : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stats")
	float HealthPointBase = 100;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stats")
	float MoveSpeedBase = 250;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stats")
	float AcceptWaypointRadius = 25;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> FoeMesh;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mesh")
	TObjectPtr<APathLoopActor> Path;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Path")
	int32 CurrentWaypointIndex;
	
public:	
	AFoeBase();
	FTimerHandle MoveTimerHandle;
protected:	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	void Init();
	void CheckingPath();
	void MoveStep();
	void AdvanceWaypoint();	
};
