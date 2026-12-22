#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "JJCityPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FJJProfileChanged);

UCLASS()
class JUICEJOINTCITY_API AJJCityPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    AJJCityPlayerState();

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ProfileChanged, Category="City|Profile")
    int64 WalletCents = 250000;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ProfileChanged, Category="City|Profile")
    int32 CityReputation = 0;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ProfileChanged, Category="City|Skills")
    int32 DrivingSkill = 1;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ProfileChanged, Category="City|Skills")
    int32 FitnessSkill = 1;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ProfileChanged, Category="City|Skills")
    int32 SocialSkill = 1;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_ProfileChanged, Category="City|Skills")
    int32 PerformanceSkill = 1;

    UPROPERTY(BlueprintAssignable, Category="City|Profile")
    FJJProfileChanged OnProfileChanged;

    UFUNCTION(BlueprintCallable, Category="City|Profile")
    void AwardActivity(int64 CashCents, int32 Reputation, int32 DrivingXP, int32 FitnessXP, int32 SocialXP, int32 PerformanceXP);

protected:
    UFUNCTION()
    void OnRep_ProfileChanged();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};