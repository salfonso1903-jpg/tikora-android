#include "TimeShiftSaveSubsystem.h"
#include "TimeShiftSaveGame.h"
#include "TimeShiftHealthComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

bool UTimeShiftSaveSubsystem::SaveSnapshot(ACharacter* Character, UTimeShiftHealthComponent* Health,
    int32 PlayerLevel, int32 Experience, int32 Gold, ETimeShiftEra CurrentEra)
{
    if (!Character || !GetWorld()) return false;
    UTimeShiftSaveGame* Save = Cast<UTimeShiftSaveGame>(
        UGameplayStatics::CreateSaveGameObject(UTimeShiftSaveGame::StaticClass()));
    if (!Save) return false;

    Save->PlayerLevel = FMath::Max(1, PlayerLevel);
    Save->Experience = FMath::Max(0, Experience);
    Save->Gold = FMath::Max(0, Gold);
    Save->Health = Health ? Health->CurrentHealth : 100.0f;
    Save->CurrentEra = CurrentEra;
    Save->PlayerTransform = Character->GetActorTransform();
    return UGameplayStatics::SaveGameToSlot(Save, SlotName, UserIndex);
}

bool UTimeShiftSaveSubsystem::LoadSnapshot(ACharacter* Character, UTimeShiftHealthComponent* Health,
    int32& OutPlayerLevel, int32& OutExperience, int32& OutGold, ETimeShiftEra& OutEra)
{
    if (!Character || !UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex)) return false;
    UTimeShiftSaveGame* Save = Cast<UTimeShiftSaveGame>(
        UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
    if (!Save) return false;

    OutPlayerLevel = FMath::Max(1, Save->PlayerLevel);
    OutExperience = FMath::Max(0, Save->Experience);
    OutGold = FMath::Max(0, Save->Gold);
    OutEra = Save->CurrentEra;
    Character->SetActorTransform(Save->PlayerTransform);
    if (Health)
    {
        const float RestoreAmount = Save->Health - Health->CurrentHealth;
        if (RestoreAmount > 0.0f) Health->RestoreHealth(RestoreAmount);
    }
    return true;
}