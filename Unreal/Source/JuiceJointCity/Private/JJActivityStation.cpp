#include "JJActivityStation.h"
#include "JJActivityDefinition.h"
#include "JJCityCharacter.h"
#include "JJActivityComponent.h"
#include "Components/BoxComponent.h"

AJJActivityStation::AJJActivityStation()
{
    bReplicates = true;
    SetReplicateMovement(false);
    InteractionBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBounds"));
    RootComponent = InteractionBounds;
    InteractionBounds->SetBoxExtent(FVector(140.0f, 140.0f, 120.0f));
    InteractionBounds->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionBounds->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionBounds->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

bool AJJActivityStation::CanStartActivity() const
{
    if (!HasAuthority() || !GetWorld()) return false;
    return GetWorld()->GetTimeSeconds() - LastStartedServerTime >= CooldownSeconds;
}

void AJJActivityStation::MarkActivityStarted()
{
    if (HasAuthority() && GetWorld()) LastStartedServerTime = GetWorld()->GetTimeSeconds();
}

void AJJActivityStation::Interact_Implementation(AJJCityCharacter* InteractingCharacter)
{
    if (InteractingCharacter && InteractingCharacter->GetActivityComponent())
    {
        InteractingCharacter->GetActivityComponent()->StartActivity(this);
    }
}