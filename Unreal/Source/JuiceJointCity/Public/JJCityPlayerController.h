#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "JJCityPlayerController.generated.h"

class UJJSettingsWidget;

UCLASS()
class JUICEJOINTCITY_API AJJCityPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

    void ToggleSettingsMenu();
    void SetSettingsMenuOpen(bool bOpen);

private:
    UPROPERTY()
    TObjectPtr<UJJSettingsWidget> SettingsWidget;
};