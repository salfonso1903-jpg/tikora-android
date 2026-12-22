#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimeShiftQuestComponent.generated.h"

class UTimeShiftQuestData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTimeShiftQuestChanged, UTimeShiftQuestData*, Quest);

UCLASS(ClassGroup=(TimeShift), meta=(BlueprintSpawnableComponent))
class TIMESHIFT_API UTimeShiftQuestComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UTimeShiftQuestComponent();
    UPROPERTY(BlueprintAssignable, Category="Quest") FTimeShiftQuestChanged OnQuestStarted;
    UPROPERTY(BlueprintAssignable, Category="Quest") FTimeShiftQuestChanged OnQuestCompleted;
    UFUNCTION(BlueprintCallable, Category="Quest") bool StartQuest(UTimeShiftQuestData* Quest);
    UFUNCTION(BlueprintCallable, Category="Quest") void AddProgress(int32 Amount = 1);
    UFUNCTION(BlueprintCallable, Category="Quest") bool ClaimReward(int32& OutGold, int32& OutExperience);
    UFUNCTION(BlueprintPure, Category="Quest") int32 GetProgress() const { return Progress; }
    UFUNCTION(BlueprintPure, Category="Quest") UTimeShiftQuestData* GetActiveQuest() const { return ActiveQuest; }
private:
    UPROPERTY(Transient) TObjectPtr<UTimeShiftQuestData> ActiveQuest;
    int32 Progress = 0;
    bool bRewardClaimed = false;
};