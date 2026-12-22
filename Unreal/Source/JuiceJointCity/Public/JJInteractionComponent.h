#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "JJInteractionComponent.generated.h"

UCLASS(ClassGroup=(City), meta=(BlueprintSpawnableComponent))
class JUICEJOINTCITY_API UJJInteractionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UJJInteractionComponent();
    UFUNCTION(BlueprintCallable, Category="City|Interaction")
    void TryInteract();

protected:
    UFUNCTION(Server, Reliable)
    void ServerInteract(AActor* Target);
};