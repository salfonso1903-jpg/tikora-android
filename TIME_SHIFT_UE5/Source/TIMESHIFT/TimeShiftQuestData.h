#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TimeShiftEraManager.h"
#include "TimeShiftQuestData.generated.h"

UCLASS(BlueprintType)
class TIMESHIFT_API UTimeShiftQuestData : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Quest")
    FName QuestId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Quest")
    FText Title;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Quest", meta=(MultiLine=true))
    FText Description;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Quest")
    ETimeShiftEra Era = ETimeShiftEra::Medieval;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Quest", meta=(ClampMin="1"))
    int32 RequiredProgress = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Rewards", meta=(ClampMin="0"))
    int32 RewardGold = 100;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Rewards", meta=(ClampMin="0"))
    int32 RewardExperience = 50;
};