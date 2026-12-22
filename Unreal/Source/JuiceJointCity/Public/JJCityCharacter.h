#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "JJCityCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UJJInteractionComponent;
class UJJActivityComponent;
class AJJActivityStation;

UCLASS()
class JUICEJOINTCITY_API AJJCityCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AJJCityCharacter();
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    UJJActivityComponent* GetActivityComponent() const { return ActivityComponent; }
    void StartVenueActivity(AJJActivityStation* Station);
    void SetLookSettings(float Sensitivity, bool bInvertY);
    void TouchJumpPressed() { Jump(); }
    void TouchJumpReleased() { StopJumping(); }
    void TouchSprintPressed() { StartSprint(); }
    void TouchSprintReleased() { StopSprint(); }
    void TouchInteract() { Interact(); }

protected:
    virtual void BeginPlay() override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void LookYaw(float Value);
    void LookPitch(float Value);
    void StartSprint();
    void StopSprint();
    void Interact();
    void ApplyMovementSpeed();

    UFUNCTION(Server, Reliable)
    void ServerSetSprinting(bool bNewSprinting);

    UFUNCTION()
    void OnRep_Sprinting();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Interaction")
    TObjectPtr<UJJInteractionComponent> InteractionComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Activities")
    TObjectPtr<UJJActivityComponent> ActivityComponent;

    UPROPERTY(ReplicatedUsing=OnRep_Sprinting, BlueprintReadOnly, Category="City|Movement")
    bool bIsSprinting = false;

    UPROPERTY(EditDefaultsOnly, Category="City|Movement")
    float WalkSpeed = 420.0f;

    UPROPERTY(EditDefaultsOnly, Category="City|Movement")
    float SprintSpeed = 650.0f;

    float LookSensitivity = 1.0f;
    bool bInvertLookY = false;
};