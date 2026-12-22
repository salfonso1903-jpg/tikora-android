#include "TimeShiftEraManager.h"

ATimeShiftEraManager::ATimeShiftEraManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ATimeShiftEraManager::SetActorsVisible(const TArray<TObjectPtr<AActor>>& Actors, bool bVisible)
{
    for (AActor* Actor : Actors)
    {
        if (!IsValid(Actor)) continue;
        Actor->SetActorHiddenInGame(!bVisible);
        Actor->SetActorEnableCollision(bVisible);
        Actor->SetActorTickEnabled(bVisible);
    }
}

void ATimeShiftEraManager::SetEra(ETimeShiftEra NewEra)
{
    CurrentEra = NewEra;
    SetActorsVisible(AncientActors, CurrentEra == ETimeShiftEra::Ancient);
    SetActorsVisible(MedievalActors, CurrentEra == ETimeShiftEra::Medieval);
    SetActorsVisible(ModernActors, CurrentEra == ETimeShiftEra::Modern);
    SetActorsVisible(FutureActors, CurrentEra == ETimeShiftEra::Future);
}

void ATimeShiftEraManager::CycleEra()
{
    const uint8 Next = (static_cast<uint8>(CurrentEra) + 1) % 4;
    SetEra(static_cast<ETimeShiftEra>(Next));
}