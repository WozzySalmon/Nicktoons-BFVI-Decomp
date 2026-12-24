// An AInsectGuard: its behaviour (AInsectGuardBehaviour).
#include <new>
#include "game/AInsectGuardBehaviour.h"

AInsectGuardBehaviour::AInsectGuardBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity)
{
}

AInsectGuardBehaviour::~AInsectGuardBehaviour() {}

void AInsectGuardBehaviour::AddedNewEnemy(Enemy *a_pEnemy)
{
    AEnemyBehaviour::AddedNewEnemy(a_pEnemy);
    if (m_oEnemies.Size() == 1) {
        if (!GetSelectedEnemy())
            SetSelectedEnemy(a_pEnemy->m_pEnemy);
        m_pSchedule->StartSchedule(AInsectGuardSchedule::INSECTGUARDSCHEDULE_WarnEnemy);
    }
}

TINT AInsectGuardBehaviour::GetIdleType() { return GetData()->m_iIdleType; }

TINT AInsectGuardBehaviour::GetAttackType() { return GetData()->m_iAttackType; }

TINT AInsectGuardBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }

TINT AInsectGuardBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }

TINT AInsectGuardBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL AInsectGuardBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TBOOL AInsectGuardBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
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

TFLOAT AInsectGuardBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case 0:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT AInsectGuardBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }

TFLOAT AInsectGuardBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }

TFLOAT AInsectGuardBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }

TINT AInsectGuardBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void AInsectGuardBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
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
static TSTRIPPED TFLOAT AInsectGuardBehaviour_Stripped()
{
    return -1.0f;
}
