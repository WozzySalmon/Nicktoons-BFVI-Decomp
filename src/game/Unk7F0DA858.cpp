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
    if (((ASandGruntOwner *)m_pOwner)->m_iUnk1F4 == 0)
        return AEnemyBehaviour::SelectIdleSchedule();
    return AEnemySchedule::ENEMYSCHEDULE_Hidden;
}

TINT ASandGruntBehaviour::SelectAttackSchedule()
{
    if (((ASandGruntOwner *)m_pOwner)->m_iUnk1F4 == 0)
        return AEnemyBehaviour::SelectAttackSchedule();
    return AEnemySchedule::ENEMYSCHEDULE_Spawn;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F0DA858_Stripped()
{
    return -1.0f;
}
