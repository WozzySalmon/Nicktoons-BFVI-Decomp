// An AVolcanicGruntMelee: its behaviour (AVolcanicGruntMeleeBehaviour).
#include <new>
#include "game/AVolcanicGruntMeleeBehaviour.h"

AVolcanicGruntMeleeBehaviour::AVolcanicGruntMeleeBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity)
{
}

AVolcanicGruntMeleeBehaviour::~AVolcanicGruntMeleeBehaviour() {}

TINT AVolcanicGruntMeleeBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AVolcanicGruntMeleeBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AVolcanicGruntMeleeBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AVolcanicGruntMeleeBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AVolcanicGruntMeleeBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL AVolcanicGruntMeleeBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TBOOL AVolcanicGruntMeleeBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TFLOAT AVolcanicGruntMeleeBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Melee:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AVolcanicGruntMeleeBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AVolcanicGruntMeleeBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AVolcanicGruntMeleeBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AVolcanicGruntMeleeBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AVolcanicGruntMeleeBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT AVolcanicGruntMeleeBehaviour_Stripped()
{
    return -1.0f;
}
