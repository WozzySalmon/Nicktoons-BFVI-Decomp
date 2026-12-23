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
    ABaseEntity *pEnemy = ((ASandMonsterOwner *)m_pOwner)->Unk7F0D92B8();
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
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fChooseAttackRange0Min;
        *a_pMax = GetData()->m_fChooseAttackRange0Max;
        break;
    case 1:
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
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fAttackRange0Min;
        *a_pMax = GetData()->m_fAttackRange0Max;
        break;
    case 1:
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
    case 0:
        return GetData()->m_fAttackRangeOptimal0;
    case 1:
        return GetData()->m_fAttackRangeOptimal1;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

void ASandMonsterBehaviour::SelectSchedule()
{
    if (Unk7F0D0668()) {
        if (((ASandMonsterOwner *)m_pOwner)->Unk7F0D920C())
            GetEnemyOwner()->GetSchedule()->StartSchedule(BASESCHEDULE_Patrol);
        else
            AEnemyBehaviour::SelectSchedule();
    }
}

TINT ASandMonsterBehaviour::GetAttackTypeForRanges(TINT a_iRanges)
{
    ASandMonsterOwner *pOwner = (ASandMonsterOwner *)m_pOwner;
    if (pOwner->Unk7F0D9234())
        return 0;
    if (pOwner->Unk7F0D9268())
        return 1;
    return -1;
}

void ASandMonsterBehaviour::OnScheduleFinished(TINT a_eSchedule, TINT a_iResult)
{
    if (a_eSchedule == BASESCHEDULE_Attack && m_iAttackType == 1 && a_iResult == 1) {
        ASandMonsterOwner *pOwner = (ASandMonsterOwner *)m_pOwner;
        if (!pOwner->Unk7F0D9268())
            pOwner->Unk7F0D9294();
    }
    AEnemyBehaviour::OnScheduleFinished(a_eSchedule, a_iResult);
}

TFLOAT ASandMonsterBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ASandMonsterBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ASandMonsterBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ASandMonsterBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ASandMonsterBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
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
static TSTRIPPED TFLOAT ASandMonsterBehaviour_Stripped()
{
    return -1.0f;
}
