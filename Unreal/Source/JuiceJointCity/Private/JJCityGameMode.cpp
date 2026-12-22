#include "JJCityGameMode.h"
#include "JJCityCharacter.h"
#include "JJCityPlayerController.h"
#include "JJCityPlayerState.h"
#include "JJCityGameState.h"

AJJCityGameMode::AJJCityGameMode()
{
    DefaultPawnClass = AJJCityCharacter::StaticClass();
    PlayerControllerClass = AJJCityPlayerController::StaticClass();
    PlayerStateClass = AJJCityPlayerState::StaticClass();
    GameStateClass = AJJCityGameState::StaticClass();
}