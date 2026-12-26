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
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Melee:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL ATurfGruntMeleeBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Melee:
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
    case ATTACKTYPE_Melee:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ATurfGruntMeleeBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ATurfGruntMeleeBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ATurfGruntMeleeBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ATurfGruntMeleeBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ATurfGruntMeleeBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
{
    *a_pHitFactor = GetData()->m_afThreat[0];
    *a_pHumanFactor = GetData()->m_afThreat[4];
    *a_pHealthFactor = GetData()->m_afThreat[1];
    *a_pDistanceFactor = GetData()->m_afThreat[5];
    *a_pFrustrationFactor = GetData()->m_afThreat[2];
    *a_pTargetFactor = GetData()->m_afThreat[3];
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATurfGruntMeleeBehaviour_Stripped()
{
    return -1.0f;
}
