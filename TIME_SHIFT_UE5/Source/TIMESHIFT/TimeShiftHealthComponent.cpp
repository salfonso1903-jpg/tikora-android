#include "TimeShiftHealthComponent.h"
#include "Net/UnrealNetwork.h"

UTimeShiftHealthComponent::UTimeShiftHealthComponent()
{
    SetIsReplicatedByDefault(true);
    PrimaryComponentTick.bCanEverTick = false;
}
void UTimeShiftHealthComponent::ApplyDamage(float Amount)
{
    if (Amount <= 0.0f || IsDead() || !GetOwner() || GetOwner()->GetNetMode() == NM_Client) return;
    CurrentHealth = FMath::Clamp(CurrentHealth - Amount, 0.0f, MaxHealth);
    OnRep_Health();
    if (CurrentHealth <= 0.0f && !bDeathSent) { bDeathSent = true; OnDeath.Broadcast(); }
}
void UTimeShiftHealthComponent::RestoreHealth(float Amount)
{
    if (Amount <= 0.0f || IsDead() || !GetOwner() || GetOwner()->GetNetMode() == NM_Client) return;
    CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);
    OnRep_Health();
}
void UTimeShiftHealthComponent::SetHealth(float NewHealth)
{
    if (!GetOwner() || GetOwner()->GetNetMode() == NM_Client) return;
    CurrentHealth = FMath::Clamp(NewHealth, 0.0f, MaxHealth);
    bDeathSent = CurrentHealth <= 0.0f;
    OnRep_Health();
    if (bDeathSent) OnDeath.Broadcast();
}

void UTimeShiftHealthComponent::OnRep_Health()
{
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}
void UTimeShiftHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(UTimeShiftHealthComponent, MaxHealth);
    DOREPLIFETIME(UTimeShiftHealthComponent, CurrentHealth);
}