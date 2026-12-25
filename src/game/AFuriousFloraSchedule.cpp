// An AFuriousFlora: its schedules (AFuriousFloraSchedule).
#include <new>
#include "game/AFuriousFloraBehaviour.h"

AFuriousFloraSchedule::AFuriousFloraSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

AFuriousFloraSchedule::~AFuriousFloraSchedule() {}

TScheduleEntry *AFuriousFloraSchedule::TranslateSchedule(TINT a_eSchedule) { return AEnemySchedule::TranslateSchedule(a_eSchedule); }

void AFuriousFloraSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    if (GetEnemy()->m_iEntityState == 1 && a_eTask == BASETASK_Idle)
        return;
    AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AFuriousFloraSchedule_Stripped()
{
    return -1.0f;
}
