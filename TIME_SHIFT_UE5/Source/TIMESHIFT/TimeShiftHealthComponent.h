#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimeShiftHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTimeShiftHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTimeShiftDeath);

UCLASS(ClassGroup=(TimeShift), meta=(BlueprintSpawnableComponent))
class TIMESHIFT_API UTimeShiftHealthComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UTimeShiftHealthComponent();
    UPROPERTY(BlueprintAssignable, Category="Health") FTimeShiftHealthChanged OnHealthChanged;
    UPROPERTY(BlueprintAssignable, Category="Health") FTimeShiftDeath OnDeath;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_Health, Category="Health") float MaxHealth = 100.0f;
    UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Health, Category="Health") float CurrentHealth = 100.0f;
    UFUNCTION(BlueprintCallable, Category="Health") void ApplyDamage(float Amount);
    UFUNCTION(BlueprintCallable, Category="Health") void RestoreHealth(float Amount);
    UFUNCTION(BlueprintCallable, Category="Health") void SetHealth(float NewHealth);
    UFUNCTION(BlueprintPure, Category="Health") bool IsDead() const { return CurrentHealth <= 0.0f; }
protected:
    UFUNCTION() void OnRep_Health();
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
private:
    bool bDeathSent = false;
};