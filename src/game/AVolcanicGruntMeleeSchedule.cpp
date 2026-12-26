// An AVolcanicGruntMelee: its schedules (AVolcanicGruntMeleeSchedule).
#include <new>
#include "game/AVolcanicGruntMeleeBehaviour.h"

AVolcanicGruntMeleeSchedule::AVolcanicGruntMeleeSchedule(ABaseEntity *a_pEntity)
    : ASandGruntMeleeSchedule(a_pEntity)
{
}

AVolcanicGruntMeleeSchedule::~AVolcanicGruntMeleeSchedule() {}

TFLOAT AVolcanicGruntMeleeSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case AAIBehaviour::ATTACKTYPE_Melee:
        return GetData()->m_fAttackRecoverTime;
    default:
        return AEnemySchedule::GetAttackRecoverTime();
    }
}

TFLOAT AVolcanicGruntMeleeSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT AVolcanicGruntMeleeSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TScheduleEntry *AVolcanicGruntMeleeSchedule::TranslateSchedule(TINT a_eSchedule) { return ASandGruntMeleeSchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVolcanicGruntMeleeSchedule_Stripped()
{
    return -1.0f;
}
