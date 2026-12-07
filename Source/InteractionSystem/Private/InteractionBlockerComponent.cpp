// Copyright 2025 Alessandro Cristoffer

// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at

// http://www.apache.org/licenses/LICENSE-2.0

// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.


#include "InteractionBlockerComponent.h"
#include "InteractionSubsystem.h"
#include "Engine/World.h"
#include "Engine/HitResult.h"
#include "Components/PrimitiveComponent.h"
#include "CollisionQueryParams.h"

UInteractionBlockerComponent::UInteractionBlockerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bWantsInitializeComponent = true;
}

void UInteractionBlockerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		if (UInteractionSubsystem* Subsystem = World->GetSubsystem<UInteractionSubsystem>())
		{
			Subsystem->RegisterBlocker(this);
		}
	}
}

void UInteractionBlockerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		if (UInteractionSubsystem* Subsystem = World->GetSubsystem<UInteractionSubsystem>())
		{
			Subsystem->UnregisterBlocker(this);
		}
	}

	Super::EndPlay(EndPlayReason);
}

FBoxSphereBounds UInteractionBlockerComponent::GetBlockerBounds() const
{
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return FBoxSphereBounds(FVector::ZeroVector, FVector(1.f, 1.f, 1.f), 1.f);
	}

	FBoxSphereBounds Bounds;
	if (bUseFullActorBounds)
	{
		Bounds = Owner->GetComponentsBoundingBox();
	}
	else if (Owner->GetRootComponent())
	{
		Bounds = Owner->GetRootComponent()->Bounds;
	}
	else
	{
		Bounds = FBoxSphereBounds(Owner->GetActorLocation(), FVector(1.f, 1.f, 1.f), 1.f);
	}

	if (BoundsPadding != 0.f)
	{
		Bounds = FBoxSphereBounds(Bounds.Origin, Bounds.BoxExtent + FVector(BoundsPadding), Bounds.SphereRadius + BoundsPadding);
	}

	return Bounds;
}

bool UInteractionBlockerComponent::DoesSegmentBlock(const FVector& Start, const FVector& End, FHitResult* OutHit) const
{
	if (OcclusionMode == EInteractionBlockerOcclusionMode::Bounds)
	{
		return true;
	}

	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return false;
	}

	TArray<UPrimitiveComponent*, TInlineAllocator<8>> Primitives;
	if (bTraceAllPrimitives)
	{
		Owner->GetComponents<UPrimitiveComponent>(Primitives);
	}
	else if (UPrimitiveComponent* RootPrimitive = Cast<UPrimitiveComponent>(Owner->GetRootComponent()))
	{
		Primitives.Add(RootPrimitive);
	}

	static const FName TraceTag(TEXT("InteractionOcclusion"));
	FCollisionQueryParams Params(TraceTag, OcclusionMode == EInteractionBlockerOcclusionMode::ComplexCollision);
	Params.bReturnPhysicalMaterial = false;

	bool bHasTraceablePrimitive = false;
	FHitResult Hit;
	for (UPrimitiveComponent* Primitive : Primitives)
	{
		if (!Primitive || !Primitive->IsQueryCollisionEnabled())
		{
			continue;
		}
		bHasTraceablePrimitive = true;

		if (Primitive->LineTraceComponent(Hit, Start, End, Params))
		{
			if (OutHit)
			{
				*OutHit = Hit;
			}
			return true;
		}
	}

	return !bHasTraceablePrimitive && bFallbackToBoundsIfNoCollision;
}

void UInteractionBlockerComponent::RefreshBounds()
{
	if (UWorld* World = GetWorld())
	{
		if (UInteractionSubsystem* Subsystem = World->GetSubsystem<UInteractionSubsystem>())
		{
			Subsystem->UpdateBlockerBounds(this);
		}
	}
}
