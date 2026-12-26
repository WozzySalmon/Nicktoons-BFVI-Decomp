// The ARockMonster: its schedules (ARockMonsterSchedule).
#include <new>
#include "game/AAIMoveProbe.h"
#include "game/ARockMonsterBehaviour.h"
#include "game/AAINavigator.h"
#include "game/APathfindingComponent.h"
#include "game/AGndMotorComponent.h"

ARockMonsterSchedule::ARockMonsterSchedule(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity),
      m_vVelocity(TVector4::VEC_ZERO)
{
}

ARockMonsterSchedule::~ARockMonsterSchedule() {}

TBOOL ARockMonsterSchedule::StartTask(TINT a_eTask)
{
    switch (a_eTask) {
    case BASETASK_FaceEnemy:
        OverrideTaskTime(GetData()->m_fFaceEnemyTime);
        break;
    case BASETASK_Flee: {
        TVector4 vPoint;
        if (m_pEnemyBehaviour->GetSurroundPoint(vPoint, TNULL, GetEnemy()->GetFleeRange(), TTRUE, TTRUE, TFALSE, TTRUE,
                                                TVector4::VEC_ZERO) != 0)
            return TFALSE;
        ACharEntity *pOwner = (ACharEntity *)m_pOwner;
        APathfindingComponent *pPathfinding = pOwner->GetPathfinding();
        pPathfinding->m_iCollisionFlags = pOwner->GetPathfinding()->GetCollisionFlags() | 0x20;
        switch (pPathfinding->GetMoveProbe()->CheckGroundMove(pOwner->GetPosition(), vPoint, pPathfinding->GetCollisionFlags())) {
        case AAIMoveProbe::PROBERESULT_None:
        case AAIMoveProbe::PROBERESULT_Object:
        case AAIMoveProbe::PROBERESULT_Wall:
        case AAIMoveProbe::PROBERESULT_NoGround:
            return TFALSE;
        }
        TVector4 vDirection = pOwner->GetPosition() - vPoint;
        vDirection.NormaliseXZ();
        pOwner->GetMotor()->SetFacing(vDirection);
        TFLOAT fTime = TVector4::Distance(pOwner->GetPosition(), vPoint) / GetData()->m_fJumpSpeed;
        GetEnemy()->m_fJumpTime = fTime;
        pOwner->GetMotor()->Launch(vDirection * -GetData()->m_fJumpSpeed, fTime, 0.0f, TFALSE);
        pOwner->StartStatesForTask(a_eTask);
        return TTRUE;
    }
    case ENEMYTASK_Appear: {
        TVector4 vTarget = GetEnemy()->GetPathPoint();
        if (TVector4::VEC_ZERO == vTarget)
            return AEnemySchedule::StartTask(ENEMYTASK_Appear);
        m_vVelocity = vTarget - GetEntity()->GetPosition();
        m_vVelocity.Normalise();
        GetEnemy()->GetMotor()->SetFacing(m_vVelocity);
        m_vVelocity.Multiply(((AEnemy *)m_pOwner)->GetJumpSpeed());
        break;
    }
    }
    return AEnemySchedule::StartTask(a_eTask);
}

void ARockMonsterSchedule::UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime)
{
    switch (a_eTask) {
    case ENEMYTASK_Appear: {
        TVector4 vTarget = GetEnemy()->GetPathPoint();
        if (TVector4::VEC_ZERO == vTarget) {
            AEnemySchedule::UpdateTask(ENEMYTASK_Appear, a_fDeltaTime);
            break;
        }
        if (GetEnemy()->IsAtLastPathPoint()) {
            if (GetEnemy()->HasFinishedTask(ENEMYTASK_Appear)) {
                OnTaskFinished(ENEMYTASK_Appear, TFALSE);
                break;
            }
            if (TVector4::VEC_ZERO.IsEqual(m_vVelocity) != TTRUE &&
                TVector4::DotProduct3(m_vVelocity, vTarget - GetEntity()->GetPosition()) < 0.0f) {
                m_vVelocity = TVector4::VEC_ZERO;
                break;
            }
        } else if (TVector4::DistanceSq(vTarget, GetEntity()->GetPosition()) <= 0.1f ||
                   (TVector4::VEC_ZERO.IsEqual(m_vVelocity) != TTRUE &&
                    TVector4::DotProduct3(m_vVelocity, vTarget - GetEntity()->GetPosition()) < 0.0f)) {
            GetEnemy()->NextPathPoint();
            vTarget = GetEnemy()->GetPathPoint();
            m_vVelocity = vTarget - GetEntity()->GetPosition();
            m_vVelocity.Normalise();
            GetEnemy()->GetMotor()->SetFacing(m_vVelocity);
            m_vVelocity.Multiply(((AEnemy *)m_pOwner)->GetJumpSpeed());
            break;
        }
        ABaseEntity *pOwner = GetEntity();
        pOwner->SetPosition(pOwner->GetPosition() + m_vVelocity * a_fDeltaTime);
        break;
    }
    case BASETASK_Flee:
        if (GetEnemy()->HasFinishedTask(BASETASK_Flee))
            OnTaskFinished(BASETASK_Flee, TFALSE);
        break;
    default:
        AEnemySchedule::UpdateTask(a_eTask, a_fDeltaTime);
        break;
    }
}

void ARockMonsterSchedule::OnTaskFailed(TINT a_eTask)
{
    switch (a_eTask) {
    case BASETASK_Flee:
        GetEnemy()->ResetCollisionFlags();
        break;
    case BASETASK_Attack:
        if (m_pEnemyBehaviour->GetCurrentAttackType() == ARockMonsterBehaviour::ATTACKTYPE_Jump)
            m_pEnemyBehaviour->UpdateFrustration(TFALSE);
        break;
    }
    AEnemySchedule::OnTaskFailed(a_eTask);
}

void ARockMonsterSchedule::OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance)
{
    switch (a_eTask) {
    case BASETASK_Flee:
        GetEnemy()->ResetCollisionFlags();
        break;
    case BASETASK_Attack:
        if (m_pEnemyBehaviour->GetCurrentAttackType() == ARockMonsterBehaviour::ATTACKTYPE_Jump)
            m_pEnemyBehaviour->UpdateFrustration(TTRUE);
        break;
    }
    AEnemySchedule::OnTaskFinished(a_eTask, a_bNoAdvance);
}

TScheduleEntry *ARockMonsterSchedule::TranslateSchedule(TINT a_eSchedule) { return AEnemySchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ARockMonsterSchedule_Stripped()
{
    return -1.0f;
}
