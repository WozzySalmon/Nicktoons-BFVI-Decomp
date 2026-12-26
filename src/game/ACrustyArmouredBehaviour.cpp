// An ACrustyArmoured: its behaviour (ACrustyArmouredBehaviour).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACrustyArmouredBehaviour.h"
#include "game/ARandom.h"

ACrustyArmouredBehaviour::ACrustyArmouredBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity),
      m_iNumCharges(0)
{
}

ACrustyArmouredBehaviour::~ACrustyArmouredBehaviour() {}

void ACrustyArmouredBehaviour::OnScheduleFinished(TINT a_eSchedule, TINT a_iResult)
{
    if (a_eSchedule == BASESCHEDULE_Attack) {
        GetEnemyOwner()->ResetCollisionFlags();
        if (m_iAttackType == ATTACKTYPE_Charge) {
            if (a_iResult == 0) {
                m_iNumCharges++;
                if (m_iNumCharges < GetData()->m_iMaxCharges) {
                    m_pSchedule->StartSchedule(BASESCHEDULE_Attack);
                    return;
                }
                ((ACrustyArmoured *)m_pOwner)->m_bLostShell = 0;
                m_iNumCharges = 0;
            } else {
                ((ACrustyArmoured *)m_pOwner)->m_bLostShell = 0;
                m_iNumCharges = 0;
            }
        }
    }
    AEnemyBehaviour::OnScheduleFinished(a_eSchedule, a_iResult);
}

TINT ACrustyArmouredBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT ACrustyArmouredBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT ACrustyArmouredBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT ACrustyArmouredBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT ACrustyArmouredBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TINT ACrustyArmouredBehaviour::ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange)
{
    ACrustyArmoured *pOwner = (ACrustyArmoured *)m_pOwner;
    TINT iType;
    if (pOwner->m_bLostShell && m_iNumCharges < GetData()->m_iMaxCharges)
        iType = 2;
    else {
        iType = AAIBehaviour::ChooseAttack(a_rcPosition, a_bSet, a_bChooseRange);
        if (iType == 0 && pOwner->m_iNumBadJumps > 1)
            iType = 1;
    }
    if (a_bSet)
        m_iAttackType = iType;
    return iType;
}

TBOOL ACrustyArmouredBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Jump:
        *a_pMin = GetData()->m_fChooseAttackRange0Min;
        *a_pMax = GetData()->m_fChooseAttackRange0Max;
        break;
    case ATTACKTYPE_Throw:
        *a_pMin = GetData()->m_fChooseAttackRange1Min;
        *a_pMax = GetData()->m_fChooseAttackRange1Max;
        break;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
    return TTRUE;
}

TBOOL ACrustyArmouredBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Jump:
        *a_pMin = GetData()->m_fAttackRange0Min;
        *a_pMax = GetData()->m_fAttackRange0Max;
        break;
    case ATTACKTYPE_Throw:
        *a_pMin = GetData()->m_fAttackRange1Min;
        *a_pMax = GetData()->m_fAttackRange1Max;
        break;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
    return TTRUE;
}

TFLOAT ACrustyArmouredBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Jump:
        return GetData()->m_fAttackRangeOptimal0;
    case ATTACKTYPE_Throw:
        return GetData()->m_fAttackRangeOptimal1;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ACrustyArmouredBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT ACrustyArmouredBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT ACrustyArmouredBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT ACrustyArmouredBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ACrustyArmouredBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
{
    *a_pHitFactor = GetData()->m_afThreat[0];
    *a_pHumanFactor = GetData()->m_afThreat[4];
    *a_pHealthFactor = GetData()->m_afThreat[1];
    *a_pDistanceFactor = GetData()->m_afThreat[5];
    *a_pFrustrationFactor = GetData()->m_afThreat[2];
    *a_pTargetFactor = GetData()->m_afThreat[3];
}

TINT ACrustyArmouredBehaviour::GetSituation()
{
    return AEnemyBehaviour::GetSituation();
}

void ACrustyArmouredBehaviour::SelectSchedule()
{
    if (CanChooseSchedule()) {
        if (((ACrustyArmoured *)m_pOwner)->m_bHiding != 0)
            GetEnemyOwner()->GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Hidden);
        else if (((ACrustyArmoured *)m_pOwner)->HasTargetShell())
            GetEnemyOwner()->GetSchedule()->StartSchedule(ACrustyArmouredSchedule::CRUSTYARMOUREDSCHEDULE_FindShell);
        else
            AEnemyBehaviour::SelectSchedule();
    }
}

TINT ACrustyArmouredBehaviour::GetAttackTypeForRanges(TINT a_iRanges)
{
    if (a_iRanges == 3)
        return ARandom::GetSingleton()->m_oRandom.GetFloat() >= GetData()->m_fThrowChance;
    return AAIBehaviour::GetAttackTypeForRanges(a_iRanges);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ACrustyArmouredBehaviour_Stripped()
{
    return -1.0f;
}
