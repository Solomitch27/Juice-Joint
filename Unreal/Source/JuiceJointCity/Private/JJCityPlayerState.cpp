#include "JJCityPlayerState.h"
#include "Net/UnrealNetwork.h"

AJJCityPlayerState::AJJCityPlayerState()
{
    bReplicates = true;
}

void AJJCityPlayerState::AwardActivity(int64 CashCents, int32 Reputation, int32 DrivingXP, int32 FitnessXP, int32 SocialXP, int32 PerformanceXP)
{
    if (!HasAuthority()) return;
    WalletCents = FMath::Max<int64>(0, WalletCents + CashCents);
    CityReputation = FMath::Max(0, CityReputation + Reputation);
    DrivingSkill = FMath::Clamp(DrivingSkill + FMath::Max(0, DrivingXP), 1, 100);
    FitnessSkill = FMath::Clamp(FitnessSkill + FMath::Max(0, FitnessXP), 1, 100);
    SocialSkill = FMath::Clamp(SocialSkill + FMath::Max(0, SocialXP), 1, 100);
    PerformanceSkill = FMath::Clamp(PerformanceSkill + FMath::Max(0, PerformanceXP), 1, 100);
    OnProfileChanged.Broadcast();
}

void AJJCityPlayerState::OnRep_ProfileChanged()
{
    OnProfileChanged.Broadcast();
}

void AJJCityPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AJJCityPlayerState, WalletCents);
    DOREPLIFETIME(AJJCityPlayerState, CityReputation);
    DOREPLIFETIME(AJJCityPlayerState, DrivingSkill);
    DOREPLIFETIME(AJJCityPlayerState, FitnessSkill);
    DOREPLIFETIME(AJJCityPlayerState, SocialSkill);
    DOREPLIFETIME(AJJCityPlayerState, PerformanceSkill);
}