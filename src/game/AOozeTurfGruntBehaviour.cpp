// An AOozeTurfGrunt: its behaviour (AOozeTurfGruntBehaviour).
#include <new>
#include "game/AOozeTurfGruntBehaviour.h"

AOozeTurfGruntBehaviour::AOozeTurfGruntBehaviour(ABaseEntity *a_pEntity)
    : ATurfGruntMeleeBehaviour(a_pEntity)
{
}

AOozeTurfGruntBehaviour::~AOozeTurfGruntBehaviour() {}

TINT AOozeTurfGruntBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AOozeTurfGruntBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AOozeTurfGruntBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AOozeTurfGruntBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AOozeTurfGruntBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL AOozeTurfGruntBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return ATurfGruntMeleeBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL AOozeTurfGruntBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fAttackRangeMin;
        *a_pMax = GetData()->m_fAttackRangeMax;
        return TTRUE;
    default:
        return ATurfGruntMeleeBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT AOozeTurfGruntBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case 0:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return ATurfGruntMeleeBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AOozeTurfGruntBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AOozeTurfGruntBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AOozeTurfGruntBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AOozeTurfGruntBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AOozeTurfGruntBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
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
static TSTRIPPED TFLOAT AOozeTurfGruntBehaviour_Stripped()
{
    return -1.0f;
}
