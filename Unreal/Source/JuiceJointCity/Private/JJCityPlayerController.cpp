#include "JJCityPlayerController.h"
#include "JJSettingsWidget.h"
#include "JJCityCharacter.h"
#include "JJCitySettingsSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"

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

    if (bOpen)
    {
        bShowMouseCursor = true;
        FInputModeGameAndUI GameAndUI;
        GameAndUI.SetHideCursorDuringCapture(false);
        SetInputMode(GameAndUI);
        SettingsWidget->SetKeyboardFocus();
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
