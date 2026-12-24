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
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 1:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return ASandGruntMissileBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL AVolcanicGruntMissileBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 1:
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
    case 1:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return ASandGruntMissileBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AVolcanicGruntMissileBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AVolcanicGruntMissileBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AVolcanicGruntMissileBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AVolcanicGruntMissileBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AVolcanicGruntMissileBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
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
static TSTRIPPED TFLOAT AVolcanicGruntMissileBehaviour_Stripped()
{
    return -1.0f;
}
