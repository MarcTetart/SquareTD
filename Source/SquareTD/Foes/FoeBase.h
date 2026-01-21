// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FoeBase.generated.h"

UCLASS()
class SQUARETD_API AFoeBase : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stats")
	float HealthPointBase = 100;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stats")
	float MoveSpeedBase = 50;
private:
	UPROPERTY()
	int32 CurrentWaypointIndex;
	UPROPERTY()
	TArray<FVector> Waypoints;
	// maybe a spline who tell to the foe which way he can take and then a movement component
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> FoeMesh;
	
	
public:	
	// Sets default values for this actor's properties
	AFoeBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
