#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "TimeShiftEraManager.h"
#include "TimeShiftSaveGame.generated.h"

UCLASS()
class TIMESHIFT_API UTimeShiftSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, Category="Save") int32 PlayerLevel = 1;
    UPROPERTY(BlueprintReadWrite, Category="Save") int32 Experience = 0;
    UPROPERTY(BlueprintReadWrite, Category="Save") int32 Gold = 1200;
    UPROPERTY(BlueprintReadWrite, Category="Save") float Health = 100.0f;
    UPROPERTY(BlueprintReadWrite, Category="Save") ETimeShiftEra CurrentEra = ETimeShiftEra::Medieval;
    UPROPERTY(BlueprintReadWrite, Category="Save") FTransform PlayerTransform = FTransform::Identity;
};