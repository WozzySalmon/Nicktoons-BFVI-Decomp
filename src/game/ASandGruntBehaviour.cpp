// Unit 0x7F0DA858-0x7F0DA93C: the sand grunt's behaviour (ASandGruntBehaviour).

#include <new>
#include "game/ASandGruntBehaviour.h"

ASandGruntBehaviour::ASandGruntBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity)
{
}

ASandGruntBehaviour::~ASandGruntBehaviour() {}

TINT ASandGruntBehaviour::SelectIdleSchedule()
{
    if (((ASandGrunt *)m_pOwner)->m_bHidden == TFALSE)
        return AEnemyBehaviour::SelectIdleSchedule();
    return AEnemySchedule::ENEMYSCHEDULE_Hidden;
}

TINT ASandGruntBehaviour::SelectAttackSchedule()
{
    if (((ASandGrunt *)m_pOwner)->m_bHidden == TFALSE)
        return AEnemyBehaviour::SelectAttackSchedule();
    return AEnemySchedule::ENEMYSCHEDULE_Spawn;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandGruntBehaviour_Stripped()
{
    return -1.0f;
}
