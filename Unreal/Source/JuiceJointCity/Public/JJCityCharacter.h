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
    UJJActivityComponent* GetActivityComponent() const { return ActivityComponent; }
    void StartVenueActivity(AJJActivityStation* Station);

protected:
    virtual void BeginPlay() override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void StartSprint();
    void StopSprint();
    void Interact();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Interaction")
    TObjectPtr<UJJInteractionComponent> InteractionComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="City|Activities")
    TObjectPtr<UJJActivityComponent> ActivityComponent;

    UPROPERTY(EditDefaultsOnly, Category="City|Movement")
    float WalkSpeed = 420.0f;

    UPROPERTY(EditDefaultsOnly, Category="City|Movement")
    float SprintSpeed = 650.0f;
};