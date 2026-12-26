// An AFuriousFlora: its behaviour (AFuriousFloraBehaviour).
#include <new>
#include "game/AFuriousFloraBehaviour.h"
#include "game/APlayerEntity.h"

AFuriousFloraBehaviour::AFuriousFloraBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity)
{
}

AFuriousFloraBehaviour::~AFuriousFloraBehaviour() {}

TINT AFuriousFloraBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AFuriousFloraBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AFuriousFloraBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AFuriousFloraBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AFuriousFloraBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TINT AFuriousFloraBehaviour::ChooseAttack(const TVector4 &a_rcPosition, TBOOL a_bSet, TBOOL a_bChooseRange)
{
    if (m_pSelectedEnemy && ((APlayerEntity *)m_pSelectedEnemy)->IsTrapped()) {
        if (a_bSet)
            m_iAttackType = ATTACKTYPE_Bite;
        return m_iAttackType;
    }
    return AAIBehaviour::ChooseAttack(a_rcPosition, a_bSet, a_bChooseRange);
}

TBOOL AFuriousFloraBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Bite:
        *a_pMin = GetData()->m_fChooseAttackRange0Min;
        *a_pMax = GetData()->m_fChooseAttackRange0Max;
        return TTRUE;
    case ATTACKTYPE_Spit:
        *a_pMin = GetData()->m_fChooseAttackRange1Min;
        *a_pMax = GetData()->m_fChooseAttackRange1Max;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL AFuriousFloraBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == ATTACKTYPE_None)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case ATTACKTYPE_Bite:
        *a_pMin = GetData()->m_fAttackRange0Min;
        *a_pMax = GetData()->m_fAttackRange0Max;
        return TTRUE;
    case ATTACKTYPE_Spit:
        *a_pMin = GetData()->m_fAttackRange1Min;
        *a_pMax = GetData()->m_fAttackRange1Max;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT AFuriousFloraBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Bite:
        return GetData()->m_fAttackRangeOptimal0;
    case ATTACKTYPE_Spit:
        return GetData()->m_fAttackRangeOptimal1;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AFuriousFloraBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AFuriousFloraBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AFuriousFloraBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AFuriousFloraBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AFuriousFloraBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT AFuriousFloraBehaviour_Stripped()
{
    return -1.0f;
}
