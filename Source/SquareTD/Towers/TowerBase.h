// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TowerBase.generated.h"

class UTowerTargetComponent;
class UTowerAttackComponent;

UCLASS()
class SQUARETD_API ATowerBase : public AActor
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerCost")
	int32 GoldCost = 50;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerCost")
	int32 WoodCost = 0;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerStat")
	float AttackRange = 500.0f;	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerStat")
	float BaseAttackDamage = 10.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerStat")
	float BaseAttackSpeed = 10.0f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerStat")
	float BaseUpgradeCost = 50.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerUpgrade")
	float DamageUpgradeMultiplier = 1.5f;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerUpgrade")
	float SpeedUpgradeMultiplier = 1.5f;	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TowerUpgrade")
	float CostUpgradeMultiplier = 1.5f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TowerUpgrade")
	int32 CurrentLevel = 1;
	
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<UStaticMeshComponent> TowerMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<UTowerAttackComponent> TowerAttackComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<UTowerTargetComponent> TowerTargetComponent;
	
public:	
	// Sets default values for this actor's properties
	ATowerBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
