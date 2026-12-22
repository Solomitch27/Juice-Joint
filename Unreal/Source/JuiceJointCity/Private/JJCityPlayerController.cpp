#include "JJCityPlayerController.h"
#include "JJSettingsWidget.h"
#include "JJCityCharacter.h"
#include "JJCitySettingsSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerInput.h"

void AJJCityPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (!IsLocalController())
    {
        return;
    }

    LoadLocalSettings();

    SettingsWidget = CreateWidget<UJJSettingsWidget>(this, UJJSettingsWidget::StaticClass());
    if (SettingsWidget)
    {
        SettingsWidget->SetOwningCityController(this);
        SettingsWidget->AddToViewport(50);
        SettingsWidget->SetSettingsValues(GetLookSensitivity(), GetInvertLookY());
        SettingsWidget->SetMenuOpen(false);
        SetActiveInputDevice(EJJActiveInputDevice::KeyboardMouse);
    }

    bShowMouseCursor = false;
    bEnableTouchEvents = true;
    bEnableClickEvents = true;
    FInputModeGameOnly GameOnly;
    SetInputMode(GameOnly);
}

void AJJCityPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (InputComponent)
    {
        InputComponent->BindAction(TEXT("Pause"), IE_Pressed, this, &AJJCityPlayerController::ToggleSettingsMenu);
    }
}

void AJJCityPlayerController::ToggleSettingsMenu()
{
    SetSettingsMenuOpen(!SettingsWidget || !SettingsWidget->IsMenuOpen());
}

void AJJCityPlayerController::SetSettingsMenuOpen(bool bOpen)
{
    if (!SettingsWidget)
    {
        return;
    }

    SettingsWidget->SetMenuOpen(bOpen);
    // Never leave a held action active behind the settings overlay. This applies
    // to touch, keyboard and controller so a held sprint/jump cannot stick.
    if (bOpen)
    {
        TouchSprintReleased();
        TouchJumpReleased();
    }
    SettingsWidget->SetTouchControlsVisible(
        !bOpen && ActiveInputDevice == EJJActiveInputDevice::Touch);
    SetIgnoreMoveInput(bOpen);
    SetIgnoreLookInput(bOpen);

    if (bOpen)
    {
        bShowMouseCursor = true;
        FInputModeGameAndUI GameAndUI;
        GameAndUI.SetHideCursorDuringCapture(false);
        SetInputMode(GameAndUI);
        SettingsWidget->FocusDefaultControl();
    }
    else
    {
        bShowMouseCursor = false;
        FInputModeGameOnly GameOnly;
        SetInputMode(GameOnly);
    }
}

void AJJCityPlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    ApplyLocalSettings();
}

void AJJCityPlayerController::AcknowledgePossession(APawn* P)
{
    Super::AcknowledgePossession(P);
    ApplyLocalSettings();
}

void AJJCityPlayerController::LoadLocalSettings()
{
    const FString SlotName = TEXT("JJCityLocalSettings");
    if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
    {
        LocalSettings = Cast<UJJCitySettingsSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
    }

    if (!LocalSettings)
    {
        LocalSettings = Cast<UJJCitySettingsSaveGame>(
            UGameplayStatics::CreateSaveGameObject(UJJCitySettingsSaveGame::StaticClass()));
    }

    ApplyLocalSettings();
}

void AJJCityPlayerController::SaveLocalSettings()
{
    if (LocalSettings)
    {
        UGameplayStatics::SaveGameToSlot(LocalSettings, TEXT("JJCityLocalSettings"), 0);
    }
}

void AJJCityPlayerController::ApplyLocalSettings()
{
    if (AJJCityCharacter* CityCharacter = Cast<AJJCityCharacter>(GetPawn()))
    {
        CityCharacter->SetLookSettings(GetLookSensitivity(), GetInvertLookY());
    }
}

float AJJCityPlayerController::GetLookSensitivity() const
{
    return LocalSettings ? FMath::Clamp(LocalSettings->LookSensitivity, 0.5f, 2.0f) : 1.0f;
}

bool AJJCityPlayerController::GetInvertLookY() const
{
    return LocalSettings ? LocalSettings->bInvertLookY : false;
}

void AJJCityPlayerController::SetLookSensitivity(float Sensitivity)
{
    if (LocalSettings)
    {
        LocalSettings->LookSensitivity = FMath::Clamp(Sensitivity, 0.5f, 2.0f);
        ApplyLocalSettings();
        SaveLocalSettings();
    }
}

void AJJCityPlayerController::SetInvertLookY(bool bInvertY)
{
    if (LocalSettings)
    {
        LocalSettings->bInvertLookY = bInvertY;
        ApplyLocalSettings();
        SaveLocalSettings();
    }
}


bool AJJCityPlayerController::InputKey(const FInputKeyParams& Params)
{
    if (Params.Key.IsTouch() || Params.Key.IsVirtual() || IsTouchInputActive())
    {
        SetActiveInputDevice(EJJActiveInputDevice::Touch);
    }
    else
    {
        SetActiveInputDevice(Params.IsGamepad()
            ? EJJActiveInputDevice::Gamepad
            : EJJActiveInputDevice::KeyboardMouse);
    }

    return Super::InputKey(Params);
}

bool AJJCityPlayerController::InputAxis(FKey Key, float Delta, float DeltaTime, int32 NumSamples, bool bGamepad)
{
    if (!FMath::IsNearlyZero(Delta))
    {
        if (Key.IsTouch() || Key.IsVirtual() || IsTouchInputActive())
        {
            SetActiveInputDevice(EJJActiveInputDevice::Touch);
        }
        else if (bGamepad || Key.IsGamepadKey())
        {
            SetActiveInputDevice(EJJActiveInputDevice::Gamepad);
        }
        else
        {
            SetActiveInputDevice(EJJActiveInputDevice::KeyboardMouse);
        }
    }

    return Super::InputAxis(Key, Delta, DeltaTime, NumSamples, bGamepad);
}

bool AJJCityPlayerController::InputTouch(
    uint32 Handle,
    ETouchType::Type Type,
    const FVector2D& TouchLocation,
    float Force,
    FDateTime DeviceTimestamp,
    uint32 TouchpadIndex)
{
    SetActiveInputDevice(EJJActiveInputDevice::Touch);
    return Super::InputTouch(Handle, Type, TouchLocation, Force, DeviceTimestamp, TouchpadIndex);
}


bool AJJCityPlayerController::IsTouchInputActive() const
{
    const ETouchIndex::Type TouchIndices[] =
    {
        ETouchIndex::Touch1,
        ETouchIndex::Touch2,
        ETouchIndex::Touch3,
        ETouchIndex::Touch4,
        ETouchIndex::Touch5
    };

    for (ETouchIndex::Type FingerIndex : TouchIndices)
    {
        float TouchX = 0.0f;
        float TouchY = 0.0f;
        bool bPressed = false;
        GetInputTouchState(FingerIndex, TouchX, TouchY, bPressed);
        if (bPressed)
        {
            return true;
        }
    }

    return false;
}

void AJJCityPlayerController::SetActiveInputDevice(EJJActiveInputDevice Device)
{
    if (!SettingsWidget)
    {
        return;
    }

    if (ActiveInputDevice == EJJActiveInputDevice::Touch && Device != EJJActiveInputDevice::Touch)
    {
        TouchSprintReleased();
        TouchJumpReleased();
    }
    ActiveInputDevice = Device;

    const bool bTouchActive = Device == EJJActiveInputDevice::Touch;
    // Action buttons disappear while settings are open; the menu chip remains
    // available on touch devices so the overlay can always be closed.
    SettingsWidget->SetTouchControlsVisible(bTouchActive && !SettingsWidget->IsMenuOpen());
    SettingsWidget->SetTouchMenuButtonVisible(bTouchActive);

    switch (Device)
    {
        case EJJActiveInputDevice::Gamepad:
            SettingsWidget->SetActiveInputLabel(FText::FromString(TEXT("ACTIVE INPUT: GAMEPAD")));
            break;
        case EJJActiveInputDevice::Touch:
            SettingsWidget->SetActiveInputLabel(FText::FromString(TEXT("ACTIVE INPUT: TOUCH")));
            break;
        default:
            SettingsWidget->SetActiveInputLabel(FText::FromString(TEXT("ACTIVE INPUT: KEYBOARD + MOUSE")));
            break;
    }
}



void AJJCityPlayerController::TouchJumpPressed()
{
    if (AJJCityCharacter* CityCharacter = Cast<AJJCityCharacter>(GetPawn()))
    {
        CityCharacter->TouchJumpPressed();
    }
}

void AJJCityPlayerController::TouchJumpReleased()
{
    if (AJJCityCharacter* CityCharacter = Cast<AJJCityCharacter>(GetPawn()))
    {
        CityCharacter->TouchJumpReleased();
    }
}

void AJJCityPlayerController::TouchSprintPressed()
{
    if (AJJCityCharacter* CityCharacter = Cast<AJJCityCharacter>(GetPawn()))
    {
        CityCharacter->TouchSprintPressed();
    }
}

void AJJCityPlayerController::TouchSprintReleased()
{
    if (AJJCityCharacter* CityCharacter = Cast<AJJCityCharacter>(GetPawn()))
    {
        CityCharacter->TouchSprintReleased();
    }
}

void AJJCityPlayerController::TouchInteract()
{
    if (AJJCityCharacter* CityCharacter = Cast<AJJCityCharacter>(GetPawn()))
    {
        CityCharacter->TouchInteract();
    }
}
