// The base of the turf grunts' behaviour.
#include <new>
#include "game/ATurfGrunt.h"
#include "game/TUnk7F164580.h"

TUnk7F164580::TUnk7F164580(ABaseEntity *a_pEntity) : AEnemyBehaviour(a_pEntity) {}

TUnk7F164580::~TUnk7F164580() {}

TINT TUnk7F164580::SelectIdleSchedule()
{
    if (((ATurfGrunt *)m_pOwner)->m_bHidden)
        return 31;
    return AEnemyBehaviour::SelectIdleSchedule();
}

TINT TUnk7F164580::SelectAttackSchedule()
{
    if (((ATurfGrunt *)m_pOwner)->m_bHidden)
        return 25;
    return AEnemyBehaviour::SelectAttackSchedule();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F164580_Stripped()
{
    return -1.0f;
}
