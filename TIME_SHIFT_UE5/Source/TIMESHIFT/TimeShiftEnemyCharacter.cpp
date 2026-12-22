#include "TimeShiftEnemyCharacter.h"
#include "TimeShiftHealthComponent.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ATimeShiftEnemyCharacter::ATimeShiftEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    Health = CreateDefaultSubobject<UTimeShiftHealthComponent>(TEXT("Health"));
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    GetCharacterMovement()->MaxWalkSpeed = 285.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}
void ATimeShiftEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();
    Health->OnDeath.AddDynamic(this, &ATimeShiftEnemyCharacter::HandleDeath);
    GetWorldTimerManager().SetTimer(ThinkTimer, this, &ATimeShiftEnemyCharacter::Think, 0.25f, true, 0.2f);
}
void ATimeShiftEnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(ThinkTimer);
    Super::EndPlay(EndPlayReason);
}
void ATimeShiftEnemyCharacter::Think()
{
    if (Health->IsDead()) return;
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!PlayerPawn) return;
    TargetPlayer = PlayerPawn;
    const float Distance = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());
    AAIController* AI = Cast<AAIController>(GetController());
    if (!AI) return;
    if (Distance <= AttackRadius) { AI->StopMovement(); SetActorRotation((PlayerPawn->GetActorLocation()-GetActorLocation()).Rotation()); AttackTarget(); }
    else if (Distance <= DetectionRadius) AI->MoveToActor(PlayerPawn, AttackRadius * 0.75f, true, true, true, nullptr, true);
    else AI->StopMovement();
}
void ATimeShiftEnemyCharacter::AttackTarget()
{
    if (GetWorld()->GetTimeSeconds() < NextAttackTime || !TargetPlayer.IsValid()) return;
    NextAttackTime = GetWorld()->GetTimeSeconds() + 1.6f;
    if (AttackMontage && GetMesh() && GetMesh()->GetAnimInstance()) GetMesh()->GetAnimInstance()->Montage_Play(AttackMontage);
    UGameplayStatics::ApplyDamage(TargetPlayer.Get(), AttackDamage, GetController(), this, UDamageType::StaticClass());
}
float ATimeShiftEnemyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (Health) Health->ApplyDamage(Applied);
    return Applied;
}

void ATimeShiftEnemyCharacter::HandleDeath()
{
    GetWorldTimerManager().ClearTimer(ThinkTimer);
    if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
    SetLifeSpan(2.0f);
}