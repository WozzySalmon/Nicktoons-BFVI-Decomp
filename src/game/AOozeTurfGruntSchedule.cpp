// An AOozeTurfGrunt: its schedules (AOozeTurfGruntSchedule).
#include <new>
#include "game/AOozeTurfGruntBehaviour.h"

AOozeTurfGruntSchedule::AOozeTurfGruntSchedule(ABaseEntity *a_pEntity)
    : ATurfGruntMeleeSchedule(a_pEntity)
{
}

AOozeTurfGruntSchedule::~AOozeTurfGruntSchedule() {}

TScheduleEntry *AOozeTurfGruntSchedule::TranslateSchedule(TINT a_eSchedule) { return ATurfGruntMeleeSchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AOozeTurfGruntSchedule_Stripped()
{
    return -1.0f;
}
