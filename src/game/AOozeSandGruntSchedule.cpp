// An AOozeSandGrunt: its schedules (AOozeSandGruntSchedule).
#include <new>
#include "game/AOozeSandGruntBehaviour.h"

AOozeSandGruntSchedule::AOozeSandGruntSchedule(ABaseEntity *a_pEntity)
    : ASandGruntMissileSchedule(a_pEntity)
{
}

AOozeSandGruntSchedule::~AOozeSandGruntSchedule() {}

TFLOAT AOozeSandGruntSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case AAIBehaviour::ATTACKTYPE_Ranged:
        return GetData()->m_fAttackRecoverTime;
    default:
        return AEnemySchedule::GetAttackRecoverTime();
    }
}

TFLOAT AOozeSandGruntSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT AOozeSandGruntSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TScheduleEntry *AOozeSandGruntSchedule::TranslateSchedule(TINT a_eSchedule) { return ASandGruntMissileSchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AOozeSandGruntSchedule_Stripped()
{
    return -1.0f;
}
