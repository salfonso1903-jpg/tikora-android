#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimeShiftEraManager.generated.h"

UENUM(BlueprintType)
enum class ETimeShiftEra : uint8
{
    Ancient UMETA(DisplayName="Antik Dönem"),
    Medieval UMETA(DisplayName="Orta Çağ"),
    Modern UMETA(DisplayName="Günümüz"),
    Future UMETA(DisplayName="Gelecek")
};

UCLASS()
class TIMESHIFT_API ATimeShiftEraManager : public AActor
{
    GENERATED_BODY()

public:
    ATimeShiftEraManager();
    UFUNCTION(BlueprintCallable, Category="Time Shift")
    void SetEra(ETimeShiftEra NewEra);
    UFUNCTION(BlueprintCallable, Category="Time Shift")
    void CycleEra();
    UFUNCTION(BlueprintPure, Category="Time Shift")
    ETimeShiftEra GetCurrentEra() const { return CurrentEra; }

protected:
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Time Shift|World")
    TArray<TObjectPtr<AActor>> AncientActors;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Time Shift|World")
    TArray<TObjectPtr<AActor>> MedievalActors;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Time Shift|World")
    TArray<TObjectPtr<AActor>> ModernActors;
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Time Shift|World")
    TArray<TObjectPtr<AActor>> FutureActors;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Time Shift")
    ETimeShiftEra CurrentEra = ETimeShiftEra::Medieval;

private:
    void SetActorsVisible(const TArray<TObjectPtr<AActor>>& Actors, bool bVisible);
};