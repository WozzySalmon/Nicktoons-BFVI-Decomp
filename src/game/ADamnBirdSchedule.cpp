// An ADamnBird: its schedules (ADamnBirdSchedule).
#include <new>
#include "game/ADamnBirdBehaviour.h"

ADamnBirdSchedule::ADamnBirdSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

ADamnBirdSchedule::~ADamnBirdSchedule() {}

TScheduleEntry *ADamnBirdSchedule::TranslateSchedule(TINT a_eSchedule) { return AEnemySchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ADamnBirdSchedule_Stripped()
{
    return -1.0f;
}
