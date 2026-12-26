// The ARockMonster: its behaviour (ARockMonsterBehaviour).
#include <new>
#include "game/ARockMonsterBehaviour.h"

ARockMonsterBehaviour::ARockMonsterBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity),
      m_iNumRecoils(0)
{
}

ARockMonsterBehaviour::~ARockMonsterBehaviour() {}

void ARockMonsterBehaviour::ResetComponent()
{
    AEnemyBehaviour::ResetComponent();
    m_iNumRecoils = 0;
}

void ARockMonsterBehaviour::OnScheduleFinished(TINT a_eSchedule, TINT a_iResult)
{
    switch (a_eSchedule) {
    case BASESCHEDULE_Attack:
        GetEnemyOwner()->ResetCollisionFlags();
        AEnemyBehaviour::OnScheduleFinished(BASESCHEDULE_Attack, a_iResult);
        break;
    case BASESCHEDULE_Block:
        m_pSchedule->StartSchedule(BASESCHEDULE_Flee);
        break;
    default:
        AAIBehaviour::OnScheduleFinished(a_eSchedule, a_iResult);
        break;
    }
}

void ARockMonsterBehaviour::JustBeenAttacked(ABaseEntity *a_pAttacker)
{
    AEnemyBehaviour::JustBeenAttacked(a_pAttacker);
    if ((a_pAttacker->GetFlags() & AEntityFlags::FLAG_Player) && m_pSchedule->GetActiveSchedule() == BASESCHEDULE_Recoil) {
        m_iNumRecoils++;
        if (m_iNumRecoils + 1 >= GetData()->m_iMaxRecoils)
            m_pSchedule->StartSchedule(BASESCHEDULE_Block);
    }
}

void ARockMonsterBehaviour::BeenAttackedTimedout()
{
    AAIBehaviour::BeenAttackedTimedout();
    m_iNumRecoils = 0;
}

TINT ARockMonsterBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT ARockMonsterBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT ARockMonsterBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT ARockMonsterBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TBOOL ARockMonsterBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Swing:
        *a_pMin = GetData()->m_fChooseAttackRange0Min;
        *a_pMax = GetData()->m_fChooseAttackRange0Max;
        return TTRUE;
    case ATTACKTYPE_Jump:
        *a_pMin = GetData()->m_fChooseAttackRange2Min;
        *a_pMax = GetData()->m_fChooseAttackRange2Max;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL ARockMonsterBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Swing:
        *a_pMin = GetData()->m_fAttackRange0Min;
        *a_pMax = GetData()->m_fAttackRange0Max;
        return TTRUE;
    case ATTACKTYPE_Jump:
        *a_pMin = GetData()->m_fAttackRange2Min;
        *a_pMax = GetData()->m_fAttackRange2Max;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT ARockMonsterBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Swing:
        return GetData()->m_fAttackRangeOptimal0;
    case ATTACKTYPE_Jump:
        return GetData()->m_fAttackRangeOptimal2;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ARockMonsterBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ARockMonsterBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ARockMonsterBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ARockMonsterBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ARockMonsterBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
{
    *a_pHitFactor = GetData()->m_afThreat[0];
    *a_pHumanFactor = GetData()->m_afThreat[4];
    *a_pHealthFactor = GetData()->m_afThreat[1];
    *a_pDistanceFactor = GetData()->m_afThreat[5];
    *a_pFrustrationFactor = GetData()->m_afThreat[2];
    *a_pTargetFactor = GetData()->m_afThreat[3];
}

TINT ARockMonsterBehaviour::ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange)
{
    TINT iType = AAIBehaviour::ChooseAttack(a_rcPosition, a_bSet, a_bChooseRange);
    TBOOL bMelee = TFALSE;
    if (iType == 2) {
        if (GetNumFinished(BASESCHEDULE_Attack, TNULL) > 0 && m_iSurroundResult != SURROUNDRESULT_Found)
            bMelee = TTRUE;
        bMelee = bMelee || ((ARockMonster *)m_pOwner)->m_iNumBadJumps > 3;
    }
    if (bMelee) {
        iType = 0;
        if (a_bSet)
            m_iAttackType = ATTACKTYPE_Swing;
    }
    return iType;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ARockMonsterBehaviour_Stripped()
{
    return -1.0f;
}
