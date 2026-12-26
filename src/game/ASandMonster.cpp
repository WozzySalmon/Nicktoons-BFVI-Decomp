// Unit 0x7F0D78AC-0x7F0D93E4: ASandMonster.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEnemySchedule.h"
#include "game/APlayerEntity.h"
#include "game/AAIJumpTrajectory.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/APathfindingComponent.h"
#include "game/APropQuicksand.h"
#include "game/ASandMonster.h"
#include "game/ASandMonsterBehaviour.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/AAttackMessage.h"
#include "game/ASandBreath.h"
#include "game/AEntityHash.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"

TFLOAT __ieee754_sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf"); // the square root


TDEFINE_CLASS(ASandMonster, ASandGrunt, 0x10000, 16);

ASandMonster::ASandMonster()
    : m_fJumpSpeed(0.0f), m_iMouthNode(-1), m_fStunTimer(-1.0f), m_bStunned(TFALSE), m_iInvulnerable(0), m_iNumHits(0), m_bBlocking(TFALSE),
      m_bCanJump(TFALSE)
{
    m_pBreath = new ASandBreath(this);
}

ASandMonster::~ASandMonster()
{
    delete m_pBreath;
}

void ASandMonster::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    // How fast it must jump to get that high, and how fast to get far enough.
    TFLOAT fSpeed = __ieee754_sqrtf(2.0f * GetData()->m_fJumpHeight * GetData()->m_fJumpGravity);
    GetPathfinding()->m_fJumpSpeed = fSpeed;
    m_fJumpSpeed = GetData()->m_fAttackRange0Max / (fSpeed / GetData()->m_fJumpGravity);
    AEnemy::OnDataLoad();
}

void ASandMonster::Create()
{
    AEnemy::Create();
    m_iMouthNode = GetModelComponent()->m_pModelInstance->GetNode("locator_mouth");
    SetStunned(TFALSE);
    m_iInvulnerable = 0;
    GetPathfinding()->m_fJumpSpeed = 0.0f;
}

void ASandMonster::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    if (a_bActive == TTRUE) {
        SetStunned(TFALSE);
        m_bAttackFailed = m_bBlocking = m_iInvulnerable = TFALSE;
        if (a_bHidden) {
            m_bHidden = a_bActive;
            GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Hidden);
        }
    } else {
        m_pBreath->Stop();
    }
    AEnemy::SetActive(a_bActive, a_bHidden);
}

void ASandMonster::CreateBehaviour() { m_pBehaviour = new ASandMonsterBehaviour(this); }

void ASandMonster::CreateSchedule() { m_pSchedule = new ASandMonsterSchedule(this); }

const TCHAR *ASandMonster::GetModelName() { return GetData()->m_szModelName; }

TINT ASandMonster::GetMaxLife() { return GetData()->m_iMaxLife; }

TFLOAT ASandMonster::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }

TFLOAT ASandMonster::GetRunSpeed() { return GetData()->m_fRunSpeed; }

TFLOAT ASandMonster::GetVisualRange() { return GetData()->m_fVisualRange; }

TINT ASandMonster::GetMaxTasks() { return GetData()->m_iMaxTasks; }

TFLOAT ASandMonster::GetQuicksandScale() { return GetData()->m_fQuicksandScale; }

TFLOAT ASandMonster::GetTrapTime() { return GetData()->m_fTrapTime; }

TFLOAT ASandMonster::GetShakeOffTime() { return GetData()->m_fShakeOffTime; }

TFLOAT ASandMonster::GetShakeDelay() { return GetData()->m_fShakeDelay; }

TFLOAT ASandMonster::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }

void ASandMonster::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (m_iInvulnerable || GetState() == STATE_TeleportIn || GetState() == STATE_TeleportOut)
        return;
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PropAttack) {
        if (!IsStunned()) {
            AAttackMessage *pHit = (AAttackMessage *)a_rcPacket.m_pData;
            if (m_iNumHits > GetData()->m_iMaxHits || m_bBlocking || pHit->m_eType == AAttackMessage::ATTACK_Pound) {
                if (!pHit->m_vDirection.IsNormalised(0.05f)) {
                    pHit->m_vDirection = GetPosition() - pHit->m_vPosition;
                    pHit->m_vDirection.NormaliseXZ();
                }
                PushBack(pHit->m_vDirection);
                if (!m_bBlocking)
                    GetSchedule()->StartSchedule(ASandMonsterSchedule::SANDMONSTERSCHEDULE_BlockMelee);
                return;
            }
            m_iNumHits++;
        }
    }
    AEnemy::HandleEntityIO(a_pCaller, a_rcPacket);
}

void ASandMonster::ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection)
{
    // The big recoils don't throw it.
    if (!IsDead()) {
        if (a_iRecoil == RECOIL_BlownUp)
            a_iRecoil = RECOIL_3;
        else if (a_iRecoil == RECOIL_KnockUp)
            a_iRecoil = RECOIL_2;
    }
    ACharEntity::ApplyRecoil(a_iRecoil, a_rcDirection);
}

TBOOL ASandMonster::IsInvulnerable()
{
    switch (m_iEntityState) {
    case STATE_TeleportIn:
    case STATE_TeleportOut:
        return TTRUE;
    default:
        return ASandGrunt::IsInvulnerable();
    }
}

TBOOL ASandMonster::CanHit(ABaseEntity *a_pEntity)
{
    TBOOL bResult = TFALSE;
    if (a_pEntity->IsFlagged(AEntityFlags::FLAG_Enemy) || (a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) || (a_pEntity->GetFlags() & AEntityFlags::FLAG_AI))
        bResult = TTRUE;
    return bResult;
}

void ASandMonster::PushBack(const TVector4 &a_rcDirection)
{
    TVector4 vVelocity = a_rcDirection;
    vVelocity.Multiply(GetData()->m_fPushSpeed);
    vVelocity.y = 0.0f;
    if (vVelocity.MagnitudeSq() > 0.0f)
        GetMotor()->Launch(vVelocity, GetData()->m_fPushTime, 0.0f, TFALSE);
}

void ASandMonster::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_JumpStart:
        InitJump();
        break;
    case STATE_JumpEnd:
        HitGround(GetPosition() + GetTransform().AsBasisVector4(BASISVECTOR_FORWARD) * 1.2f);
        break;
    case STATE_BreathStart:
        m_pBreath->Start();
        break;
    case STATE_BreathEnd:
        m_pBreath->BeginBreathing();
        break;
    case STATE_BreathRecover:
        m_pBreath->Stop();
        m_bCanJump = TTRUE;
        break;
    case STATE_StunStart:
        SetStunned(TTRUE);
        break;
    case STATE_Stunned:
        m_fStunTimer = GetData()->m_fStunTime;
        break;
    case STATE_StunEnd:
        SetStunned(TFALSE);
        break;
    case STATE_Block:
        m_bBlocking = TTRUE;
        m_iNumHits = 0;
        m_bCanJump = TTRUE;
        break;
    default:
        ASandGrunt::OnEnterState(a_iState);
        break;
    }
}

void ASandMonster::OnLeaveState(TINT a_iState)
{
    ASandGrunt::OnLeaveState(a_iState);
}

void ASandMonster::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pBreath)
        m_pBreath->Update(a_fDeltaTime);
    ASandGrunt::Tick(a_fDeltaTime);
}

void ASandMonster::InitAttackState()
{
    m_bAttackFailed = TFALSE;
    switch (GetBehaviour()->GetCurrentAttackType()) {
    case ASandMonsterBehaviour::ATTACKTYPE_Jump:
        SetState(STATE_JumpStart);
        break;
    case ASandMonsterBehaviour::ATTACKTYPE_Breath:
        SetState(STATE_BreathStart);
        break;
    default:
        SetState(STATE_JumpStart);
        break;
    }
}

TBOOL ASandMonster::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_Jump:
        if (m_oTrajectory.IsActive()) {
            if (m_oTrajectory.Update(a_fDeltaTime * GetData()->m_fJumpTimeScale)) {
                TVector4 vPosition;
                m_oTrajectory.GetPosition(vPosition, 0.0f);
                SetPosition(vPosition);
            }
            TVector4 vVelocity;
            m_oTrajectory.GetVelocity(vVelocity);
            if (vVelocity.y >= 0.0f) {
                m_vLanding = GetPosition();
                SetState(m_iEntityState + 1);
            }
        } else {
            return TTRUE;
        }
        return TFALSE;
    case STATE_JumpHover:
        if (HasStateTimedOut()) {
            SetState(m_iEntityState + 1);
            m_oTrajectory.SetActive(TFALSE);
        } else {
            SetPosition(m_vLanding);
        }
        return TFALSE;
    case STATE_JumpFall:
        if (GetMotor()->IsOnGround(g_fOnGroundTime)) {
            GetMotor()->m_uiFlags &= ~1;
            GetMotor()->m_fSpeed = GetRunSpeed();
            SetState(m_iEntityState + 1);
        }
        return TFALSE;
    case STATE_JumpStart:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
    case STATE_BreathStart:
    case STATE_Breath:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_BreathEnd:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_BreathRecover:
    case STATE_JumpEnd:
    default:
        return HasStateTimedOut();
    }
}

void ASandMonster::InitIdleState()
{
    if (IsStunned())
        SetState(STATE_StunStart);
    else
        SetState(STATE_Idle);
}

TBOOL ASandMonster::UpdateIdleState(TFLOAT a_fDeltaTime)
{
    if (!IsStunned())
        return AEnemy::UpdateIdleState(a_fDeltaTime);
    return TTRUE;
}

void ASandMonster::StartStatesForTask(TINT a_eTask)
{
    switch (a_eTask) {
    case BASETASK_Recoil:
        m_pBreath->Stop();
        if (IsStunned())
            m_fStunTimer = GetData()->m_fStunTime;
        break;
    case ASandMonsterSchedule::TASK_Stunned:
        SetState(STATE_InQuicksand);
        break;
    case ASandMonsterSchedule::TASK_BlockMelee:
        SetState(STATE_Block);
        break;
    }
    if (a_eTask != BASETASK_Recoil)
        m_iNumHits = 0;
    ASandGrunt::StartStatesForTask(a_eTask);
}

void ASandMonster::InitStunState() { SetState(STATE_StunStart); }

TBOOL ASandMonster::UpdateDeathState(TFLOAT a_fDeltaTime)
{
    if (m_pBreath)
        return AEnemy::UpdateDeathState(a_fDeltaTime) && IsBreathOver();
    return AEnemy::UpdateDeathState(a_fDeltaTime);
}

TBOOL ASandMonster::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case ASandMonsterSchedule::TASK_Stunned:
        if (HasStateTimedOut()) {
            ReleaseToWrapper();
            return TTRUE;
        }
        return TFALSE;
    case ASandMonsterSchedule::TASK_BlockMelee: {
        if (GetState() == STATE_Block) {
            if (HasStateTimedOut())
                SetState(STATE_Jump);
            return TFALSE;
        }
        TBOOL bResult = UpdateAttackState(a_fDeltaTime);
        if (bResult)
            m_bBlocking = TFALSE;
        return bResult;
    }
    default:
        return ASandGrunt::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

TBOOL ASandMonster::UpdateStunState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_StunStart:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_Stunned:
        if (m_fStunTimer < 0.0f)
            SetState(STATE_StunEnd);
        else
            m_fStunTimer -= a_fDeltaTime;
        return TFALSE;
    case STATE_StunEnd:
        if (HasStateTimedOut())
            return TTRUE;
    default:
        return HasStateTimedOut();
    }
}

TBOOL ASandMonster::UpdateKnock(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_Recoil1:
    case STATE_Recoil2:
    case STATE_Recoil3:
        if (HasStateTimedOut() == TTRUE) {
            if (IsStunned())
                SetState(STATE_StunStart);
            else
                SetState(STATE_Idle);
            return TTRUE;
        }
        return TFALSE;
    default:
        return AEnemy::UpdateKnock(a_fDeltaTime);
    }
}

const ACharEntity::TurnSettings *ASandMonster::GetTurnSettings()
{
    static TurnSettings s_oTurnSettings = { 0.05f, g_fPi, 0.1f, 1.0f, 1.0f };
    return &s_oTurnSettings;
}

void ASandMonster::UpdateTurnState(TFLOAT a_fDeltaTime)
{
    if (GetState() == STATE_Idle || GetState() == STATE_TurnRight || GetState() == STATE_TurnLeft) {
        switch (m_iTurnFlags) {
        case TURNFLAG_None:
            SetState(STATE_Idle);
            break;
        case TURNFLAG_Left:
            SetState(STATE_TurnLeft);
            break;
        case TURNFLAG_Right:
            SetState(STATE_TurnRight);
            break;
        }
    }
}

void ASandMonster::SetStunned(TBOOL a_bStunned)
{
    m_bStunned = a_bStunned;
    if (!a_bStunned)
        m_iHealth = GetMaxLife();
}

TBOOL ASandMonster::IsDead()
{
    return m_iHealth <= 0;
}

void ASandMonster::OnQuicksand() {}

void ASandMonster::InitJump()
{
    if (!m_bCanJump) {
        m_bAttackFailed = TTRUE;
        return;
    }
    if (m_oTrajectory.IsActive())
        m_oTrajectory.SetActive(TFALSE);
    ABaseEntity *pTarget = GetBreathVictim();
    if (pTarget) {
        GetBehaviour()->SetSelectedEnemy(pTarget);
    } else {
        if (!GetBehaviour()->GetSelectedEnemy() || !(GetBehaviour()->GetSelectedEnemy()->GetFlags() & AEntityFlags::FLAG_Player)) {
            m_bAttackFailed = TTRUE;
            return;
        }
        pTarget = GetBehaviour()->GetSelectedEnemy();
    }
    TVector4 vDirection = pTarget->GetPosition() - GetPosition();
    TFLOAT fDistance = vDirection.Magnitude();
    fDistance -= fDistance > 1.7f ? 1.7f : fDistance;
    vDirection.NormaliseXZ();
    TVector4 vStart = GetPosition() + vDirection * fDistance;
    vStart.y -= 10.0f;
    TVector4 vGoal = GetPosition() + vDirection * 2.0f * fDistance;
    TFLOAT fRange = 10.0f;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(vStart, TVector4::VEC_POSY, fRange, GetCollisionObject(), TNULL, 0, ~0xB0, 39);
    if (pHit && pHit->m_pOwner->IsA(&APropQuicksand::ms_oClass)) {
        m_bAttackFailed = TTRUE;
        return;
    }
    GetMotor()->SetCustomGravity(GetData()->m_fJumpGravity);
    GetMotor()->m_fSpeed = m_fJumpSpeed;
    m_bCanJump = TFALSE;
    m_bAttackFailed = TTRUE ^ m_oTrajectory.CheckValidJump(this, GetPosition(), vGoal, GetPathfinding()->m_iCollisionFlags | 0x20,
                                                    &GetPathfinding()->GetObstruction(), AAIJumpTrajectory::JUMPTYPE_JumpAndMove, TFALSE, TTRUE);
}

void ASandMonster::HitGround(const TVector4 &a_rcPosition)
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(a_rcPosition, GetData()->m_fJumpRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, TNULL);
    AAttackMessage oHit(AAttackMessage::ATTACK_SandMonsterJump, a_rcPosition, GetData()->m_iJumpDamage, GetData()->m_iJumpRecoil, TVector4::VEC_ZERO, 0);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if ((pEntity->GetFlags() & AEntityFlags::FLAG_AI) || (pEntity->GetFlags() & AEntityFlags::FLAG_Player)) {
            oHit.m_vDirection = a_rcPosition - pEntity->GetPosition();
            oPacket.m_pData = &oHit;
            pEntity->HandleEntityIO(this, oPacket);
        }
    }
}

TBOOL ASandMonster::CheckAttackFailed()
{
    if (m_bAttackFailed) {
        m_bAttackFailed = TFALSE;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ASandMonster::HasVictim()
{
    if (m_pBreath)
        return m_pBreath->HasVictim();
    return TTRUE;
}

TBOOL ASandMonster::IsBreathOver() { return !m_pBreath->IsActive(); }

void ASandMonster::StopBreath() { m_pBreath->Stop(); }

ABaseEntity *ASandMonster::GetBreathVictim() { return m_pBreath->GetClosestVictim(GetPosition()); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandMonster_Stripped()
{
    return -1.0f;
}

inline TINT ASandMonster::GetSquad() { return 2; }

inline TBOOL ASandMonster::IsStunned()
{
    return m_bStunned;
}
