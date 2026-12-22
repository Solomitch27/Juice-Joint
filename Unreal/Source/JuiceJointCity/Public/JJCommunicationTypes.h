#pragma once

#include "CoreMinimal.h"
#include "JJCommunicationTypes.generated.h"

// Communication channels are logical scopes. Provider channel IDs are issued
// by the trusted backend and must never be accepted from an untrusted client.
UENUM(BlueprintType)
enum class EJJCommunicationChannel : uint8
{
    Proximity UMETA(DisplayName="Nearby"),
    Party UMETA(DisplayName="Party"),
    Team UMETA(DisplayName="Team"),
    Direct UMETA(DisplayName="Direct"),
    LocalText UMETA(DisplayName="Local Text"),
    PartyText UMETA(DisplayName="Party Text"),
    TeamText UMETA(DisplayName="Team Text")
};

UENUM(BlueprintType)
enum class EJJVoiceTransmitMode : uint8
{
    PushToTalk UMETA(DisplayName="Push to Talk"),
    VoiceActivation UMETA(DisplayName="Voice Activation"),
    AlwaysOn UMETA(DisplayName="Open Mic")
};

UENUM(BlueprintType)
enum class EJJCommunicationConnectionState : uint8
{
    Unavailable UMETA(DisplayName="Unavailable"),
    Disconnected UMETA(DisplayName="Disconnected"),
    Connecting UMETA(DisplayName="Connecting"),
    Connected UMETA(DisplayName="Connected"),
    Reconnecting UMETA(DisplayName="Reconnecting"),
    Failed UMETA(DisplayName="Connection Failed")
};

USTRUCT(BlueprintType)
struct FJJCommunicationParticipant
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Communication")
    FString PlayerId;

    UPROPERTY(BlueprintReadOnly, Category="Communication")
    FString DisplayName;

    UPROPERTY(BlueprintReadOnly, Category="Communication")
    bool bSpeaking = false;

    UPROPERTY(BlueprintReadOnly, Category="Communication")
    bool bLocallyMuted = false;

    UPROPERTY(BlueprintReadOnly, Category="Communication")
    bool bBlocked = false;
};
