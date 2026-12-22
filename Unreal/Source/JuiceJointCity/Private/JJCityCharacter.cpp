#include "JJCityCharacter.h"
#include "JJInteractionComponent.h"
#include "JJActivityComponent.h"
#include "JJActivityStation.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "Net/UnrealNetwork.h"

AJJCityCharacter::AJJCityCharacter()
{
    bReplicates = true;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    InteractionComponent = CreateDefaultSubobject<UJJInteractionComponent>(TEXT("InteractionComponent"));
    ActivityComponent = CreateDefaultSubobject<UJJActivityComponent>(TEXT("ActivityComponent"));
}

void AJJCityCharacter::BeginPlay()
{
    Super::BeginPlay();
    ApplyMovementSpeed();
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->bShowMouseCursor = false;
    }
}

void AJJCityCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AJJCityCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AJJCityCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AJJCityCharacter::LookYaw);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AJJCityCharacter::LookPitch);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AJJCityCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AJJCityCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AJJCityCharacter::Interact);
}

void AJJCityCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawOnly(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawOnly).GetUnitAxis(EAxis::X), Value);
    }
}

void AJJCityCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawOnly(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawOnly).GetUnitAxis(EAxis::Y), Value);
    }
}

void AJJCityCharacter::LookYaw(float Value)
{
    if (!FMath::IsNearlyZero(Value)) AddControllerYawInput(Value * LookSensitivity);
}

void AJJCityCharacter::LookPitch(float Value)
{
    if (!FMath::IsNearlyZero(Value))
    {
        const float Direction = bInvertLookY ? -1.0f : 1.0f;
        AddControllerPitchInput(Value * LookSensitivity * Direction);
    }
}

void AJJCityCharacter::SetLookSettings(float Sensitivity, bool bInvertY)
{
    LookSensitivity = FMath::Clamp(Sensitivity, 0.5f, 2.0f);
    bInvertLookY = bInvertY;
}

void AJJCityCharacter::StartSprint()
{
    bIsSprinting = true;
    ApplyMovementSpeed();
    if (!HasAuthority()) ServerSetSprinting(true);
}

void AJJCityCharacter::StopSprint()
{
    bIsSprinting = false;
    ApplyMovementSpeed();
    if (!HasAuthority()) ServerSetSprinting(false);
}

void AJJCityCharacter::ServerSetSprinting_Implementation(bool bNewSprinting)
{
    bIsSprinting = bNewSprinting;
    ApplyMovementSpeed();
}

void AJJCityCharacter::OnRep_Sprinting()
{
    ApplyMovementSpeed();
}

void AJJCityCharacter::ApplyMovementSpeed()
{
    if (GetCharacterMovement()) GetCharacterMovement()->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
}

void AJJCityCharacter::Interact()
{
    if (InteractionComponent) InteractionComponent->TryInteract();
}

void AJJCityCharacter::StartVenueActivity(AJJActivityStation* Station)
{
    if (ActivityComponent) ActivityComponent->StartActivity(Station);
}

void AJJCityCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AJJCityCharacter, bIsSprinting);
}