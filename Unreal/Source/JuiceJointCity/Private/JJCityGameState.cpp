#include "JJCityGameState.h"
#include "Net/UnrealNetwork.h"

void AJJCityGameState::SetCityEvent(const FText& EventName, float DurationSeconds)
{
    if (!HasAuthority()) return;
    ActiveCityEvent = EventName;
    CityEventEndServerTime = GetServerWorldTimeSeconds() + FMath::Max(0.0f, DurationSeconds);
    OnRep_CityEvent();
}

void AJJCityGameState::OnRep_CityEvent()
{
    // Bind UI/audio/event reactions here; event state is replicated from the server.
}

void AJJCityGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AJJCityGameState, ActiveCityEvent);
    DOREPLIFETIME(AJJCityGameState, CityEventEndServerTime);
}