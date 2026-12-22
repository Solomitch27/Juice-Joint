#include "JJInteractionComponent.h"
#include "JJInteractable.h"
#include "JJCityCharacter.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"

UJJInteractionComponent::UJJInteractionComponent()
{
    SetIsReplicatedByDefault(true);
    PrimaryComponentTick.bCanEverTick = false;
}

void UJJInteractionComponent::TryInteract()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character || !GetWorld()) return;

    FVector ViewLocation;
    FRotator ViewRotation;
    Character->GetActorEyesViewPoint(ViewLocation, ViewRotation);

    FHitResult Hit;
    const FVector End = ViewLocation + ViewRotation.Vector() * 350.0f;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(CityInteract), false, Character);
    if (GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, End, ECC_Visibility, Params))
    {
        if (Hit.GetActor() && Hit.GetActor()->GetClass()->ImplementsInterface(UJJInteractable::StaticClass()))
        {
            ServerInteract(Hit.GetActor());
        }
    }
}

void UJJInteractionComponent::ServerInteract_Implementation(AActor* Target)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (!Character || !IsValid(Target) || !Target->GetClass()->ImplementsInterface(UJJInteractable::StaticClass())) return;
    if (FVector::DistSquared(Character->GetActorLocation(), Target->GetActorLocation()) > FMath::Square(450.0f)) return;

    FVector ViewLocation;
    FRotator ViewRotation;
    Character->GetActorEyesViewPoint(ViewLocation, ViewRotation);
    FHitResult VisibilityHit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ServerCityInteract), false, Character);
    if (!GetWorld()->LineTraceSingleByChannel(VisibilityHit, ViewLocation, Target->GetActorLocation(), ECC_Visibility, Params)) return;
    if (VisibilityHit.GetActor() != Target) return;

    IJJInteractable::Execute_Interact(Target, Cast<AJJCityCharacter>(Character));
}