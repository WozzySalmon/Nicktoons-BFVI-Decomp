// The ASandMonster: its behaviour (ASandMonsterBehaviour).
#include <new>
#include "game/ASandMonsterBehaviour.h"

ASandMonsterBehaviour::ASandMonsterBehaviour(ABaseEntity *a_pEntity)
    : ASandGruntBehaviour(a_pEntity)
{
}

ASandMonsterBehaviour::~ASandMonsterBehaviour() {}

ABaseEntity *ASandMonsterBehaviour::SelectEnemy()
{
    ABaseEntity *pEnemy = ((ASandMonster *)m_pOwner)->GetBreathVictim();
    if (!pEnemy)
        pEnemy = AEnemyBehaviour::SelectEnemy();
    return pEnemy;
}

TINT ASandMonsterBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT ASandMonsterBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT ASandMonsterBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT ASandMonsterBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TBOOL ASandMonsterBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Jump:
        *a_pMin = GetData()->m_fChooseAttackRange0Min;
        *a_pMax = GetData()->m_fChooseAttackRange0Max;
        break;
    case ATTACKTYPE_Breath:
        *a_pMin = GetData()->m_fChooseAttackRange1Min;
        *a_pMax = GetData()->m_fChooseAttackRange1Max;
        break;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
    return TTRUE;
}

TBOOL ASandMonsterBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Jump:
        *a_pMin = GetData()->m_fAttackRange0Min;
        *a_pMax = GetData()->m_fAttackRange0Max;
        break;
    case ATTACKTYPE_Breath:
        *a_pMin = GetData()->m_fAttackRange1Min;
        *a_pMax = GetData()->m_fAttackRange1Max;
        break;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
    return TTRUE;
}

TFLOAT ASandMonsterBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Jump:
        return GetData()->m_fAttackRangeOptimal0;
    case ATTACKTYPE_Breath:
        return GetData()->m_fAttackRangeOptimal1;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

void ASandMonsterBehaviour::SelectSchedule()
{
    if (CanChooseSchedule()) {
        if (((ASandMonster *)m_pOwner)->CheckAttackFailed())
            GetEnemyOwner()->GetSchedule()->StartSchedule(BASESCHEDULE_Patrol);
        else
            AEnemyBehaviour::SelectSchedule();
    }
}

TINT ASandMonsterBehaviour::GetAttackTypeForRanges(TINT a_iRanges)
{
    ASandMonster *pOwner = (ASandMonster *)m_pOwner;
    if (pOwner->HasVictim())
        return 0;
    if (pOwner->IsBreathOver())
        return 1;
    return -1;
}

void ASandMonsterBehaviour::OnScheduleFinished(TINT a_eSchedule, TINT a_iResult)
{
    if (a_eSchedule == BASESCHEDULE_Attack && m_iAttackType == ATTACKTYPE_Breath && a_iResult == 1) {
        ASandMonster *pOwner = (ASandMonster *)m_pOwner;
        if (!pOwner->IsBreathOver())
            pOwner->StopBreath();
    }
    AEnemyBehaviour::OnScheduleFinished(a_eSchedule, a_iResult);
}

TFLOAT ASandMonsterBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ASandMonsterBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ASandMonsterBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ASandMonsterBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ASandMonsterBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT ASandMonsterBehaviour_Stripped()
{
    return -1.0f;
}
