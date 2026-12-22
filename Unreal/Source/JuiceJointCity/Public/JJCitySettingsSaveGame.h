#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "JJCitySettingsSaveGame.generated.h"

UCLASS()
class JUICEJOINTCITY_API UJJCitySettingsSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Settings")
    float LookSensitivity = 1.0f;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Settings")
    bool bInvertLookY = false;
};