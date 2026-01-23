#include "FoeBase.h"
#include "PathLoopActor.h"
#include "Engine/Engine.h"

AFoeBase::AFoeBase()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
}

void AFoeBase::BeginPlay()
{
	Super::BeginPlay();

	if (!Path)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1, 5.f, FColor::Red,
				FString::Printf(TEXT("AFoeBase '%s' has NO Path assigned"), *GetName())
			);
		}
		return;
	}

	const int32 Count = Path->GetWaypointCount();
	if (Count <= 0)
	{
		return;
	}

	CurrentWaypointIndex = 0;
	CurrentTarget = Path->GetWaypointLocation(CurrentWaypointIndex);
}

void AFoeBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	MoveTowardsTarget(DeltaTime);
}

void AFoeBase::MoveTowardsTarget(float DeltaTime)
{
	if (!Path)return;

	const FVector CurrentLocation = GetActorLocation();
	const FVector ToTarget = CurrentTarget - CurrentLocation;

	if (HasReachedTarget(ToTarget))
	{
		AdvanceWaypoint();
		return;
	}

	const FVector Direction = ToTarget.GetSafeNormal();
	FaceTarget(Direction);

	const float Step = MoveSpeed * DeltaTime;
	SetActorLocation(CurrentLocation + Direction * Step, true);
}

bool AFoeBase::HasReachedTarget(const FVector& ToTarget) const
{
	return ToTarget.SizeSquared() <= ArrivalRadius * ArrivalRadius;
}

void AFoeBase::FaceTarget(const FVector& Direction)
{
	if (Direction.IsNearlyZero())
	{
		return;
	}

	const FRotator LookAtRotation = Direction.Rotation();
	SetActorRotation(FRotator(0.f, LookAtRotation.Yaw, 0.f));
}

void AFoeBase::AdvanceWaypoint()
{
	if (!Path)return;

	const int32 Count = Path->GetWaypointCount();
	if (Count <= 0)return;

	CurrentWaypointIndex++;
	if (CurrentWaypointIndex >= Count)
	{
		CurrentWaypointIndex = 0;
	}

	CurrentTarget = Path->GetWaypointLocation(CurrentWaypointIndex);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1, 1.0f, FColor::Green,
			FString::Printf(TEXT("Next Waypoint: %d"), CurrentWaypointIndex)
		);
	}
}
