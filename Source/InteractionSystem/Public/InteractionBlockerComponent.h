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

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractionBlockerComponent.generated.h"

struct FHitResult;

// How a blocker decides whether it occludes the player -> interactable segment.
// The blocker's AABB is always used as the broadphase (octree + segment/AABB);
// the modes below only change the narrowphase run after the AABB is hit.
UENUM(BlueprintType)
enum class EInteractionBlockerOcclusionMode : uint8
{
	// Cheap, deterministic: hitting the AABB counts as blocked
	Bounds,

	// Line trace against the owner's primitive components using their simple collision
	SimpleCollision,

	// Line trace against the owner's primitive components using complex (per-poly) collision
	ComplexCollision
};

// Attach this to any actor that should occlude interactables from the player
//
// By default this is NOT a physics trace: it is a cheap, deterministic
// AABB test driven by the same octree/broadphase pattern. Set OcclusionMode to
// SimpleCollision/ComplexCollision for shapes the AABB describes poorly
// (arches, L-shaped walls, fences, ...). Only this actor's components are traced.

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class INTERACTIONSYSTEM_API UInteractionBlockerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInteractionBlockerComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	UPROPERTY(EditAnywhere, Category = "Interaction|Blocker")
	bool bUseFullActorBounds = false;

	UPROPERTY(EditAnywhere, Category = "Interaction|Blocker")
	float BoundsPadding = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Blocker")
	EInteractionBlockerOcclusionMode OcclusionMode = EInteractionBlockerOcclusionMode::Bounds;

	// Collision modes: trace every primitive on the actor instead of just the root
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Blocker", meta = (EditCondition = "OcclusionMode != EInteractionBlockerOcclusionMode::Bounds"))
	bool bTraceAllPrimitives = true;

	// Collision modes: if no traceable primitive (query collision enabled) exists, treat the AABB hit as blocking
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction|Blocker", meta = (EditCondition = "OcclusionMode != EInteractionBlockerOcclusionMode::Bounds"))
	bool bFallbackToBoundsIfNoCollision = true;

	FBoxSphereBounds GetBlockerBounds() const;

	// Narrowphase, called after the segment already hit this blocker's AABB
	bool DoesSegmentBlock(const FVector& Start, const FVector& End, FHitResult* OutHit = nullptr) const;

	// for actors that move
	UFUNCTION(BlueprintCallable, Category = "Interaction|Blocker")
	void RefreshBounds();

		
};
