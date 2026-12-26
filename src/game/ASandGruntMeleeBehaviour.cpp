// An ASandGruntMelee: its behaviour (ASandGruntMeleeBehaviour).
#include <new>
#include "game/ASandGruntMeleeBehaviour.h"

ASandGruntMeleeBehaviour::ASandGruntMeleeBehaviour(ABaseEntity *a_pEntity)
    : ASandGruntBehaviour(a_pEntity)
{
}

ASandGruntMeleeBehaviour::~ASandGruntMeleeBehaviour() {}

TINT ASandGruntMeleeBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT ASandGruntMeleeBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT ASandGruntMeleeBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT ASandGruntMeleeBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT ASandGruntMeleeBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL ASandGruntMeleeBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TBOOL ASandGruntMeleeBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TFLOAT ASandGruntMeleeBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Melee:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ASandGruntMeleeBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ASandGruntMeleeBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ASandGruntMeleeBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ASandGruntMeleeBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ASandGruntMeleeBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT ASandGruntMeleeBehaviour_Stripped()
{
    return -1.0f;
}
