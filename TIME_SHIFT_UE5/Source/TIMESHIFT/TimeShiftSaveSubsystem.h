#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TimeShiftEraManager.h"
#include "TimeShiftSaveSubsystem.generated.h"

class ACharacter;
class UTimeShiftHealthComponent;
class UTimeShiftSaveGame;

UCLASS()
class TIMESHIFT_API UTimeShiftSaveSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="TIME SHIFT|Save")
    bool SaveSnapshot(ACharacter* Character, UTimeShiftHealthComponent* Health,
                      int32 PlayerLevel, int32 Experience, int32 Gold, ETimeShiftEra CurrentEra);

    UFUNCTION(BlueprintCallable, Category="TIME SHIFT|Save")
    bool LoadSnapshot(ACharacter* Character, UTimeShiftHealthComponent* Health,
                      int32& OutPlayerLevel, int32& OutExperience, int32& OutGold,
                      ETimeShiftEra& OutEra);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="TIME SHIFT|Save")
    FString SlotName = TEXT("TIME_SHIFT_Player");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="TIME SHIFT|Save")
    int32 UserIndex = 0;
};