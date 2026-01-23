#include "PathLoopActor.h"
#include "Components/SceneComponent.h"

APathLoopActor::APathLoopActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void APathLoopActor::BeginPlay()
{
	Super::BeginPlay();	
	RefreshWaypoints();
}

int32 APathLoopActor::GetWaypointCount() const
{
	return Waypoints.Num();
}

FVector APathLoopActor::GetWaypointLocation(int32 Index) const
{
	const int32 Count = Waypoints.Num();
	if (Count <= 0)
	{
		return GetActorLocation();
	}
	
	while (Index >= Count)
	{
		Index -= Count;
	}	

	USceneComponent* WP = Waypoints[Index].Get();
	return WP ? WP->GetComponentLocation() : GetActorLocation();
}

void APathLoopActor::RefreshWaypoints()
{
	Waypoints.Reset();
	
	TArray<USceneComponent*> ChildComponents;
	Root->GetChildrenComponents(false, ChildComponents);
	
	ChildComponents.Sort([](const USceneComponent& A, const USceneComponent& B)
	{
		return A.GetName() < B.GetName();
	});

	for (USceneComponent* Child : ChildComponents)
	{
		Waypoints.Add(Child);
	}
}
