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

UCLASS()
class JUICEJOINTCITY_API UJJSettingsWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    void SetOwningCityController(AJJCityPlayerController* InController);
    void SetMenuOpen(bool bOpen);
    bool IsMenuOpen() const { return bMenuOpen; }

protected:
    virtual void NativeConstruct() override;

private:
    UFUNCTION()
    void HandleMenuButtonClicked();

    UFUNCTION()
    void HandleResumeClicked();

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

    bool bMenuOpen = false;
};