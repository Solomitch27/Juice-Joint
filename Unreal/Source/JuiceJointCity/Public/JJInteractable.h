#pragma once
#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "JJInteractable.generated.h"

class AJJCityCharacter;

UINTERFACE(BlueprintType)
class UJJInteractable : public UInterface
{
    GENERATED_BODY()
};

class JUICEJOINTCITY_API IJJInteractable
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="City|Interaction")
    void Interact(AJJCityCharacter* InteractingCharacter);
};