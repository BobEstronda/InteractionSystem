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


#include "InteractableComponent.h"

#include "InteractionSubsystem.h"
#include "TimerManager.h"
#include "UObject/UnrealType.h"

DEFINE_LOG_CATEGORY_STATIC(LogInteractionIO, Log, All);

UInteractableComponent::UInteractableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UInteractableComponent::BeginPlay()
{
	Super::BeginPlay();

    if (UWorld* World = GetWorld())
    {
        if (UInteractionSubsystem* InteractionSubsystem = World->GetSubsystem<UInteractionSubsystem>())
        {
            InteractionSubsystem->RegisterInteractable(this);
        }
    }
}

void UInteractableComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (UWorld* World = GetWorld())
    {
        if (UInteractionSubsystem* InteractionSubsystem = World->GetSubsystem<UInteractionSubsystem>())
        {
            InteractionSubsystem->UnregisterInteractable(this);
        }
    }

	Super::EndPlay(EndPlayReason);
}

void UInteractableComponent::SetRelevance(const bool bRelevant)
{
    if (bRelevant == bIsRelevant) return;

    bIsRelevant = bRelevant;

    OnInteractionStateChanged.Broadcast(bIsRelevant);
}

FVector UInteractableComponent::GetInteractionLocation() const
{
    if (GetOwner())
    {
        return GetOwner()->GetActorLocation();
    }

    return FVector::ZeroVector;
}

void UInteractableComponent::OnEntryRelevanceRange_Implementation(AActor* InteractingActor)
{
    OnRelevanceRange.Broadcast(InteractingActor);
}

void UInteractableComponent::OnVisibleArea_Implementation(const bool bIsVisible)
{
    OnVisible.Broadcast(bIsVisible);
}

void UInteractableComponent::OnBestInteractable_Implementation(const bool bIsBest)
{
    OnBest.Broadcast(bIsBest);
}

void UInteractableComponent::OnInteract_Implementation(AActor* InteractingActor)
{
    OnInteraction.Broadcast(InteractingActor);
}

void UInteractableComponent::OnReceivedOverlap_Implementation(AActor* InteractingActor)
{
    if (bIsOverlapping) return;

    bIsOverlapping = true;
    OnOverlap.Broadcast(InteractingActor);
}

void UInteractableComponent::OnReceivedEndOverlap_Implementation(AActor* InteractingActor)
{
    if (!bIsOverlapping) return;

    bIsOverlapping = false;
    OnEndOverlap.Broadcast(InteractingActor);
}
