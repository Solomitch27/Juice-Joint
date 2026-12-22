#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "JJCommunicationTypes.h"
#include "JJCitySettingsSaveGame.generated.h"

UCLASS()
class JUICEJOINTCITY_API UJJCitySettingsSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Settings")
    float LookSensitivity = 1.0f;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Settings")
    bool bInvertLookY = false;

    // Voice is opt-in. The actual provider login and channel membership are
    // controlled by the authenticated communication service, not this save.
    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    bool bVoiceChatEnabled = false;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    bool bMicrophoneMuted = true;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    bool bDeafenAllVoice = false;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    EJJVoiceTransmitMode VoiceTransmitMode = EJJVoiceTransmitMode::PushToTalk;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    float VoiceInputVolume = 1.0f;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    float VoiceOutputVolume = 1.0f;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    float VoiceProximityRange = 1200.0f;

    UPROPERTY(VisibleAnywhere, SaveGame, Category="JUICE JOINT CITY|Communication")
    bool bTextChatEnabled = true;
};