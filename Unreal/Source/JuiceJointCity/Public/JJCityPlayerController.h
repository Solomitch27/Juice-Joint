#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "JJCityPlayerController.generated.h"

class UJJSettingsWidget;
class UJJCitySettingsSaveGame;
struct FInputKeyParams;

UCLASS()
class JUICEJOINTCITY_API AJJCityPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void OnPossess(APawn* InPawn) override;
    virtual void AcknowledgePossession(APawn* P) override;
    virtual bool InputKey(const FInputKeyParams& Params) override;
    virtual bool InputAxis(FKey Key, float Delta, float DeltaTime, int32 NumSamples, bool bGamepad) override;
    virtual bool InputTouch(uint32 Handle, ETouchType::Type Type, const FVector2D& TouchLocation, float Force, FDateTime DeviceTimestamp, uint32 TouchpadIndex) override;

    void ToggleSettingsMenu();
    void SetSettingsMenuOpen(bool bOpen);
    void SetLookSensitivity(float Sensitivity);
    void SetInvertLookY(bool bInvertY);
    void TouchJumpPressed();
    void TouchJumpReleased();
    void TouchSprintPressed();
    void TouchSprintReleased();
    void TouchInteract();
    float GetLookSensitivity() const;
    bool GetInvertLookY() const;

private:
    enum class EJJActiveInputDevice : uint8
    {
        KeyboardMouse,
        Gamepad,
        Touch
    };

    void SetActiveInputDevice(EJJActiveInputDevice Device);
    bool IsTouchInputActive() const;
    EJJActiveInputDevice ActiveInputDevice = EJJActiveInputDevice::KeyboardMouse;

    UPROPERTY()
    TObjectPtr<UJJSettingsWidget> SettingsWidget;

    UPROPERTY()
    TObjectPtr<UJJCitySettingsSaveGame> LocalSettings;

    void LoadLocalSettings();
    void SaveLocalSettings();
    void ApplyLocalSettings();
};