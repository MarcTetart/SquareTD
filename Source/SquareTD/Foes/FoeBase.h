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
	AFoeBase();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// === Components ===
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	// === Movement tuning ===
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	float MoveSpeed = 250.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement")
	float ArrivalRadius = 25.f;

	// === Path ===
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Path")
	TObjectPtr<APathLoopActor> Path;

private:
	// === Path state ===
	int32 CurrentWaypointIndex = 0;
	FVector CurrentTarget = FVector::ZeroVector;

	// === Movement logic ===	
	void MoveTowardsTarget(float DeltaTime);
	void AdvanceWaypoint();

	bool HasReachedTarget(const FVector& ToTarget) const;
	void FaceTarget(const FVector& Direction);
};
