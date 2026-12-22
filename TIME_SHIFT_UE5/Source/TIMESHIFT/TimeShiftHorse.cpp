#include "TimeShiftHorse.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"

ATimeShiftHorse::ATimeShiftHorse()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    GetCharacterMovement()->MaxWalkSpeed = 650.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
}

bool ATimeShiftHorse::Mount(ACharacter* Rider)
{
    if (!HasAuthority() || !IsValid(Rider) || IsValid(CurrentRider) || Rider == this) return false;
    USkeletalMeshComponent* RiderMesh = Rider->GetMesh();
    if (!RiderMesh || !GetMesh()) return false;

    CurrentRider = Rider;
    Rider->GetCharacterMovement()->StopMovementImmediately();
    Rider->GetCharacterMovement()->DisableMovement();
    Rider->SetActorEnableCollision(false);

    const FName Socket = GetMesh()->DoesSocketExist(SaddleSocket) ? SaddleSocket : NAME_None;
    Rider->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, Socket);
    Rider->SetActorRelativeLocation(FVector(0.0f, 0.0f, 90.0f));
    Rider->SetActorRelativeRotation(FRotator::ZeroRotator);
    return true;
}

void ATimeShiftHorse::Dismount()
{
    if (!HasAuthority() || !IsValid(CurrentRider)) return;
    ACharacter* Rider = CurrentRider;
    Rider->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    Rider->SetActorEnableCollision(true);
    Rider->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    Rider->SetActorLocation(GetActorLocation() + GetActorRightVector() * DismountOffset.Y + FVector(0,0,DismountOffset.Z));
    CurrentRider = nullptr;
}