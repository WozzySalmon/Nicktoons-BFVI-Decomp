// An ASandGruntMissile: its schedules (ASandGruntMissileSchedule).
#include <new>
#include "game/ASandGruntMissileBehaviour.h"

TScheduleTable<1> lbl_800CD6EC;

ASandGruntMissileSchedule::ASandGruntMissileSchedule(ABaseEntity *a_pEntity)
    : ASandGruntSchedule(a_pEntity)
{
}

ASandGruntMissileSchedule::~ASandGruntMissileSchedule() {}

const TScheduleTask ASandGruntMissileSchedule::ms_aReload[] = { { TASK_Reload, -1.0f } };

void ASandGruntMissileSchedule::InitialiseStatic()
{
    lbl_800CD6EC.m_iBase = SANDGRUNTMISSILESCHEDULE_Reload;
    lbl_800CD6EC.m_aEntries[SANDGRUNTMISSILESCHEDULE_Reload - lbl_800CD6EC.m_iBase].Set(SANDGRUNTMISSILESCHEDULE_Reload, ms_aReload, 1, 2,
                                                                                     "SANDGRUNTMISSILESCHEDULE_Reload");
}

TBOOL ASandGruntMissileSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case 2: {
        TVector4 vPoint = m_pEnemyBehaviour->GetEnemyPredictedPosition(TNULL, 0.5f, TNULL);
        if (TVector4::DistanceSq(vPoint, GetEntity()->GetPosition()) >= GetEnemy()->GetFleeRange() * GetEnemy()->GetFleeRange()) {
            OnTaskFinished(2, TFALSE);
            break;
        }
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, GetEnemy()->GetFleeRange(), TTRUE, TTRUE, TTRUE, TTRUE,
                                                TVector4::VEC_ZERO) != 0)
            return TFALSE;
        ((ASandGruntOwner *)m_pOwner)->Unk7F0DA53C(vPoint);
        return StartTask(TASK_Teleport);
    }
    case TASK_Reload:
        GetEnemy()->StartStatesForTask(TASK_Reload);
        break;
    default:
        return ASandGruntSchedule::StartTask(a_eTask);
    }
    return TTRUE;
}

void ASandGruntMissileSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case 2:
        if (TVector4::VEC_ZERO.IsEqual(((ASandGruntOwner *)m_pOwner)->m_vTeleport) != TTRUE)
            ASandGruntSchedule::UpdateTask(TASK_Teleport, a_fDeltaTime);
        break;
    case TASK_Reload:
        if (GetEnemy()->HasFinishedTask(TASK_Reload))
            OnTaskFinished(TASK_Reload, TFALSE);
        break;
    default:
        ASandGruntSchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

TFLOAT ASandGruntMissileSchedule::GetAttackRecoverTime()
{
    switch (m_pEnemyBehaviour->GetCurrentAttackType()) {
    case 1:
        return GetData()->m_fAttackRecoverTime;
    default:
        return ASandGruntSchedule::GetAttackRecoverTime();
    }
}

TFLOAT ASandGruntMissileSchedule::GetGotoAttackTimeLimit() { return GetData()->m_fGotoAttackTimeLimit; }

TFLOAT ASandGruntMissileSchedule::GetGotoAttackTimeUpdate() { return GetData()->m_fGotoAttackTimeUpdate; }

TScheduleEntry *ASandGruntMissileSchedule::TranslateSchedule(TINT a_eSchedule)
{
    TBOOL bInRange = TFALSE;
    if (a_eSchedule >= lbl_800CD6EC.m_iBase)
        bInRange = a_eSchedule < lbl_800CD6EC.m_iBase + 1;
    if (bInRange)
        return &lbl_800CD6EC.m_aEntries[a_eSchedule - lbl_800CD6EC.m_iBase];
    return ASandGruntSchedule::TranslateSchedule(a_eSchedule);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandGruntMissileSchedule_Stripped()
{
    return -1.0f;
}
