#include "JJActivityComponent.h"
#include "JJActivityStation.h"
#include "JJActivityDefinition.h"
#include "JJCityCharacter.h"
#include "JJCityPlayerState.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"

UJJActivityComponent::UJJActivityComponent()
{
    SetIsReplicatedByDefault(true);
    PrimaryComponentTick.bCanEverTick = false;
}

void UJJActivityComponent::StartActivity(AJJActivityStation* Station)
{
    if (IsValid(Station)) ServerStartActivity(Station);
}

void UJJActivityComponent::SubmitActivityScore(int32 Score)
{
    if (bActivityActive) ServerFinishActivity(FMath::Clamp(Score, 0, 100));
}

void UJJActivityComponent::ServerStartActivity_Implementation(AJJActivityStation* Station)
{
    AJJCityCharacter* Character = Cast<AJJCityCharacter>(GetOwner());
    if (!Character || !IsValid(Station) || ActiveDefinition || !Station->GetActivityDefinition() || !GetWorld()) return;
    if (FVector::DistSquared(Character->GetActorLocation(), Station->GetActorLocation()) > FMath::Square(450.0f)) return;
    if (!Station->CanStartActivity()) return;

    FVector ViewLocation;
    FRotator ViewRotation;
    Character->GetActorEyesViewPoint(ViewLocation, ViewRotation);
    FHitResult VisibilityHit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ServerActivityStart), false, Character);
    if (!GetWorld()->LineTraceSingleByChannel(VisibilityHit, ViewLocation, Station->GetActorLocation(), ECC_Visibility, Params)) return;
    if (VisibilityHit.GetActor() != Station) return;

    Station->MarkActivityStarted();
    ActiveStation = Station;
    ActiveDefinition = Station->GetActivityDefinition();
    ActivityStartedAt = GetWorld()->GetTimeSeconds();
    ClientBeginActivity(ActiveDefinition);
}

void UJJActivityComponent::ServerFinishActivity_Implementation(int32 Score)
{
    if (!ActiveDefinition || !ActiveStation || !GetWorld()) return;
    const float Elapsed = static_cast<float>(GetWorld()->GetTimeSeconds() - ActivityStartedAt);
    if (Elapsed < ActiveDefinition->MinimumDurationSeconds) return;

    const int32 SafeScore = FMath::Clamp(Score, 0, 100);
    const float QualityMultiplier = 0.5f + (static_cast<float>(SafeScore) / 100.0f);
    const int32 Cash = FMath::Max(0, FMath::RoundToInt(ActiveDefinition->BaseRewardCents * QualityMultiplier));
    const int32 Rep = SafeScore >= 80 ? FMath::RoundToInt(ActiveDefinition->ReputationReward * 1.5f) : ActiveDefinition->ReputationReward;
    int32 DrivingXP = 0, FitnessXP = 0, SocialXP = 0, PerformanceXP = 0;
    const int32 XP = SafeScore >= 60 ? FMath::Max(0, ActiveDefinition->SkillXPReward) : 0;

    switch (ActiveDefinition->SkillCategory)
    {
        case EJJSkillCategory::Driving: DrivingXP = XP; break;
        case EJJSkillCategory::Fitness: FitnessXP = XP; break;
        case EJJSkillCategory::Social: SocialXP = XP; break;
        case EJJSkillCategory::Performance: PerformanceXP = XP; break;
        default: break;
    }

    if (AJJCityCharacter* Character = Cast<AJJCityCharacter>(GetOwner()))
    {
        if (AJJCityPlayerState* Profile = Character->GetPlayerState<AJJCityPlayerState>())
        {
            Profile->AwardActivity(Cash, Rep, DrivingXP, FitnessXP, SocialXP, PerformanceXP);
        }
    }

    ClientFinishActivity(true, Cash, Rep, SafeScore);
    ActiveStation = nullptr;
    ActiveDefinition = nullptr;
    ActivityStartedAt = 0.0;
}

void UJJActivityComponent::ClientBeginActivity_Implementation(UJJActivityDefinition* Definition)
{
    bActivityActive = IsValid(Definition);
    if (bActivityActive) OnActivityStarted.Broadcast(Definition);
}

void UJJActivityComponent::ClientFinishActivity_Implementation(bool bSuccess, int32 CashCents, int32 Reputation, int32 Score)
{
    bActivityActive = false;
    OnActivityResult.Broadcast(bSuccess, CashCents, Reputation, Score);
}