// An ATurfGruntMelee: its behaviour (ATurfGruntMeleeBehaviour).
#include <new>
#include "game/ATurfGrunt.h"
#include "game/ATurfGruntMeleeBehaviour.h"

ATurfGruntMeleeBehaviour::ATurfGruntMeleeBehaviour(ABaseEntity *a_pEntity)
    : ATurfGruntBehaviour(a_pEntity)
{
}

ATurfGruntMeleeBehaviour::~ATurfGruntMeleeBehaviour() {}

TINT ATurfGruntMeleeBehaviour::SelectIdleSchedule()
{
    if (((ATurfGrunt *)m_pOwner)->m_bHidden == TFALSE)
        return ATurfGruntBehaviour::SelectIdleSchedule();
    return AEnemySchedule::ENEMYSCHEDULE_Hidden;
}

TINT ATurfGruntMeleeBehaviour::SelectAttackSchedule()
{
    if (((ATurfGrunt *)m_pOwner)->m_bHidden == TFALSE)
        return ATurfGruntBehaviour::SelectAttackSchedule();
    return AEnemySchedule::ENEMYSCHEDULE_Spawn;
}

TINT ATurfGruntMeleeBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT ATurfGruntMeleeBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT ATurfGruntMeleeBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT ATurfGruntMeleeBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT ATurfGruntMeleeBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL ATurfGruntMeleeBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL ATurfGruntMeleeBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fAttackRangeMin;
        *a_pMax = GetData()->m_fAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT ATurfGruntMeleeBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case 0:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ATurfGruntMeleeBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ATurfGruntMeleeBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ATurfGruntMeleeBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ATurfGruntMeleeBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ATurfGruntMeleeBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
{
    *a_pUnk1 = GetData()->m_afThreat[0];
    *a_pUnk2 = GetData()->m_afThreat[4];
    *a_pUnk3 = GetData()->m_afThreat[1];
    *a_pUnk4 = GetData()->m_afThreat[5];
    *a_pUnk5 = GetData()->m_afThreat[2];
    *a_pUnk6 = GetData()->m_afThreat[3];
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfGruntMeleeBehaviour_Stripped()
{
    return -1.0f;
}
