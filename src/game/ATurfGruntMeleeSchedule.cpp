// An ATurfGruntMelee: its schedules (ATurfGruntMeleeSchedule).
#include <new>
#include "game/ATurfGrunt.h"
#include "game/ATurfGruntMeleeBehaviour.h"

ATurfGruntMeleeSchedule::ATurfGruntMeleeSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

ATurfGruntMeleeSchedule::~ATurfGruntMeleeSchedule() {}

void ATurfGruntMeleeSchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    if (a_eTask == ENEMYTASK_Appear)
        ((ATurfGrunt *)m_pOwner)->m_bHidden = TFALSE;
    AEnemySchedule::OnTaskFinished(a_eTask, a_bNoAdvance);
}

TScheduleEntry *ATurfGruntMeleeSchedule::TranslateSchedule(TINT a_eSchedule) { return AEnemySchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfGruntMeleeSchedule_Stripped()
{
    return -1.0f;
}
