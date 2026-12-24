// The base of the turf grunts' behaviour.
#include <new>
#include "game/ATurfGrunt.h"
#include "game/ATurfGruntBehaviour.h"

ATurfGruntBehaviour::ATurfGruntBehaviour(ABaseEntity *a_pEntity) : AEnemyBehaviour(a_pEntity) {}

ATurfGruntBehaviour::~ATurfGruntBehaviour() {}

TINT ATurfGruntBehaviour::SelectIdleSchedule()
{
    if (((ATurfGrunt *)m_pOwner)->m_bHidden)
        return 31;
    return AEnemyBehaviour::SelectIdleSchedule();
}

TINT ATurfGruntBehaviour::SelectAttackSchedule()
{
    if (((ATurfGrunt *)m_pOwner)->m_bHidden)
        return 25;
    return AEnemyBehaviour::SelectAttackSchedule();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfGruntBehaviour_Stripped()
{
    return -1.0f;
}
