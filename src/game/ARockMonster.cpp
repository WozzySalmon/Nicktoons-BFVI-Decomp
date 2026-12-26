// Unit 0x7F0DE2E8-0x7F0DF6CC: ARockMonster.
#include <new>
#include "game/AEnemySchedule.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/APathfindingComponent.h"
#include "game/ARockMonster.h"
#include "game/ARockMonsterBehaviour.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/AAttackMessage.h"
#include "toshi/TMemory.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"


TDEFINE_CLASS(ARockMonster, AEnemy, 0x10000, 16);

static ACharEntity::TurnSettings s_oTurnSettings = { 0.05f, g_fPi, 0.1f, 4.0f, 4.0f };

ARockMonster::ARockMonster()
    : m_iUnused1F0(0), m_iOldCollisionMask(0), m_iOldCollisionGroup(0), m_iNumBadJumps(0), m_fBadJumpTimer(0.0f)
{
}

void ARockMonster::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    m_iNumBadJumps = 0;
    if (a_bActive)
        GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Spawn);
}

void ARockMonster::CreateBehaviour() { m_pBehaviour = new ARockMonsterBehaviour(this); }

void ARockMonster::CreateSchedule() { m_pSchedule = new ARockMonsterSchedule(this); }

void ARockMonster::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    if (m_fBadJumpTimer > 0.0f) {
        m_fBadJumpTimer -= a_fDeltaTime;
        if (m_fBadJumpTimer <= 0.0f)
            ResetBadJumps();
    }
}

void ARockMonster::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_SwingStart:
        ResetBadJumps();
        break;
    case STATE_SwingHit:
        CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_RockMonsterSwing, -1.0f, GetData()->m_fSwingRadius, 0.2f, 0.0f, GetData()->m_iAttackDamage,
                            GetData()->m_iAttackRecoil);
        break;
    case STATE_JumpUp:
    case STATE_JumpFly:
    case STATE_Appear:
        m_iOldCollisionMask = m_iCollisionMask;
        m_iOldCollisionGroup = GetCollisionObject()->m_iGroups;
        m_iCollisionMask = m_iOldCollisionGroup & ~(CollisionMask_Players | CollisionMask_Allies);
        GetCollisionObject()->m_iGroups = m_iOldCollisionGroup & ~(CollisionMask_Players | CollisionMask_Allies);
        break;
    case STATE_JumpLand:
        UpdateJump(0.0f);
        break;
    case STATE_JumpBack:
        GetMotor()->m_fSpeed = GetData()->m_fJumpSpeed;
        break;
    case STATE_JumpStart:
    case STATE_JumpEnd:
        break;
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void ARockMonster::OnLeaveState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_JumpBack:
        GetMotor()->m_fSpeed = GetRunSpeed();
        break;
    case STATE_JumpUp:
    case STATE_JumpFly:
    case STATE_Appear:
        m_iCollisionMask = m_iOldCollisionMask;
        GetCollisionObject()->m_iGroups = m_iOldCollisionGroup;
        break;
    default:
        AEnemy::OnLeaveState(a_iState);
        break;
    }
}

void ARockMonster::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_Touched:
    case AEntityIOPacket::MESSAGE_Touch:
        // Something it touches while it is in the air is hit.
        switch (m_iEntityState) {
        case STATE_JumpUp:
        case STATE_JumpFly:
        case STATE_Appear:
            if (a_pCaller && ((a_pCaller->GetFlags() & AEntityFlags::FLAG_AI) || (a_pCaller->GetFlags() & AEntityFlags::FLAG_Player))) {
                TVector4 vDirection = a_pCaller->GetPosition() - GetPosition();
                vDirection.NormaliseXZ();
                AAttackMessage oHit(AAttackMessage::ATTACK_RockMonsterJump, GetPosition(), GetData()->m_iJumpDamage, GetData()->m_iJumpRecoil, vDirection, 0);
                AdjustAttackMessage(a_pCaller, &oHit);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oHit);
                a_pCaller->HandleEntityIO(this, oPacket);
            }
            break;
        }
        break;
    }
    AEnemy::HandleEntityIO(a_pCaller, a_rcPacket);
}

void ARockMonster::StartStatesForTask(TINT a_eTask)
{
    AEnemy::StartStatesForTask(a_eTask);
    if (a_eTask == BASETASK_Flee)
        InitJumpBackState();
}

TBOOL ARockMonster::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case BASETASK_Flee:
        return UpdateJumpBackState(a_fDeltaTime);
    default:
        return AEnemy::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void ARockMonster::InitAppearState() { SetState(30); }

TBOOL ARockMonster::UpdateAppearState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_Appear: {
        TVector4 vPoint = GetPathPoint();
        if (TVector4::VEC_ZERO == vPoint) {
            if (HasStateFinished())
                SetState(STATE_AppearLand);
        } else if (IsAtLastPathPoint() && TVector4::VEC_ZERO == ((ARockMonsterSchedule *)GetSchedule())->m_vVelocity) {
            SetState(STATE_AppearLand);
        } else {
            CheckAttackCollision();
        }
        break;
    }
    case STATE_AppearLand:
        return HasStateFinished();
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

void ARockMonster::InitAttackState()
{
    switch (GetBehaviour()->GetCurrentAttackType()) {
    case ARockMonsterBehaviour::ATTACKTYPE_Swing:
        SetState(STATE_SwingStart);
        break;
    case ARockMonsterBehaviour::ATTACKTYPE_Jump:
        if (StartJump(TVector4::VEC_ZERO, TFALSE))
            SetState(STATE_JumpStart);
        break;
    default:
        SetState(STATE_Idle);
        break;
    }
}

TBOOL ARockMonster::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    switch (GetBehaviour()->GetCurrentAttackType()) {
    case ARockMonsterBehaviour::ATTACKTYPE_Swing:
        return UpdateSwingState();
    case ARockMonsterBehaviour::ATTACKTYPE_Jump:
        return UpdateJumpAttackState(a_fDeltaTime);
    default:
        return TTRUE;
    }
}

TBOOL ARockMonster::UpdateJumpAttackState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_JumpStart:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        UpdateTurnState(a_fDeltaTime);
        if (HasStateTimedOut())
            SetState(STATE_JumpUp);
        return TFALSE;
    case STATE_JumpUp:
        if (!UpdateJump(a_fDeltaTime))
            SetState(STATE_JumpLand);
        else if (HasPoseFinished())
            SetState(STATE_JumpFly);
        return TFALSE;
    case STATE_JumpFly:
        if (HasStateTimedOut() || !UpdateJump(a_fDeltaTime))
            SetState(STATE_JumpLand);
        return TFALSE;
    case STATE_JumpLand:
        if (HasPoseFinished())
            SetState(STATE_JumpEnd);
        return TFALSE;
    case STATE_JumpEnd:
        return HasStateTimedOut();
    default:
        return TTRUE;
    }
}

TBOOL ARockMonster::UpdateSwingState()
{
    switch (m_iEntityState) {
    case STATE_SwingStart:
        if (m_fStateTime >= GetData()->m_fSwingStartTime)
            SetState(STATE_Swing);
        return TFALSE;
    case STATE_Swing:
        if (HasStateTimedOut())
            SetState(STATE_SwingHit);
        return TFALSE;
    case STATE_SwingHit:
        if (HasPoseFinished())
            SetState(STATE_SwingEnd);
        return TFALSE;
    default:
        return m_fStateTime >= GetData()->m_fSwingEndTime;
    }
}

const ACharEntity::TurnSettings *ARockMonster::GetTurnSettings()
{
    return &s_oTurnSettings;
}

void ARockMonster::UpdateTurnState(TFLOAT a_fDeltaTime)
{
    TINT iState = m_iEntityState;
    if (iState == STATE_Idle || iState == STATE_TurnRight || iState == STATE_TurnLeft) {
        TINT iNewState = STATE_Idle;
        switch (m_iTurnFlags) {
        case TURNFLAG_None:
            break;
        case TURNFLAG_Left:
            iNewState = STATE_TurnLeft;
            break;
        case TURNFLAG_Right:
            iNewState = STATE_TurnRight;
            break;
        }
        if ((iState == STATE_TurnRight || iState == STATE_TurnLeft) && !HasStateFinished())
            iNewState = iState;
        SetState(iNewState);
    }
}

void ARockMonster::InitBlockState() { SetState(32); }

TBOOL ARockMonster::UpdateBlockState(TFLOAT a_fDeltaTime)
{
    return HasStateFinished();
}

void ARockMonster::InitJumpBackState() { SetState(STATE_JumpBack); }

TBOOL ARockMonster::UpdateJumpBackState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_JumpBack:
        m_fJumpTime -= a_fDeltaTime;
        if (m_fJumpTime <= 0.0f)
            SetState(STATE_JumpBackLand);
        break;
    case STATE_JumpBackLand:
        bResult = HasStateFinished();
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

TFLOAT ARockMonster::GetQuicksandScale() { return GetData()->m_fQuicksandScale; }

void ARockMonster::Kill()
{
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Kill, TNULL);
    OnDeath(oPacket);
}

TBOOL ARockMonster::Unk112(ABaseEntity *a_pEntity)
{
    TBOOL bResult = TFALSE;
    if (!(a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) && a_pEntity->IsA(&AVisibleEntity::ms_oClass))
        bResult = TTRUE;
    return bResult;
}

TBOOL ARockMonster::CanJumpAnyway(TVector4 &a_rvGoal, TINT a_iResult)
{
    m_iNumBadJumps++;
    m_fBadJumpTimer = 3.5f;
    return TFALSE;
}

void ARockMonster::ResetBadJumps()
{
    m_iNumBadJumps = 0;
    m_fBadJumpTimer = 0.0f;
}

void ARockMonster::AdjustAttackMessage(ABaseEntity *a_pTarget, void *a_pMessage)
{
    AAttackMessage *pHit = (AAttackMessage *)a_pMessage;
    if (pHit->m_eType == AAttackMessage::ATTACK_RockMonsterJump) {
        // Away to the side of its jump that the target is on.
        const TVector4 &rvRight = m_oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        TVector4 vPosition = GetPosition();
        TVector4 vFacing = m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        TVector4 vTarget = a_pTarget->GetPosition();
        TVector4 vSide = vPosition + rvRight;
        TVector4 vCross1;
        TVector4 vCross2;
        {
            TVector4 vToTarget = vTarget - vPosition;
            vCross1.CrossProduct(vFacing, vToTarget);
        }
        {
            TVector4 vToSide = vSide - vPosition;
            vCross2.CrossProduct(vFacing, vToSide);
        }
        TVector4 vDirection = rvRight;
        if (TVector4::DotProduct3(vCross1, vCross2) < 0.0f) {
            vDirection.x = -vDirection.x;
            vDirection.y = -vDirection.y;
            vDirection.z = -vDirection.z;
        }
        vDirection.w = 1.0f;
        pHit->m_vDirection = vDirection;
    }
}

TBOOL ARockMonster::IsInvulnerable()
{
    switch (m_iEntityState) {
    case STATE_JumpUp:
    case STATE_JumpFly:
    case STATE_JumpLand:
    case STATE_Appear:
    case STATE_Block:
    case STATE_JumpBack:
        return TTRUE;
    default:
        return TFALSE;
    }
}

TBOOL ARockMonster::CanHit(ABaseEntity *a_pEntity)
{
    TBOOL bResult = TFALSE;
    if (a_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) || (a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) || (a_pEntity->GetFlags() & AEntityFlags::FLAG_AI))
        bResult = TTRUE;
    return bResult;
}

const TCHAR *ARockMonster::GetModelName() { return GetData()->m_szModelName; }

TINT ARockMonster::GetMaxLife() { return GetData()->m_iMaxLife; }

void ARockMonster::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

TFLOAT ARockMonster::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }

TFLOAT ARockMonster::GetRunSpeed() { return GetData()->m_fRunSpeed; }

TFLOAT ARockMonster::GetFleeRange() { return GetData()->m_fFleeRange; }

TFLOAT ARockMonster::GetVisualRange() { return GetData()->m_fVisualRange; }

TINT ARockMonster::GetMaxTasks() { return GetData()->m_iMaxTasks; }

TFLOAT ARockMonster::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }

TFLOAT ARockMonster::GetFidgetFreq()
{
    if (m_pBehaviour->HasEnemies())
        return 0.0f;
    return GetData()->m_fFidgetFreq;
}

TFLOAT ARockMonster::GetStepUpHeight()
{
    switch (m_iEntityState) {
    case STATE_JumpStart:
    case STATE_JumpUp:
    case STATE_JumpFly:
    case STATE_JumpLand:
    case STATE_Block:
    case STATE_JumpBack:
    case STATE_JumpBackLand:
        return 0.2f;
    default:
        return 0.2f;
    }
}

TFLOAT ARockMonster::GetJumpSpeed() { return GetData()->m_fAttackJumpSpeed; }

TFLOAT ARockMonster::GetJumpMin() { return GetData()->m_fAttackRange2Min; }

TFLOAT ARockMonster::GetJumpMax() { return GetData()->m_fAttackRange2Max; }

TFLOAT ARockMonster::GetJumpExtra() { return GetData()->m_fJumpExtra; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ARockMonster_Stripped()
{
    return -1.0f;
}

inline TINT ARockMonster::GetSquad() { return 6; }
