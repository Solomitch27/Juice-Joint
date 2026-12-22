#include "JJSettingsWidget.h"
#include "JJCityPlayerController.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/ScrollBox.h"
#include "Components/Slider.h"
#include "Components/CheckBox.h"
#include "Components/VerticalBoxSlot.h"

void UJJSettingsWidget::SetOwningCityController(AJJCityPlayerController* InController)
{
    CityController = InController;
}

void UJJSettingsWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (!WidgetTree->RootWidget)
    {
        BuildInterface();
    }
    SetMenuOpen(false);
}

void UJJSettingsWidget::BuildInterface()
{
    RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("SettingsRoot"));
    WidgetTree->RootWidget = RootCanvas;

    MenuButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("OpenSettings"));
    MenuButton->SetIsFocusable(true);
    MenuButton->SetToolTipText(FText::FromString(TEXT("Open settings")));
    UTextBlock* MenuLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MenuLabel"));
    MenuLabel->SetText(FText::FromString(TEXT("MENU  ☰")));
    MenuButton->AddChild(MenuLabel);
    MenuButton->OnClicked.AddDynamic(this, &UJJSettingsWidget::HandleMenuButtonClicked);
    UCanvasPanelSlot* MenuSlot = RootCanvas->AddChildToCanvas(MenuButton);
    MenuSlot->SetAnchors(FAnchors(1.0f, 0.0f, 1.0f, 0.0f));
    MenuSlot->SetAlignment(FVector2D(1.0f, 0.0f));
    MenuSlot->SetPosition(FVector2D(-22.0f, 22.0f));
    MenuSlot->SetSize(FVector2D(116.0f, 46.0f));

    MenuPanel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("SettingsPanel"));
    MenuPanel->SetPadding(FMargin(26.0f));
    MenuPanel->SetBrushColor(FLinearColor(0.025f, 0.045f, 0.055f, 0.97f));
    UCanvasPanelSlot* PanelSlot = RootCanvas->AddChildToCanvas(MenuPanel);
    PanelSlot->SetAnchors(FAnchors(0.04f, 0.10f, 0.96f, 0.90f));
    PanelSlot->SetOffsets(FMargin(0.0f));

    UScrollBox* Scroll = WidgetTree->ConstructWidget<UScrollBox>(UScrollBox::StaticClass(), TEXT("SettingsScroll"));
    MenuPanel->SetContent(Scroll);
    UVerticalBox* Content = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("SettingsContent"));
    Scroll->AddChild(Content);

    UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsTitle"));
    Title->SetText(FText::FromString(TEXT("JUICE JOINT CITY  /  SETTINGS")));
    Content->AddChildToVerticalBox(Title);

    UTextBlock* Subtitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsSubtitle"));
    Subtitle->SetText(FText::FromString(TEXT("CONTROLS  •  INPUT  •  ACCESSIBILITY")));
    Content->AddChildToVerticalBox(Subtitle);

    UTextBlock* Keyboard = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("KeyboardControls"));
    Keyboard->SetText(FText::FromString(TEXT("KEYBOARD + MOUSE\nWASD  Move     •     Mouse  Look\nSPACE  Jump     •     LEFT SHIFT  Sprint\nE  Interact     •     ESC  Open / close menu")));
    Keyboard->SetAutoWrapText(true);
    Content->AddChildToVerticalBox(Keyboard);

    UTextBlock* Gamepad = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("GamepadControls"));
    Gamepad->SetText(FText::FromString(TEXT("GAMEPAD\nLeft Stick  Move     •     Right Stick  Look\nA / Cross  Jump     •     X / Square  Interact\nLeft Stick Click  Sprint     •     Menu  Settings")));
    Gamepad->SetAutoWrapText(true);
    Content->AddChildToVerticalBox(Gamepad);

    UTextBlock* Touch = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TouchControls"));
    Touch->SetText(FText::FromString(TEXT("TOUCH\nVirtual joystick input is enabled. Use the on-screen MENU button to open this panel. A custom movable, contextual touch HUD is the next implementation step.")));
    Touch->SetAutoWrapText(true);
    Content->AddChildToVerticalBox(Touch);

    SensitivityLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SensitivityLabel"));
    SensitivityLabel->SetText(FText::FromString(TEXT("LOOK SENSITIVITY: 1.0x")));
    Content->AddChildToVerticalBox(SensitivityLabel);

    SensitivitySlider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass(), TEXT("SensitivitySlider"));
    SensitivitySlider->SetValue(1.0f / 3.0f);
    SensitivitySlider->OnValueChanged.AddDynamic(this, &UJJSettingsWidget::HandleSensitivityChanged);
    Content->AddChildToVerticalBox(SensitivitySlider);

    UTextBlock* InvertLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("InvertLookLabel"));
    InvertLabel->SetText(FText::FromString(TEXT("INVERT VERTICAL CAMERA LOOK")));
    Content->AddChildToVerticalBox(InvertLabel);

    InvertLookCheckBox = WidgetTree->ConstructWidget<UCheckBox>(UCheckBox::StaticClass(), TEXT("InvertLookCheckBox"));
    InvertLookCheckBox->OnCheckStateChanged.AddDynamic(this, &UJJSettingsWidget::HandleInvertLookChanged);
    Content->AddChildToVerticalBox(InvertLookCheckBox);

    UTextBlock* Notice = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsNotice"));
    Notice->SetText(FText::FromString(TEXT("FIRST PLAYTEST BUILD  •  Some settings and remapping are not implemented yet.")));
    Notice->SetAutoWrapText(true);
    Content->AddChildToVerticalBox(Notice);

    ResumeButton = MakeButton(FText::FromString(TEXT("RESUME CITY")), Content);
    ResumeButton->OnClicked.AddDynamic(this, &UJJSettingsWidget::HandleResumeClicked);
}

UButton* UJJSettingsWidget::MakeButton(const FText& Label, UVerticalBox* Parent)
{
    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
    Button->SetIsFocusable(true);
    UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Text->SetText(Label);
    Button->AddChild(Text);
    Parent->AddChildToVerticalBox(Button);
    return Button;
}

void UJJSettingsWidget::SetMenuOpen(bool bOpen)
{
    bMenuOpen = bOpen;
    if (MenuPanel)
    {
        MenuPanel->SetVisibility(bOpen ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    }
}

void UJJSettingsWidget::HandleMenuButtonClicked()
{
    if (CityController)
    {
        CityController->ToggleSettingsMenu();
    }
}

void UJJSettingsWidget::HandleResumeClicked()
{
    if (CityController)
    {
        CityController->SetSettingsMenuOpen(false);
    }
}

void UJJSettingsWidget::SetSettingsValues(float Sensitivity, bool bInvertY)
{
    const float ClampedSensitivity = FMath::Clamp(Sensitivity, 0.5f, 2.0f);
    if (SensitivitySlider)
    {
        SensitivitySlider->SetValue((ClampedSensitivity - 0.5f) / 1.5f);
    }
    if (SensitivityLabel)
    {
        SensitivityLabel->SetText(FText::FromString(
            FString::Printf(TEXT("LOOK SENSITIVITY: %.1fx"), ClampedSensitivity)));
    }
    if (InvertLookCheckBox)
    {
        InvertLookCheckBox->SetIsChecked(bInvertY);
    }
}

void UJJSettingsWidget::HandleSensitivityChanged(float Value)
{
    const float Sensitivity = 0.5f + (FMath::Clamp(Value, 0.0f, 1.0f) * 1.5f);
    if (SensitivityLabel)
    {
        SensitivityLabel->SetText(FText::FromString(
            FString::Printf(TEXT("LOOK SENSITIVITY: %.1fx"), Sensitivity)));
    }
    if (CityController)
    {
        CityController->SetLookSensitivity(Sensitivity);
    }
}

void UJJSettingsWidget::HandleInvertLookChanged(bool bChecked)
{
    if (CityController)
    {
        CityController->SetInvertLookY(bChecked);
    }
}
