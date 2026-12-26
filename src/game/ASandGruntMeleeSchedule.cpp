// An ASandGruntMelee: its schedules (ASandGruntMeleeSchedule).
#include <new>
#include "game/ASandGruntMeleeBehaviour.h"

ASandGruntMeleeSchedule::ASandGruntMeleeSchedule(ABaseEntity *a_pEntity)
    : ASandGruntSchedule(a_pEntity)
{
}

ASandGruntMeleeSchedule::~ASandGruntMeleeSchedule() {}

TFLOAT ASandGruntMeleeSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case AAIBehaviour::ATTACKTYPE_Melee:
        return GetData()->m_fAttackRecoverTime;
    default:
        return ASandGruntSchedule::GetAttackRecoverTime();
    }
}

TFLOAT ASandGruntMeleeSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT ASandGruntMeleeSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TScheduleEntry *ASandGruntMeleeSchedule::TranslateSchedule(TINT a_eSchedule) { return ASandGruntSchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandGruntMeleeSchedule_Stripped()
{
    return -1.0f;
}
