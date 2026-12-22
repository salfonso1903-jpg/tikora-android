#include "TimeShiftPortal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "EngineUtils.h"

ATimeShiftPortal::ATimeShiftPortal()
{
    PrimaryActorTick.bCanEverTick = false;
    PortalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalMesh"));
    SetRootComponent(PortalMesh);
    PortalMesh->SetCollisionProfileName(TEXT("BlockAll"));
    InteractionRadius = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionRadius"));
    InteractionRadius->SetupAttachment(RootComponent);
    InteractionRadius->SetSphereRadius(250.0f);
    InteractionRadius->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionRadius->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionRadius->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}
void ATimeShiftPortal::ActivateNextEra()
{
    for (TActorIterator<ATimeShiftEraManager> It(GetWorld()); It; ++It) { It->CycleEra(); break; }
}
void ATimeShiftPortal::ActivateEra(ETimeShiftEra Era)
{
    for (TActorIterator<ATimeShiftEraManager> It(GetWorld()); It; ++It) { It->SetEra(Era); break; }
}