// Unit 0x7F111BDC-0x7F112FAC: APatrick (include/game/APatrick.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAttackMessage.h"
#include "game/ACamera.h"
#include "game/AEntityComponents.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/APatrick.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerInlines.h"
#include "game/APlayerSchedule.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/ACameraManager.h"
#include "game/APlayerManager.h"
#include "toshi/TMath.h"

extern const TFLOAT g_fMinSpeed;
extern const TFLOAT g_fGroundCos;
extern const TFLOAT g_fPi;
extern const TFLOAT g_fHalfPi;

TDEFINE_CLASS(APatrick, APlayerEntity, 0x10000, 16);

APatrick::APatrick() : m_fUnused4E0(0.0f), m_vSlideDirection(TVector4::VEC_POSX), m_fTilt(0.0f) {}

APatrick::~APatrick() {}

void APatrick::Create()
{
    APlayerEntity::Create();
    APlayerManager::ms_pSingleton->AddCharacter(this);
}

void APatrick::CreateBehaviour() { m_pBehaviour = new APlayerBehaviour(this); }

void APatrick::CreateSchedule() { m_pSchedule = new APlayerSchedule(this); }

void APatrick::PreRenderUpdate()
{
    APlayerEntity::PreRenderUpdate();
    if (m_iEntityState == STATE_Slide) {
        TMatrix44 oMatrix = GetTransform();
        TVector3 vEuler;
        GetEulerXYZ(oMatrix, vEuler);
        oMatrix.Identity();
        vEuler.z = m_fTilt;
        oMatrix.RotateY(vEuler.y + g_fPi);
        oMatrix.RotateX(vEuler.x);
        oMatrix.RotateZ(vEuler.z);
        oMatrix.SetTranslation(GetPosition());
        GetModelComponent()->m_pModelInstance->SetMatrix(oMatrix);
    }
}

void APatrick::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Attack1:
    case STATE_Attack2: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(a_iState) + GetStateComponent()->GetStateLength(a_iState + 1);
        Lunge(fTime, GetData()->m_fLungeSpeed, GetData()->m_fLungeDrag);
        break;
    }
    case STATE_Attack1Hit:
    case STATE_Attack2Hit:
        Attack(GetData()->m_fAttackAngle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_PatrickMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRadius, GetData()->m_fAttackHeight,
               GetData()->m_iDamage, GetData()->m_iRecoil);
        break;
    case STATE_Attack3: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(STATE_Attack3) + GetStateComponent()->GetStateLength(STATE_Attack3Hit);
        Lunge(fTime, GetData()->m_fLunge3Speed, GetData()->m_fLunge3Drag);
        break;
    }
    case STATE_Attack3Hit:
        Attack(0.0f, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_PatrickMelee, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius, GetData()->m_fAttack3Height,
               GetData()->m_iDamage3, GetData()->m_iRecoil3);
        break;
    case STATE_Slide:
        if (!HasPlayerFlag(FLAG_InQuicksand)) {
            GetMotor()->m_fSpeed = GetData()->m_fSlideSpeed;
            TVector4 vVelocity = GetAimDirection();
            vVelocity.NormaliseXZ();
            m_vSlideDirection = vVelocity;
            vVelocity *= GetData()->m_fSlideStartSpeed;
            GetMotor()->SetVelocity(vVelocity);
            m_fTilt = 0.0f;
        }
        break;
    case STATE_SlideEnd:
        m_fStateLength = GetPoseController()->GetPoseLength(STATE_SlideEnd);
        break;
    }
    APlayerEntity::OnEnterState(a_iState);
}

void APatrick::OnLeaveState(TINT a_iState)
{
    if (a_iState == STATE_Slide)
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
    APlayerEntity::OnLeaveState(a_iState);
}

TBOOL APatrick::CanMove()
{
    if (IsSpecialState(m_iEntityState) == TTRUE)
        return TFALSE;
    return APlayerEntity::CanMove();
}

void APatrick::UpdateAttack(TFLOAT a_fDeltaTime)
{
    APlayerEntity::UpdateAttack(a_fDeltaTime);
    UpdateSlide(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_Attack1:
    case STATE_Attack1Hit:
    case STATE_Attack2:
    case STATE_Attack2Hit:
    case STATE_Attack3:
        if (HasStateTimedOut() == TTRUE)
            SetState(m_iEntityState + 1);
        break;
    case STATE_Attack1End:
    case STATE_Attack2End:
        if (HasStateTimedOut() == TTRUE)
            SetState(STATE_AttackIdle);
        break;
    case STATE_Attack3Hit:
        if (HasStateTimedOut() == TTRUE)
            SetState(GetMoveState());
        break;
    case STATE_AttackIdle:
        if (HasStateTimedOut() == TTRUE || GetMotor()->GetCurrentSpeed() > g_fMinSpeed)
            SetState(GetMoveState());
        break;
    }
}

TINT APatrick::GetFirstAttackState()
{
    // One he has blown up gets the last attack at once.
    if (HasBlownUpEnemy(GetData()->m_fAttack3Angle, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius,
                        GetData()->m_fAttack3Height * 2.0f) == TTRUE)
        return STATE_Attack3;
    return STATE_Attack1;
}

TINT APatrick::GetNextAttackState(TINT a_iState)
{
    if (m_iNumAttacks > 3)
        return STATE_Attack3;
    if (a_iState == STATE_Attack1)
        return STATE_Attack2;
    if (a_iState == STATE_Attack2)
        return STATE_Attack1;
    return -1;
}

TBOOL APatrick::CanChainFromState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_Attack1End || a_iState == STATE_Attack2End)
        bResult = TTRUE;
    return bResult;
}

TBOOL APatrick::IsComboState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Attack1:
    case STATE_Attack1Hit:
    case STATE_Attack1End:
    case STATE_Attack2:
    case STATE_Attack2Hit:
    case STATE_Attack2End:
    case STATE_Attack3:
    case STATE_Attack3Hit:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL APatrick::CanJumpFromState(TINT a_iState) { return a_iState == STATE_AttackIdle; }
TBOOL APatrick::CanSwapFromState(TINT a_iState) { return a_iState == STATE_AttackIdle; }
TBOOL APatrick::CanAttackFromState(TINT a_iState) { return a_iState == STATE_AttackIdle; }

TINT APatrick::DoesAIFightBack() { return GetData()->m_bAIFightsBack != TFALSE; }
TINT APatrick::DoesAIBlock() { return GetData()->m_bAIBlocks != TFALSE; }
const TCHAR *APatrick::GetModelName() { return GetData()->m_szModel; }
TFLOAT APatrick::GetVisualRange() { return GetData()->m_fVisualRange; }
TFLOAT APatrick::GetTargetRange() { return GetData()->m_fTargetRange; }
TFLOAT APatrick::GetTargetMinDot() { return GetData()->m_fTargetMinDot; }
TFLOAT APatrick::GetSpecialRange() { return GetData()->m_fSpecialRange; }
TFLOAT APatrick::GetSpecialMinDot() { return GetData()->m_fSpecialMinDot; }
TFLOAT APatrick::GetSpecialAngle() { return GetData()->m_fSpecialAngle; }
TFLOAT APatrick::GetTargetAngle() { return GetData()->m_fTargetAngle; }

const APlayerEntity::States APatrick::ms_oStates = {
    STATE_Idle,
    STATE_Walk,
    STATE_Run,
    STATE_RunStop,
    STATE_Balance,
    STATE_Jump,
    STATE_JumpFall,
    STATE_JumpLand,
    STATE_RunJump,
    STATE_RunJumpFall,
    STATE_RunJumpLand,
    STATE_DoubleJump,
    STATE_DoubleJumpFall,
    STATE_DoubleJumpLand,
    STATE_RunDoubleJump,
    STATE_RunDoubleJumpFall,
    STATE_RunDoubleJumpLand,
    STATE_Pound,
    STATE_PoundFall,
    STATE_PoundLand,
    STATE_Bounce,
    STATE_BounceFall,
    STATE_RunBounce,
    STATE_RunBounceFall,
    STATE_Fall,
    STATE_FallLand,
    STATE_Catapult,
    STATE_CatapultFire,
    STATE_Recoil1,
    STATE_Recoil2,
    STATE_Recoil3,
    STATE_KnockUp,
    STATE_KnockLand,
    STATE_KnockGetUp,
    STATE_BlownUp,
    STATE_BlownLand,
    STATE_BlownGetUp,
    STATE_Die,
    STATE_Dead,
    STATE_Revive,
    STATE_AllDead,
    STATE_Restart,
    STATE_Float,
    STATE_QuicksandIdle,
    STATE_QuicksandWalk,
    STATE_QuicksandJump,
    STATE_ShellPickUp,
    STATE_ShellReady,
    STATE_ShellIdle,
    STATE_ShellRun,
    STATE_ShellThrow,
    STATE_ShellDrop,
    STATE_Attack3,
    STATE_Use,
    STATE_Unused1,
    STATE_Unused2,
    STATE_Celebrate,
};

const APlayerEntity::States *APatrick::GetStates() { return &ms_oStates; }

const APlayerEntity::ClimbStates APatrick::ms_oClimbStates = {
    STATE_ClimbIdle,
    STATE_ClimbLeft,
    STATE_ClimbRight,
    STATE_ClimbUp,
    STATE_ClimbDown,
    STATE_ClimbDownFrom,
    STATE_ClimbOff,
    STATE_ClimbLeap,
    STATE_ClimbLeapFall,
};

const APlayerEntity::ClimbStates *APatrick::GetClimbStates() { return &ms_oClimbStates; }

const TCHAR *APatrick::GetIconSection() { return GetData()->m_szIcon; }

TBOOL APatrick::IsSpecialState(TINT a_iState) { return a_iState == STATE_Slide || a_iState == STATE_SlideEnd; }

TFLOAT APatrick::GetSpecialCost() { return GetData()->m_fSpecialCost; }

TINT APatrick::GetSpecialState() { return STATE_Slide; }

static inline TFLOAT GetSign(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return 1.0f;
    if (a_fValue < 0.0f)
        return -1.0f;
    return 0.0f;
}

void APatrick::UpdateSlide(TFLOAT a_fDeltaTime)
{
    if (m_iEntityState == STATE_Slide) {
        if (!IsJumpPressed(this)) {
            if (HasPlayerFlag(FLAG_InQuicksand)) {
                SetState(STATE_QuicksandJump);
                return;
            }
            TBOOL bHit = TFALSE;
            AMoveHelperTouchList &rTouched = GetMotor()->m_oTouched;
            for (TINT i = 0; i < rTouched.Size(); i++) {
                if (rTouched.GetItem(i).m_pObject->IsInGroup(GetCollisionMask())) {
                    ABaseEntity *pEntity = rTouched.GetItem(i).m_pObject->GetEntity();
                    if (rTouched.GetItem(i).m_pObject->m_iType == 0 || !CanHit(pEntity)) {
                        if (-rTouched.GetItem(i).m_vNormal.y < g_fGroundCos) {
                            // He bounces off a wall.
                            SetState(STATE_SlideEnd);
                            GetMotor()->Launch(m_vSlideDirection * -GetData()->m_fCrashSpeed, m_fStateLength, GetData()->m_fCrashDrag, TFALSE);
                            ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, GetData()->m_fCrashShake, GetData()->m_fCrashShakeTime);
                            return;
                        }
                    } else {
                        bHit = TTRUE;
                        TVector4 vFacing = GetMotor()->m_vFacing;
                        AAttackMessage oMessage(AAttackMessage::ATTACK_PatrickSlide, GetPosition(), GetData()->m_iSlideDamage, GetData()->m_iSlideRecoil, vFacing, 1);
                        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PlayerAttack, &oMessage);
                        pEntity->HandleEntityIO(this, oPacket);
                    }
                }
            }
            if (!bHit) {
                m_vSlideDirection = GetMotor()->m_vFacing;
            } else {
                // What he hits doesn't stop him.
                GetMotor()->SetVelocity(m_vSlideDirection * GetData()->m_fSlideSpeed);
                GetMotor()->SetFacing(m_vSlideDirection);
            }
            FindTarget(GetSpecialRange(), GetSpecialMinDot(), GetSpecialAngle());
            TVector4 vDirection = TVector4::VEC_ZERO;
            if (HasStick(this) == TTRUE) {
                GetStickDirection(vDirection);
            } else {
                vDirection = GetAimDirection();
                vDirection.NormaliseXZ();
            }
            // He can't turn back, and leans into the turn.
            TFLOAT fAngle = TMath::AngleBetweenXZ(vDirection, GetMotor()->m_vFacing);
            if (fAngle > g_fHalfPi) {
                vDirection.RotateY(fAngle - g_fHalfPi);
                fAngle = g_fHalfPi;
            } else if (fAngle < -g_fHalfPi) {
                vDirection.RotateY(fAngle + g_fHalfPi);
                fAngle = -g_fHalfPi;
            }
            TFLOAT fDifference = fAngle - m_fTilt;
            if (TMath::Abs(fDifference) < GetData()->m_fTiltSpeed * a_fDeltaTime)
                m_fTilt = fAngle;
            else
                m_fTilt += GetSign(fDifference) * GetData()->m_fTiltSpeed * a_fDeltaTime;
            m_fTilt = TMath::Min(m_fTilt, GetData()->m_fMaxTilt);
            m_fTilt = TMath::Max(m_fTilt, -GetData()->m_fMaxTilt);
            vDirection *= GetData()->m_fSlideAcceleration;
            GetMotor()->SetAcceleration(vDirection);
            if (!HasStateTimedOut())
                return;
        }
        GetMotor()->SetVelocity(TVector4::VEC_ZERO);
        SetState(STATE_SlideEnd);
    } else if (m_iEntityState == STATE_SlideEnd) {
        if (GetTimeInState() > m_fStateLength)
            SetState(GetMoveState());
    }
}

TINT APatrick::GetNumFidgets() { return 2; }

TINT APatrick::GetFidgetState(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return STATE_Fidget1;
    case 1:
        return STATE_Fidget2;
    default:
        return -1;
    }
}

TBOOL APatrick::IsFidgetState(TINT a_iState) { return a_iState == STATE_Fidget1 || a_iState == STATE_Fidget2; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APatrick_Stripped()
{
    return -1.0f;
}
