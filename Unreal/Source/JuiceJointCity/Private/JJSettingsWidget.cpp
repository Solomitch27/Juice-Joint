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
#include "Fonts/SlateFontInfo.h"
#include "Styling/SlateColor.h"
#include "Components/VerticalBoxSlot.h"

void UJJSettingsWidget::SetOwningCityController(AJJCityPlayerController* InController)
{
    CityController = InController;
}

void UJJSettingsWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SetIsFocusable(true);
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
    MenuLabel->SetFont(FSlateFontInfo(FName("Roboto"), 14));
    MenuLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.86f, 0.70f, 1.0f)));
    MenuLabel->SetJustification(ETextJustify::Center);
    MenuButton->AddChild(MenuLabel);
    MenuButton->OnClicked.AddDynamic(this, &UJJSettingsWidget::HandleMenuButtonClicked);
    UCanvasPanelSlot* MenuSlot = RootCanvas->AddChildToCanvas(MenuButton);
    MenuSlot->SetAnchors(FAnchors(1.0f, 0.0f, 1.0f, 0.0f));
    MenuSlot->SetAlignment(FVector2D(1.0f, 0.0f));
    MenuSlot->SetPosition(FVector2D(-22.0f, 22.0f));
    MenuSlot->SetSize(FVector2D(116.0f, 46.0f));

    TouchInteractButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("TouchInteract"));
    TouchInteractButton->SetToolTipText(FText::FromString(TEXT("Interact")));
    UTextBlock* InteractLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TouchInteractLabel"));
    InteractLabel->SetText(FText::FromString(TEXT("INTERACT")));
    InteractLabel->SetFont(FSlateFontInfo(FName("Roboto"), 13));
    InteractLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.94f, 0.90f, 0.80f, 1.0f)));
    InteractLabel->SetJustification(ETextJustify::Center);
    TouchInteractButton->AddChild(InteractLabel);
    TouchInteractButton->OnClicked.AddDynamic(this, &UJJSettingsWidget::HandleInteractClicked);
    UCanvasPanelSlot* InteractSlot = RootCanvas->AddChildToCanvas(TouchInteractButton);
    InteractSlot->SetAnchors(FAnchors(1.0f, 0.36f, 1.0f, 0.36f));
    InteractSlot->SetAlignment(FVector2D(1.0f, 0.0f));
    InteractSlot->SetPosition(FVector2D(-22.0f, 0.0f));
    InteractSlot->SetSize(FVector2D(108.0f, 62.0f));

    TouchSprintButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("TouchSprint"));
    TouchSprintButton->SetToolTipText(FText::FromString(TEXT("Hold to sprint")));
    UTextBlock* SprintLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TouchSprintLabel"));
    SprintLabel->SetText(FText::FromString(TEXT("SPRINT")));
    SprintLabel->SetFont(FSlateFontInfo(FName("Roboto"), 13));
    SprintLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.94f, 0.90f, 0.80f, 1.0f)));
    SprintLabel->SetJustification(ETextJustify::Center);
    TouchSprintButton->AddChild(SprintLabel);
    TouchSprintButton->OnPressed.AddDynamic(this, &UJJSettingsWidget::HandleSprintPressed);
    TouchSprintButton->OnReleased.AddDynamic(this, &UJJSettingsWidget::HandleSprintReleased);
    UCanvasPanelSlot* SprintSlot = RootCanvas->AddChildToCanvas(TouchSprintButton);
    SprintSlot->SetAnchors(FAnchors(1.0f, 0.36f, 1.0f, 0.36f));
    SprintSlot->SetAlignment(FVector2D(1.0f, 0.0f));
    SprintSlot->SetPosition(FVector2D(-22.0f, 70.0f));
    SprintSlot->SetSize(FVector2D(108.0f, 62.0f));

    TouchJumpButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("TouchJump"));
    TouchJumpButton->SetToolTipText(FText::FromString(TEXT("Hold to jump")));
    UTextBlock* JumpLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TouchJumpLabel"));
    JumpLabel->SetText(FText::FromString(TEXT("JUMP")));
    JumpLabel->SetFont(FSlateFontInfo(FName("Roboto"), 13));
    JumpLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.94f, 0.90f, 0.80f, 1.0f)));
    JumpLabel->SetJustification(ETextJustify::Center);
    TouchJumpButton->AddChild(JumpLabel);
    TouchJumpButton->OnPressed.AddDynamic(this, &UJJSettingsWidget::HandleJumpPressed);
    TouchJumpButton->OnReleased.AddDynamic(this, &UJJSettingsWidget::HandleJumpReleased);
    UCanvasPanelSlot* JumpSlot = RootCanvas->AddChildToCanvas(TouchJumpButton);
    JumpSlot->SetAnchors(FAnchors(1.0f, 0.36f, 1.0f, 0.36f));
    JumpSlot->SetAlignment(FVector2D(1.0f, 0.0f));
    JumpSlot->SetPosition(FVector2D(-22.0f, 140.0f));
    JumpSlot->SetSize(FVector2D(108.0f, 62.0f));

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
    Title->SetFont(FSlateFontInfo(FName("Roboto"), 24));
    Title->SetColorAndOpacity(FSlateColor(FLinearColor(0.94f, 0.82f, 0.57f, 1.0f)));
    Title->SetJustification(ETextJustify::Center);
    Content->AddChildToVerticalBox(Title)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 8.0f));

    UTextBlock* Subtitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsSubtitle"));
    Subtitle->SetText(FText::FromString(TEXT("CONTROLS  •  CAMERA  •  DEVICE SETUP")));
    Subtitle->SetFont(FSlateFontInfo(FName("Roboto"), 12));
    Subtitle->SetColorAndOpacity(FSlateColor(FLinearColor(0.28f, 0.82f, 0.72f, 1.0f)));
    Subtitle->SetJustification(ETextJustify::Center);
    Content->AddChildToVerticalBox(Subtitle)->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 16.0f));

    ActiveInputLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ActiveInputLabel"));
    ActiveInputLabel->SetText(FText::FromString(TEXT("ACTIVE INPUT: KEYBOARD + MOUSE")));
    ActiveInputLabel->SetFont(FSlateFontInfo(FName("Roboto"), 13));
    ActiveInputLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.28f, 0.82f, 0.72f, 1.0f)));
    UCanvasPanelSlot* InputSlot = RootCanvas->AddChildToCanvas(ActiveInputLabel);
    InputSlot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
    InputSlot->SetPosition(FVector2D(22.0f, 22.0f));
    InputSlot->SetSize(FVector2D(280.0f, 30.0f));

    UTextBlock* Keyboard = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("KeyboardControls"));
    Keyboard->SetText(FText::FromString(TEXT("KEYBOARD + MOUSE\nWASD  Move     •     Mouse  Look\nSPACE  Jump     •     LEFT SHIFT  Sprint\nE  Interact     •     ESC  Open / close menu")));
    Keyboard->SetAutoWrapText(true);
    Keyboard->SetFont(FSlateFontInfo(FName("Roboto"), 16));
    Keyboard->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.91f, 0.92f, 1.0f)));
    Content->AddChildToVerticalBox(Keyboard)->SetPadding(FMargin(0.0f, 0.6f, 0.0f, 12.0f));

    UTextBlock* Gamepad = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("GamepadControls"));
    Gamepad->SetText(FText::FromString(TEXT("GAMEPAD\nLeft Stick  Move     •     Right Stick  Look\nA / Cross  Jump     •     X / Square  Interact\nLeft Stick Click  Sprint     •     Menu  Settings")));
    Gamepad->SetAutoWrapText(true);
    Gamepad->SetFont(FSlateFontInfo(FName("Roboto"), 16));
    Gamepad->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.91f, 0.92f, 1.0f)));
    Content->AddChildToVerticalBox(Gamepad)->SetPadding(FMargin(0.0f, 0.6f, 0.0f, 12.0f));

    UTextBlock* Touch = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TouchControls"));
    Touch->SetText(FText::FromString(TEXT("TOUCH\nDefault left/right virtual sticks handle movement and camera. Touch reveals the MENU chip plus Jump, Interact and hold-to-Sprint buttons. Editable button positioning is still planned.")));
    Touch->SetAutoWrapText(true);
    Touch->SetFont(FSlateFontInfo(FName("Roboto"), 16));
    Touch->SetColorAndOpacity(FSlateColor(FLinearColor(0.70f, 0.82f, 0.84f, 1.0f)));
    Content->AddChildToVerticalBox(Touch)->SetPadding(FMargin(0.0f, 0.6f, 0.0f, 12.0f));

    UTextBlock* Pairing = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ControllerPairing"));
    Pairing->SetText(FText::FromString(TEXT("CONNECT A BLUETOOTH CONTROLLER\\nAndroid: put the controller in pairing mode, open Settings > Connected devices > Pair new device, select it, then return here. Browser/Pixel Streaming forwarding still needs an end-to-end device test.")));
    Pairing->SetAutoWrapText(true);
    Pairing->SetFont(FSlateFontInfo(FName("Roboto"), 13));
    Pairing->SetColorAndOpacity(FSlateColor(FLinearColor(0.65f, 0.78f, 0.82f, 1.0f)));
    Content->AddChildToVerticalBox(Pairing)->SetPadding(FMargin(0.0f, 10.0f, 0.0f, 12.0f));

    SensitivityLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SensitivityLabel"));
    SensitivityLabel->SetText(FText::FromString(TEXT("LOOK SENSITIVITY: 1.0x")));
    SensitivityLabel->SetFont(FSlateFontInfo(FName("Roboto"), 16));
    SensitivityLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.94f, 0.82f, 0.57f, 1.0f)));
    Content->AddChildToVerticalBox(SensitivityLabel)->SetPadding(FMargin(0.0f, 8.0f, 0.0f, 4.0f));

    SensitivitySlider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass(), TEXT("SensitivitySlider"));
    SensitivitySlider->SetIsFocusable(true);
    SensitivitySlider->SetValue(1.0f / 3.0f);
    SensitivitySlider->OnValueChanged.AddDynamic(this, &UJJSettingsWidget::HandleSensitivityChanged);
    Content->AddChildToVerticalBox(SensitivitySlider);

    UTextBlock* InvertLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("InvertLookLabel"));
    InvertLabel->SetText(FText::FromString(TEXT("INVERT VERTICAL CAMERA LOOK")));
    InvertLabel->SetFont(FSlateFontInfo(FName("Roboto"), 14));
    InvertLabel->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.91f, 0.92f, 1.0f)));
    Content->AddChildToVerticalBox(InvertLabel)->SetPadding(FMargin(0.0f, 10.0f, 0.0f, 4.0f));

    InvertLookCheckBox = WidgetTree->ConstructWidget<UCheckBox>(UCheckBox::StaticClass(), TEXT("InvertLookCheckBox"));
    InvertLookCheckBox->SetIsFocusable(true);
    InvertLookCheckBox->OnCheckStateChanged.AddDynamic(this, &UJJSettingsWidget::HandleInvertLookChanged);
    Content->AddChildToVerticalBox(InvertLookCheckBox);

    UTextBlock* Notice = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsNotice"));
    Notice->SetText(FText::FromString(TEXT("FIRST PLAYTEST BUILD  •  Some settings and remapping are not implemented yet.")));
    Notice->SetAutoWrapText(true);
    Notice->SetFont(FSlateFontInfo(FName("Roboto"), 12));
    Notice->SetColorAndOpacity(FSlateColor(FLinearColor(0.58f, 0.68f, 0.70f, 1.0f)));
    Content->AddChildToVerticalBox(Notice)->SetPadding(FMargin(0.0f, 16.0f, 0.0f, 12.0f));

    ResumeButton = MakeButton(FText::FromString(TEXT("RESUME CITY")), Content);
    ResumeButton->OnClicked.AddDynamic(this, &UJJSettingsWidget::HandleResumeClicked);
}

UButton* UJJSettingsWidget::MakeButton(const FText& Label, UVerticalBox* Parent)
{
    UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
    Button->SetIsFocusable(true);
    UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
    Text->SetText(Label);
    Text->SetFont(FSlateFontInfo(FName("Roboto"), 15));
    Text->SetColorAndOpacity(FSlateColor(FLinearColor(0.94f, 0.90f, 0.80f, 1.0f)));
    Text->SetJustification(ETextJustify::Center);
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


void UJJSettingsWidget::FocusDefaultControl()
{
    if (SensitivitySlider)
    {
        SensitivitySlider->SetKeyboardFocus();
    }
    else if (ResumeButton)
    {
        ResumeButton->SetKeyboardFocus();
    }
}

void UJJSettingsWidget::SetActiveInputLabel(const FText& Label)
{
    if (ActiveInputLabel)
    {
        ActiveInputLabel->SetText(Label);
    }
}


void UJJSettingsWidget::SetTouchControlsVisible(bool bVisible)
{
    const ESlateVisibility Visibility = bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
    if (TouchSprintButton)
    {
        TouchSprintButton->SetVisibility(Visibility);
    }
    if (TouchInteractButton)
    {
        TouchInteractButton->SetVisibility(Visibility);
    }
    if (TouchJumpButton)
    {
        TouchJumpButton->SetVisibility(Visibility);
    }
}

void UJJSettingsWidget::SetTouchMenuButtonVisible(bool bVisible)
{
    if (MenuButton)
    {
        MenuButton->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    }
}


void UJJSettingsWidget::HandleJumpPressed()
{
    if (CityController)
    {
        CityController->TouchJumpPressed();
    }
}

void UJJSettingsWidget::HandleJumpReleased()
{
    if (CityController)
    {
        CityController->TouchJumpReleased();
    }
}

void UJJSettingsWidget::HandleSprintPressed()
{
    if (CityController)
    {
        CityController->TouchSprintPressed();
    }
}

void UJJSettingsWidget::HandleSprintReleased()
{
    if (CityController)
    {
        CityController->TouchSprintReleased();
    }
}

void UJJSettingsWidget::HandleInteractClicked()
{
    if (CityController)
    {
        CityController->TouchInteract();
    }
}
