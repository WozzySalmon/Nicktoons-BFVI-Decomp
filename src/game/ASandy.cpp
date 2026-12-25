// Unit 0x7F115954-0x7F116E94: ASandy (include/game/ASandy.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AGenericProjectile.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/AProjectileManager.h"
#include "game/ASandy.h"
#include "game/ACostumeManager.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerManager.h"
#include "game/AAttackMessage.h"

extern const TFLOAT g_fMinSpeed;
extern const TFLOAT g_fNearGround;
extern const TFLOAT g_fLanded;

// Turns between the axes of the models' bones.
static const TMatrix44 s_oGloveRotateX90(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oGloveRotateY180(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oGloveRotateX270(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oGloveRotateY180X270(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TDEFINE_CLASS(ASandy, APlayerEntity, 0x10000, 16);

ASandy::ASandy()
    : m_iRightHandNode(-1), m_iLeftHandNode(-1), m_pLeftGlove(TNULL), m_pRightGlove(TNULL), m_bCanDoubleJump(TTRUE), m_fAttackEndTime(-1.0f)
{
}

ASandy::~ASandy()
{
    AModelFactory::ms_pSingleton->DestroyInstance(m_pLeftGlove);
    AModelFactory::ms_pSingleton->DestroyInstance(m_pRightGlove);
}

void ASandy::Create()
{
    ACostumeManager::ms_pSingleton->IsWorn(3);
    APlayerEntity::Create();
    APlayerManager::ms_pSingleton->AddCharacter(this);
    AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_ThrowingStar, 20);
    m_iRightHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_r_locator");
    m_iLeftHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_l_locator");
    m_pLeftGlove = AModelFactory::ms_pSingleton->CreateInstance("data/common/sandy_glove_l.trb", TTRUE);
    m_pLeftGlove->SetVisible(TFALSE);
    m_pRightGlove = AModelFactory::ms_pSingleton->CreateInstance("data/common/sandy_glove_r.trb", TTRUE);
    m_pRightGlove->SetVisible(TFALSE);
}

void ASandy::CreateBehaviour() { m_pBehaviour = new APlayerBehaviour(this); }

void ASandy::CreateSchedule() { m_pSchedule = new APlayerSchedule(this); }

TINT ASandy::DoesAIFightBack() { return GetData()->m_bAIFightsBack != TFALSE; }
TINT ASandy::DoesAIBlock() { return GetData()->m_bAIBlocks != TFALSE; }

const TCHAR *ASandy::GetModelName()
{
    if (m_pTypeData->m_strName.Find("DivingSuit") >= 0)
        return GetData()->m_szSuitModel;
    return GetData()->m_szModel;
}

TFLOAT ASandy::GetVisualRange() { return GetData()->m_fVisualRange; }
TFLOAT ASandy::GetTargetRange() { return GetData()->m_fTargetRange; }
TFLOAT ASandy::GetTargetMinDot() { return GetData()->m_fTargetMinDot; }
TFLOAT ASandy::GetSpecialRange() { return GetData()->m_fSpecialRange; }
TFLOAT ASandy::GetSpecialMinDot() { return GetData()->m_fSpecialMinDot; }
TFLOAT ASandy::GetSpecialAngle() { return GetData()->m_fSpecialAngle; }
TFLOAT ASandy::GetTargetAngle() { return GetData()->m_fTargetAngle; }

const APlayerEntity::States ASandy::ms_oStates = {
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
    STATE_KnockLand,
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
    -1,
    -1,
    STATE_Celebrate,
};

const APlayerEntity::States *ASandy::GetStates() { return &ms_oStates; }

const APlayerEntity::ClimbStates ASandy::ms_oClimbStates = {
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

const APlayerEntity::ClimbStates *ASandy::GetClimbStates() { return &ms_oClimbStates; }

const TCHAR *ASandy::GetIconSection() { return GetData()->m_szIcon; }

void ASandy::OnEnterState(TINT a_iState)
{
    APlayerEntity::OnEnterState(a_iState);
    switch (a_iState) {
    case STATE_Attack1:
    case STATE_Attack2: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(a_iState) + GetStateComponent()->GetStateLength(a_iState + 1);
        Lunge(fTime, GetData()->m_fLungeSpeed, GetData()->m_fLungeDrag);
        ShowGloves(TTRUE);
        UpdateGloves();
        break;
    }
    case STATE_Attack1Hit:
    case STATE_Attack2Hit:
        Attack(GetData()->m_fAttackAngle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_SandyMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRadius, GetData()->m_fAttackHeight,
               GetData()->m_iDamage, GetData()->m_iRecoil);
        ShowGloves(TTRUE);
        UpdateGloves();
        break;
    case STATE_Attack3: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(STATE_Attack3) + GetStateComponent()->GetStateLength(STATE_Attack3Hit);
        Lunge(fTime, GetData()->m_fLunge3Speed, GetData()->m_fLunge3Drag);
        ShowGloves(TTRUE);
        UpdateGloves();
        break;
    }
    case STATE_Attack3Hit:
        Attack(GetData()->m_fAttack3Angle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_SandyMelee, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius, GetData()->m_fAttack3Height,
               GetData()->m_iDamage3, GetData()->m_iRecoil3);
        ShowGloves(TTRUE);
        UpdateGloves();
        break;
    case STATE_Attack1End:
    case STATE_Attack2End:
    case STATE_AttackIdle:
    case STATE_AttackRun:
        ShowGloves(TTRUE);
        UpdateGloves();
        break;
    case STATE_Shoot:
    case STATE_RunShoot:
    case STATE_AirShoot:
        GetPoseController()->ClearPose();
        break;
    case STATE_ShootHit:
    case STATE_RunShootHit:
    case STATE_AirShootHit: {
        AGenericProjectile *pStar = (AGenericProjectile *)AProjectileManager::ms_pSingleton->CreateProjectile(PROJECTILETYPE_ThrowingStar);
        if (pStar) {
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iRightHandNode, &oMatrix);
            pStar->SetPosition(oMatrix.GetTranslation());
            {
                TVector4 vVelocity = GetAimDirection() * GetData()->m_fStarSpeed;
                pStar->SetVelocity(vVelocity);
            }
            TVector4 vAcceleration = GetAimDirection();
            vAcceleration.NormaliseXZ();
            vAcceleration.Negate3(vAcceleration);
            vAcceleration *= GetData()->m_fStarDeceleration;
            vAcceleration.y = GetData()->m_fStarGravity;
            pStar->SetAcceleration(vAcceleration);
            pStar->SetAttackType(AAttackMessage::ATTACK_SandyStar);
            pStar->m_iDamage = GetData()->m_iStarDamage;
            pStar->m_iRecoil = GetData()->m_iStarRecoil;
            pStar->m_fLifetime = GetData()->m_fStarLifetime;
            pStar->Activate(this);
        }
        break;
    }
    case STATE_Jump:
    case STATE_RunJump:
        m_bCanDoubleJump = TTRUE;
        break;
    case STATE_Pound:
    case STATE_PoundFall:
    case STATE_PoundLand:
        m_pRightGlove->SetVisible(TTRUE);
        UpdateGloves();
        break;
    case STATE_LightFloat:
        m_uiPlayerFlags |= FLAG_Light;
        break;
    }
}

void ASandy::OnLeaveState(TINT a_iState)
{
    APlayerEntity::OnLeaveState(a_iState);
    switch (a_iState) {
    case STATE_Attack1:
    case STATE_Attack1Hit:
    case STATE_Attack1End:
    case STATE_Attack2:
    case STATE_Attack2Hit:
    case STATE_Attack2End:
    case STATE_Attack3:
    case STATE_Attack3Hit:
    case STATE_AttackIdle:
    case STATE_AttackRun:
    case STATE_Pound:
    case STATE_PoundFall:
    case STATE_PoundLand:
        ShowGloves(TFALSE);
        break;
    case STATE_LightFloat:
        m_uiPlayerFlags &= ~FLAG_Light;
        break;
    }
}

TBOOL ASandy::CanDoubleJump()
{
    TBOOL bResult = TFALSE;
    if (m_bCanDoubleJump && APlayerEntity::CanDoubleJump())
        bResult = TTRUE;
    return bResult;
}

void ASandy::UpdateAttack(TFLOAT a_fDeltaTime)
{
    APlayerEntity::UpdateAttack(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_ShootEnd:
    case STATE_RunShootEnd:
        if (HasStateTimedOut() == TTRUE)
            SetState(GetMoveState());
        break;
    case STATE_AirShootHit:
    case STATE_AirShootEnd:
        if (HasStateTimedOut() == TTRUE) {
            if (m_iEntityState == STATE_AirShootHit) {
                SetState(STATE_AirShootEnd);
            } else {
                m_bCanDoubleJump = TFALSE;
                SetState(GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunJumpFall : STATE_JumpFall);
            }
        } else if (GetMotor()->IsOnGround(g_fLanded) == TTRUE) {
            SetState(GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunJumpLand : STATE_JumpLand);
        }
        break;
    case STATE_Attack1:
    case STATE_Attack1Hit:
    case STATE_Attack2:
    case STATE_Attack2Hit:
    case STATE_Attack3:
    case STATE_Shoot:
    case STATE_ShootHit:
    case STATE_RunShoot:
    case STATE_RunShootHit:
    case STATE_AirShoot:
        if (HasStateTimedOut() == TTRUE)
            SetState(m_iEntityState + 1);
        break;
    case STATE_Attack1End:
    case STATE_Attack2End:
    case STATE_Attack3Hit:
        if (HasStateTimedOut() == TTRUE) {
            m_fAttackEndTime = GetData()->m_fAttackEndTime;
            SetState(STATE_AttackIdle);
        }
        break;
    case STATE_AttackIdle:
        if (m_fAttackEndTime < 0.0f)
            SetState(GetMoveState());
        else if (GetMotor()->GetCurrentSpeed() > g_fMinSpeed)
            SetState(STATE_AttackRun);
        break;
    case STATE_AttackRun:
        if (m_fAttackEndTime < 0.0f)
            SetState(GetMoveState());
        else if (GetMotor()->GetCurrentSpeed() <= g_fMinSpeed)
            SetState(STATE_AttackIdle);
        break;
    }
    if (m_fAttackEndTime >= 0.0f)
        m_fAttackEndTime -= a_fDeltaTime;
    if (m_pLeftGlove->IsVisible() || m_pRightGlove->IsVisible())
        UpdateGloves();
    else
        m_fAttackEndTime = -1.0f;
}

TINT ASandy::GetFirstAttackState()
{
    // One she has blown up gets the last attack at once.
    if (HasBlownUpEnemy(GetData()->m_fAttack3Angle, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius,
                        GetData()->m_fAttack3Height * 2.0f) == TTRUE)
        return STATE_Attack3;
    return STATE_Attack1;
}

TINT ASandy::GetNextAttackState(TINT a_iState)
{
    if (m_iNumAttacks > 3)
        return STATE_Attack3;
    if (a_iState == STATE_Attack1)
        return STATE_Attack2;
    if (a_iState == STATE_Attack2)
        return STATE_Attack1;
    return -1;
}

TBOOL ASandy::CanChainFromState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_Attack1End || a_iState == STATE_Attack2End)
        bResult = TTRUE;
    return bResult;
}

TBOOL ASandy::IsComboState(TINT a_iState)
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

TBOOL ASandy::CanJumpFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ASandy::CanSwapFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ASandy::CanUseFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ASandy::CanClimbFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ASandy::CanAttackFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
    case STATE_ShootEnd:
    case STATE_RunShootEnd:
    case STATE_AirShootEnd:
        return TTRUE;
    }
    return TFALSE;
}

TINT ASandy::GetSpecialState()
{
    if (GetMotor()->IsOnGround(g_fNearGround) != TTRUE)
        return STATE_AirShoot;
    return GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunShoot : STATE_Shoot;
}

TFLOAT ASandy::GetSpecialCost() { return GetData()->m_fSpecialCost; }

TBOOL ASandy::IsSpecialState(TINT a_iState)
{
    switch (m_iEntityState) {
    case STATE_Shoot:
    case STATE_ShootHit:
    case STATE_ShootEnd:
    case STATE_RunShoot:
    case STATE_RunShootHit:
    case STATE_RunShootEnd:
    case STATE_AirShoot:
    case STATE_AirShootHit:
    case STATE_AirShootEnd:
        return TTRUE;
    }
    return TFALSE;
}

void ASandy::ShowGloves(TBOOL a_bShow)
{
    m_pRightGlove->SetVisible(a_bShow);
    m_pLeftGlove->SetVisible(a_bShow);
}

void ASandy::UpdateGloves()
{
    TMatrix44 oMatrix;
    TMatrix44 oBone;
    GetModelComponent()->m_pModelInstance->GetScaledBoneTransform(m_iLeftHandNode, &oBone);
    oMatrix = GetTransform();
    oMatrix.Multiply(s_oGloveRotateY180);
    oMatrix.Multiply(oBone);
    m_pLeftGlove->SetMatrix(oMatrix);

    GetModelComponent()->m_pModelInstance->GetScaledBoneTransform(m_iRightHandNode, &oBone);
    oMatrix = GetTransform();
    oMatrix.Multiply(s_oGloveRotateY180);
    oMatrix.Multiply(oBone);
    m_pRightGlove->SetMatrix(oMatrix);
}

TBOOL ASandy::IsFloatState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_LightFloat || GetStates()->m_iFloat == a_iState)
        bResult = TTRUE;
    return bResult;
}

TINT ASandy::GetNumFidgets() { return 2; }

TINT ASandy::GetFidgetState(TINT a_iIndex)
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

TBOOL ASandy::IsFidgetState(TINT a_iState) { return a_iState == STATE_Fidget1 || a_iState == STATE_Fidget2; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASandy_Stripped()
{
    return -1.0f;
}
