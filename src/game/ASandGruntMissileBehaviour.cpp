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
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 1:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL ASandGruntMissileBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 1:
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
    case 1:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ASandGruntMissileBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ASandGruntMissileBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ASandGruntMissileBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ASandGruntMissileBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ASandGruntMissileBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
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
static TSTRIPPED TFLOAT ASandGruntMissileBehaviour_Stripped()
{
    return -1.0f;
}
