#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "JJCityGameState.generated.h"

UCLASS()
class JUICEJOINTCITY_API AJJCityGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_CityEvent, Category="City|Events")
    FText ActiveCityEvent;

    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_CityEvent, Category="City|Events")
    float CityEventEndServerTime = 0.0f;

    UFUNCTION(BlueprintCallable, Category="City|Events")
    void SetCityEvent(const FText& EventName, float DurationSeconds);

protected:
    UFUNCTION()
    void OnRep_CityEvent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};