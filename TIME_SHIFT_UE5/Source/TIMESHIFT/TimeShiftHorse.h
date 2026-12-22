#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimeShiftHorse.generated.h"

class ACharacter;
class USkeletalMeshComponent;

UCLASS()
class TIMESHIFT_API ATimeShiftHorse : public ACharacter
{
    GENERATED_BODY()
public:
    ATimeShiftHorse();
    UFUNCTION(BlueprintCallable, Category="TIME SHIFT|Mount")
    bool Mount(ACharacter* Rider);
    UFUNCTION(BlueprintCallable, Category="TIME SHIFT|Mount")
    void Dismount();
    UFUNCTION(BlueprintPure, Category="TIME SHIFT|Mount")
    bool HasRider() const { return IsValid(CurrentRider); }
protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="TIME SHIFT|Mount")
    FName SaddleSocket = TEXT("Saddle");
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="TIME SHIFT|Mount")
    FVector DismountOffset = FVector(0.0f, 150.0f, 0.0f);
private:
    UPROPERTY()
    TObjectPtr<ACharacter> CurrentRider;
};