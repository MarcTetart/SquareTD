#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PathLoopActor.generated.h"

class USceneComponent;

UCLASS()
class SQUARETD_API APathLoopActor : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<USceneComponent> Root;
private:	
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Waypoints;
	
public:
	APathLoopActor();	
	UFUNCTION(BlueprintPure, Category="Path")
	int32 GetWaypointCount() const;	
	UFUNCTION(BlueprintPure, Category="Path")
	FVector GetWaypointLocation(int32 Index) const;	
protected:
	virtual void BeginPlay() override;	
private:
	void RefreshWaypoints();
};
