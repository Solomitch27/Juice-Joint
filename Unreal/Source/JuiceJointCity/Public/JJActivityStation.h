#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "JJInteractable.h"
#include "JJActivityStation.generated.h"

class UBoxComponent;
class UJJActivityDefinition;
class AJJCityCharacter;

UCLASS(Blueprintable)
class JUICEJOINTCITY_API AJJActivityStation : public AActor, public IJJInteractable
{
    GENERATED_BODY()

public:
    AJJActivityStation();
    virtual void Interact_Implementation(AJJCityCharacter* InteractingCharacter) override;

    UFUNCTION(BlueprintPure, Category="Activity")
    UJJActivityDefinition* GetActivityDefinition() const { return ActivityDefinition; }

    UFUNCTION(BlueprintPure, Category="Activity")
    bool CanStartActivity() const;

    void MarkActivityStarted();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Activity")
    TObjectPtr<UBoxComponent> InteractionBounds;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Activity")
    TObjectPtr<UJJActivityDefinition> ActivityDefinition;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Activity", meta=(ClampMin="0.0"))
    float CooldownSeconds = 15.0f;

    double LastStartedServerTime = -100000.0;
};