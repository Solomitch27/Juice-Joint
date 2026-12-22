#include "JJCityPlayerController.h"
#include "JJSettingsWidget.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"

void AJJCityPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (!IsLocalController())
    {
        return;
    }

    SettingsWidget = CreateWidget<UJJSettingsWidget>(this, UJJSettingsWidget::StaticClass());
    if (SettingsWidget)
    {
        SettingsWidget->SetOwningCityController(this);
        SettingsWidget->AddToViewport(50);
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