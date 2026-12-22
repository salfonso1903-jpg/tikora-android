#include "TimeShiftCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Animation/AnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "TimeShiftEraManager.h"
#include "EngineUtils.h"
#include "Engine/Engine.h"

ATimeShiftCharacter::ATimeShiftCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    Health = CreateDefaultSubobject<UTimeShiftHealthComponent>(TEXT("Health"));
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 0.0f, 540.0f);
    GetCharacterMovement()->MaxWalkSpeed = 440.0f;
    GetCharacterMovement()->JumpZVelocity = 560.0f;
    GetCharacterMovement()->AirControl = 0.30f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 65.0f, 75.0f);
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 12.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ATimeShiftCharacter::BeginPlay()
{
    Super::BeginPlay();
}

float ATimeShiftCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (Health) Health->ApplyDamage(Applied);
    return Applied;
}

void ATimeShiftCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ATimeShiftCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ATimeShiftCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ATimeShiftCharacter::TurnCamera);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ATimeShiftCharacter::LookCamera);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &ATimeShiftCharacter::Attack);
    PlayerInputComponent->BindAction(TEXT("CycleEra"), IE_Pressed, this, &ATimeShiftCharacter::CycleEra);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ATimeShiftCharacter::Interact);
}

void ATimeShiftCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
}

void ATimeShiftCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value)) return;
    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
}

void ATimeShiftCharacter::TurnCamera(float Value)
{
    AddControllerYawInput(Value);
}

void ATimeShiftCharacter::LookCamera(float Value)
{
    AddControllerPitchInput(Value);
}

void ATimeShiftCharacter::Attack()
{
    if (!Controller || !GetWorld()) return;
    const float Now = GetWorld()->GetTimeSeconds();
    if (Now - LastAttackTime < AttackCooldown) return;
    LastAttackTime = Now;

    if (AttackMontage) PlayAnimMontage(AttackMontage);

    FVector ViewLocation;
    FRotator ViewRotation;
    Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
    const FVector End = ViewLocation + ViewRotation.Vector() * AttackRange;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(TimeShiftMelee), false, this);
    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, End, ECC_Pawn, Params) && Hit.GetActor())
    {
        UGameplayStatics::ApplyPointDamage(
            Hit.GetActor(), AttackDamage, ViewRotation.Vector(), Hit,
            GetController(), this, UDamageType::StaticClass());
    }
}

void ATimeShiftCharacter::CycleEra()
{
    for (TActorIterator<ATimeShiftEraManager> It(GetWorld()); It; ++It)
    {
        It->CycleEra();
        break;
    }
}

void ATimeShiftCharacter::Interact()
{
    // Blueprint extension point: talk to NPCs, mount a horse, use a portal or open a door.
    const FVector Start = FollowCamera->GetComponentLocation();
    const FVector End = Start + FollowCamera->GetForwardVector() * 450.0f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(TimeShiftInteract), false, this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.GetActor())
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1, 1.5f, FColor::Cyan,
                FString::Printf(TEXT("Etkilesim: %s"), *Hit.GetActor()->GetName()));
        }
    }
}