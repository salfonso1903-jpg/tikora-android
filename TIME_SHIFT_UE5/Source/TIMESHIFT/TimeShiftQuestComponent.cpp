#include "TimeShiftQuestComponent.h"
#include "TimeShiftQuestData.h"

UTimeShiftQuestComponent::UTimeShiftQuestComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}
bool UTimeShiftQuestComponent::StartQuest(UTimeShiftQuestData* Quest)
{
    if (!Quest || !Quest->QuestId.IsValid() || Quest->RequiredProgress < 1 || ActiveQuest) return false;
    ActiveQuest = Quest;
    Progress = 0;
    bRewardClaimed = false;
    OnQuestStarted.Broadcast(ActiveQuest);
    return true;
}
void UTimeShiftQuestComponent::AddProgress(int32 Amount)
{
    if (!ActiveQuest || bRewardClaimed || Amount <= 0) return;
    const int32 Before = Progress;
    Progress = FMath::Clamp(Progress + Amount, 0, ActiveQuest->RequiredProgress);
    if (Before < ActiveQuest->RequiredProgress && Progress >= ActiveQuest->RequiredProgress)
        OnQuestCompleted.Broadcast(ActiveQuest);
}
bool UTimeShiftQuestComponent::ClaimReward(int32& OutGold, int32& OutExperience)
{
    if (!ActiveQuest || bRewardClaimed || Progress < ActiveQuest->RequiredProgress) return false;
    OutGold = ActiveQuest->RewardGold;
    OutExperience = ActiveQuest->RewardExperience;
    bRewardClaimed = true;
    ActiveQuest = nullptr;
    Progress = 0;
    return true;
}