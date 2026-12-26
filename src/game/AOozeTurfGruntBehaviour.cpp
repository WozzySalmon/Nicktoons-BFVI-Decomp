// An AOozeTurfGrunt: its behaviour (AOozeTurfGruntBehaviour).
#include <new>
#include "game/AOozeTurfGruntBehaviour.h"

AOozeTurfGruntBehaviour::AOozeTurfGruntBehaviour(ABaseEntity *a_pEntity)
    : ATurfGruntMeleeBehaviour(a_pEntity)
{
}

AOozeTurfGruntBehaviour::~AOozeTurfGruntBehaviour() {}

TINT AOozeTurfGruntBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AOozeTurfGruntBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AOozeTurfGruntBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AOozeTurfGruntBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AOozeTurfGruntBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL AOozeTurfGruntBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Melee:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return ATurfGruntMeleeBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL AOozeTurfGruntBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Melee:
        *a_pMin = GetData()->m_fAttackRangeMin;
        *a_pMax = GetData()->m_fAttackRangeMax;
        return TTRUE;
    default:
        return ATurfGruntMeleeBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT AOozeTurfGruntBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Melee:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return ATurfGruntMeleeBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AOozeTurfGruntBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AOozeTurfGruntBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AOozeTurfGruntBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AOozeTurfGruntBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AOozeTurfGruntBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT AOozeTurfGruntBehaviour_Stripped()
{
    return -1.0f;
}
