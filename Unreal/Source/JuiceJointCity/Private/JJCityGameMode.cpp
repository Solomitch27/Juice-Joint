#include "JJCityGameMode.h"
#include "JJCityCharacter.h"
#include "JJCityPlayerState.h"
#include "JJCityGameState.h"

AJJCityGameMode::AJJCityGameMode()
{
    DefaultPawnClass = AJJCityCharacter::StaticClass();
    PlayerStateClass = AJJCityPlayerState::StaticClass();
    GameStateClass = AJJCityGameState::StaticClass();
}