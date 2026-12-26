// An ASandGruntMissile: its behaviour (ASandGruntMissileBehaviour).
#include <new>
#include "game/ASandGruntMissileBehaviour.h"

ASandGruntMissileBehaviour::ASandGruntMissileBehaviour(ABaseEntity *a_pEntity)
    : ASandGruntBehaviour(a_pEntity)
{
}

ASandGruntMissileBehaviour::~ASandGruntMissileBehaviour() {}

void ASandGruntMissileBehaviour::SelectSchedule()
{
    if (CanChooseSchedule()) {
        ASandGrunt *pOwner = (ASandGrunt *)GetEnemyOwner();
        if (pOwner->m_bHidden == TFALSE && !((ASandGruntMissile *)pOwner)->IsLoaded())
            GetEnemyOwner()->GetSchedule()->StartSchedule(ASandGruntMissileSchedule::SANDGRUNTMISSILESCHEDULE_Reload);
        else
            AEnemyBehaviour::SelectSchedule();
    }
}

TINT ASandGruntMissileBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT ASandGruntMissileBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT ASandGruntMissileBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT ASandGruntMissileBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT ASandGruntMissileBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL ASandGruntMissileBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Ranged:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL ASandGruntMissileBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Ranged:
        *a_pMin = GetData()->m_fAttackRangeMin;
        *a_pMax = GetData()->m_fAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT ASandGruntMissileBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Ranged:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ASandGruntMissileBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ASandGruntMissileBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ASandGruntMissileBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ASandGruntMissileBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ASandGruntMissileBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT ASandGruntMissileBehaviour_Stripped()
{
    return -1.0f;
}
