#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "JJSettingsWidget.generated.h"

class AJJCityPlayerController;
class UButton;
class UCanvasPanel;
class UVerticalBox;
class UTextBlock;
class UBorder;
class USlider;
class UCheckBox;
class UHorizontalBox;

UCLASS()
class JUICEJOINTCITY_API UJJSettingsWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    void SetOwningCityController(AJJCityPlayerController* InController);
    void SetMenuOpen(bool bOpen);
    void FocusDefaultControl();
    void SetSettingsValues(float Sensitivity, bool bInvertY);
    void SetActiveInputLabel(const FText& Label);
    void SetTouchControlsVisible(bool bVisible);
    void SetTouchMenuButtonVisible(bool bVisible);
    bool IsMenuOpen() const { return bMenuOpen; }

protected:
    virtual void NativeConstruct() override;

private:
    UFUNCTION()
    void HandleMenuButtonClicked();

    UFUNCTION()
    void HandleResumeClicked();

    UFUNCTION()
    void HandleSensitivityChanged(float Value);

    UFUNCTION()
    void HandleInvertLookChanged(bool bChecked);

    UFUNCTION()
    void HandleJumpPressed();

    UFUNCTION()
    void HandleJumpReleased();

    UFUNCTION()
    void HandleSprintPressed();

    UFUNCTION()
    void HandleSprintReleased();

    UFUNCTION()
    void HandleInteractClicked();

    void BuildInterface();
    UButton* MakeButton(const FText& Label, UVerticalBox* Parent);

    UPROPERTY()
    TObjectPtr<AJJCityPlayerController> CityController;

    UPROPERTY()
    TObjectPtr<UCanvasPanel> RootCanvas;

    UPROPERTY()
    TObjectPtr<UBorder> MenuPanel;

    UPROPERTY()
    TObjectPtr<UButton> MenuButton;

    UPROPERTY()
    TObjectPtr<UButton> ResumeButton;

    UPROPERTY()
    TObjectPtr<UButton> TouchSprintButton;

    UPROPERTY()
    TObjectPtr<UButton> TouchJumpButton;

    UPROPERTY()
    TObjectPtr<UButton> TouchInteractButton;

    UPROPERTY()
    TObjectPtr<USlider> SensitivitySlider;

    UPROPERTY()
    TObjectPtr<UCheckBox> InvertLookCheckBox;

    UPROPERTY()
    TObjectPtr<UTextBlock> SensitivityLabel;

    UPROPERTY()
    TObjectPtr<UTextBlock> ActiveInputLabel;

    bool bMenuOpen = false;
};