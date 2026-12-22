#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "JJCityPlayerController.generated.h"

class UJJSettingsWidget;
class UJJCitySettingsSaveGame;

UCLASS()
class JUICEJOINTCITY_API AJJCityPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void OnPossess(APawn* InPawn) override;

    void ToggleSettingsMenu();
    void SetSettingsMenuOpen(bool bOpen);
    void SetLookSensitivity(float Sensitivity);
    void SetInvertLookY(bool bInvertY);
    float GetLookSensitivity() const;
    bool GetInvertLookY() const;

private:
    UPROPERTY()
    TObjectPtr<UJJSettingsWidget> SettingsWidget;

    UPROPERTY()
    TObjectPtr<UJJCitySettingsSaveGame> LocalSettings;

    void LoadLocalSettings();
    void SaveLocalSettings();
    void ApplyLocalSettings();
};