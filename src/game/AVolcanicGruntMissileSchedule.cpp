// An AVolcanicGruntMissile: its schedules (AVolcanicGruntMissileSchedule).
#include <new>
#include "game/AVolcanicGruntMissileBehaviour.h"

AVolcanicGruntMissileSchedule::AVolcanicGruntMissileSchedule(ABaseEntity *a_pEntity)
    : ASandGruntMissileSchedule(a_pEntity)
{
}

AVolcanicGruntMissileSchedule::~AVolcanicGruntMissileSchedule() {}

TFLOAT AVolcanicGruntMissileSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case AAIBehaviour::ATTACKTYPE_Ranged:
        return GetData()->m_fAttackRecoverTime;
    default:
        return AEnemySchedule::GetAttackRecoverTime();
    }
}

TFLOAT AVolcanicGruntMissileSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT AVolcanicGruntMissileSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TScheduleEntry *AVolcanicGruntMissileSchedule::TranslateSchedule(TINT a_eSchedule) { return ASandGruntMissileSchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVolcanicGruntMissileSchedule_Stripped()
{
    return -1.0f;
}
