#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimeShiftEraManager.h"
#include "TimeShiftPortal.generated.h"

class UStaticMeshComponent;
class USphereComponent;

UCLASS()
class TIMESHIFT_API ATimeShiftPortal : public AActor
{
    GENERATED_BODY()
public:
    ATimeShiftPortal();
    UFUNCTION(BlueprintCallable, Category="Portal") void ActivateNextEra();
    UFUNCTION(BlueprintCallable, Category="Portal") void ActivateEra(ETimeShiftEra Era);
protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Portal") TObjectPtr<UStaticMeshComponent> PortalMesh;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Portal") TObjectPtr<USphereComponent> InteractionRadius;
};