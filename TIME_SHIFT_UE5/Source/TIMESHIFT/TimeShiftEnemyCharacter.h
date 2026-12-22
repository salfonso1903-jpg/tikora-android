#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "TimeShiftEnemyCharacter.generated.h"

class UTimeShiftHealthComponent;
class UAnimMontage;

UCLASS()
class TIMESHIFT_API ATimeShiftEnemyCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ATimeShiftEnemyCharacter();
protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Enemy") TObjectPtr<UTimeShiftHealthComponent> Health;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Enemy|Combat") TObjectPtr<UAnimMontage> AttackMontage;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|AI", meta=(ClampMin="100.0")) float DetectionRadius = 1800.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|AI", meta=(ClampMin="100.0")) float AttackRadius = 190.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Enemy|Combat") float AttackDamage = 10.0f;
private:
    FTimerHandle ThinkTimer;
    float NextAttackTime = 0.0f;
    TWeakObjectPtr<APawn> TargetPlayer;
    void Think();
    void AttackTarget();
    UFUNCTION() void HandleDeath();
};