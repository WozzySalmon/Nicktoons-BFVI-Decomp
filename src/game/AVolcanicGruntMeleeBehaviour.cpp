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
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL AVolcanicGruntMeleeBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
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
    case 0:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AVolcanicGruntMeleeBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AVolcanicGruntMeleeBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AVolcanicGruntMeleeBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AVolcanicGruntMeleeBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AVolcanicGruntMeleeBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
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
static TSTRIPPED TFLOAT AVolcanicGruntMeleeBehaviour_Stripped()
{
    return -1.0f;
}
