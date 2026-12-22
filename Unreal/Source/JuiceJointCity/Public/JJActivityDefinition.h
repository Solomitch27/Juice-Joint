#pragma once
#include "CoreMinimal.h"
#include "Engine/PrimaryDataAsset.h"
#include "JJActivityDefinition.generated.h"

UENUM(BlueprintType)
enum class EJJSkillCategory : uint8
{
    None,
    Driving,
    Fitness,
    Social,
    Performance
};

UCLASS(BlueprintType)
class JUICEJOINTCITY_API UJJActivityDefinition : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Activity")
    FName ActivityId;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Activity")
    FText DisplayName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Activity", meta=(MultiLine=true))
    FText Description;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Rewards")
    int32 BaseRewardCents = 250;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Rewards")
    int32 ReputationReward = 5;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Progression")
    EJJSkillCategory SkillCategory = EJJSkillCategory::None;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Progression")
    int32 SkillXPReward = 1;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Rules", meta=(ClampMin="0.0"))
    float MinimumDurationSeconds = 3.0f;
};