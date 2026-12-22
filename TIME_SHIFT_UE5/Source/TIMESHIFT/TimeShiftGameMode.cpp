#include "TimeShiftGameMode.h"
#include "TimeShiftCharacter.h"

ATimeShiftGameMode::ATimeShiftGameMode()
{
    DefaultPawnClass = ATimeShiftCharacter::StaticClass();
}