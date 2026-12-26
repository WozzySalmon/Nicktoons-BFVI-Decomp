// An AOozeSandGrunt: its behaviour (AOozeSandGruntBehaviour).
#include <new>
#include "game/AOozeSandGruntBehaviour.h"

AOozeSandGruntBehaviour::AOozeSandGruntBehaviour(ABaseEntity *a_pEntity)
    : ASandGruntMissileBehaviour(a_pEntity)
{
}

AOozeSandGruntBehaviour::~AOozeSandGruntBehaviour() {}

TINT AOozeSandGruntBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AOozeSandGruntBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AOozeSandGruntBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AOozeSandGruntBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AOozeSandGruntBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL AOozeSandGruntBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Ranged:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return ASandGruntMissileBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL AOozeSandGruntBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Ranged:
        *a_pMin = GetData()->m_fAttackRangeMin;
        *a_pMax = GetData()->m_fAttackRangeMax;
        return TTRUE;
    default:
        return ASandGruntMissileBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT AOozeSandGruntBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Ranged:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return ASandGruntMissileBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AOozeSandGruntBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AOozeSandGruntBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AOozeSandGruntBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AOozeSandGruntBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AOozeSandGruntBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT AOozeSandGruntBehaviour_Stripped()
{
    return -1.0f;
}
