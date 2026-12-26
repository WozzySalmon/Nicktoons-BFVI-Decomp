// An AVolcanicGruntMissile: its behaviour (AVolcanicGruntMissileBehaviour).
#include <new>
#include "game/AVolcanicGruntMissileBehaviour.h"

AVolcanicGruntMissileBehaviour::AVolcanicGruntMissileBehaviour(ABaseEntity *a_pEntity)
    : ASandGruntMissileBehaviour(a_pEntity)
{
}

AVolcanicGruntMissileBehaviour::~AVolcanicGruntMissileBehaviour() {}

TINT AVolcanicGruntMissileBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AVolcanicGruntMissileBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AVolcanicGruntMissileBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AVolcanicGruntMissileBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AVolcanicGruntMissileBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL AVolcanicGruntMissileBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TBOOL AVolcanicGruntMissileBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TFLOAT AVolcanicGruntMissileBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case ATTACKTYPE_Ranged:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return ASandGruntMissileBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AVolcanicGruntMissileBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AVolcanicGruntMissileBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AVolcanicGruntMissileBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AVolcanicGruntMissileBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AVolcanicGruntMissileBehaviour::GetThreatFactors(TFLOAT *a_pHitFactor, TFLOAT *a_pHumanFactor, TFLOAT *a_pHealthFactor, TFLOAT *a_pDistanceFactor, TFLOAT *a_pFrustrationFactor, TFLOAT *a_pTargetFactor)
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
static TSTRIPPED TFLOAT AVolcanicGruntMissileBehaviour_Stripped()
{
    return -1.0f;
}
