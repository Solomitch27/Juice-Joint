#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "JJCityBlockoutGenerator.generated.h"

UCLASS()
class JUICEJOINTCITY_API AJJCityBlockoutGenerator : public AActor
{
    GENERATED_BODY()

public:
    AJJCityBlockoutGenerator();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category="JJ City|Blockout")
    bool bGenerateOnBeginPlay = true;

    UPROPERTY(EditAnywhere, Category="JJ City|Blockout", meta=(ClampMin="0.1"))
    float LayoutScale = 1.0f;

    void BuildDistrict();
    void AddBlock(const FVector& LocalLocation, const FVector& Dimensions, const FLinearColor& Color, const TCHAR* Label);
};