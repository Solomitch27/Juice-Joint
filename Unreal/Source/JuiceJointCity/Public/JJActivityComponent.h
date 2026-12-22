#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "JJActivityComponent.generated.h"

class AJJActivityStation;
class UJJActivityDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FJJActivityStarted, UJJActivityDefinition*, Definition);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FJJActivityResult, bool, bSuccess, int32, CashCents, int32, Reputation, int32, Score);

UCLASS(ClassGroup=(City), meta=(BlueprintSpawnableComponent))
class JUICEJOINTCITY_API UJJActivityComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UJJActivityComponent();
    UFUNCTION(BlueprintCallable, Category="City|Activities")
    void StartActivity(AJJActivityStation* Station);
    UFUNCTION(BlueprintCallable, Category="City|Activities")
    void SubmitActivityScore(int32 Score);

    UPROPERTY(BlueprintAssignable, Category="City|Activities")
    FJJActivityStarted OnActivityStarted;
    UPROPERTY(BlueprintAssignable, Category="City|Activities")
    FJJActivityResult OnActivityResult;

protected:
    UFUNCTION(Server, Reliable)
    void ServerStartActivity(AJJActivityStation* Station);
    UFUNCTION(Server, Reliable)
    void ServerFinishActivity(int32 Score);
    UFUNCTION(Client, Reliable)
    void ClientBeginActivity(UJJActivityDefinition* Definition);
    UFUNCTION(Client, Reliable)
    void ClientFinishActivity(bool bSuccess, int32 CashCents, int32 Reputation, int32 Score);

    UPROPERTY(BlueprintReadOnly, Category="City|Activities")
    bool bActivityActive = false;

private:
    UPROPERTY()
    TObjectPtr<AJJActivityStation> ActiveStation;
    UPROPERTY()
    TObjectPtr<UJJActivityDefinition> ActiveDefinition;
    double ActivityStartedAt = 0.0;
};