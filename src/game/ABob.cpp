// Unit 0x7F112FAC-0x7F114A70: ABob (include/game/ABob.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABob.h"
#include "game/AEntityComponents.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AGenericProjectile.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/AProjectileManager.h"
#include "game/ATurretBob.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayer.h"
#include "game/APlayerManager.h"
#include "game/AAttackMessage.h"

extern const TFLOAT g_fMinSpeed;
extern const TFLOAT g_fNearGround;
extern const TFLOAT g_fLanded;
extern const TFLOAT g_fPi;

// Turns between the axes of the models' bones.
static const TMatrix44 s_oBobRotateX90(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oBobRotateY180(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oBobRotateX270(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
static const TMatrix44 s_oBobRotateY180X270(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TDEFINE_CLASS(ABob, APlayerEntity, 0x0, 16);

ABob::ABob()
    : m_iLeftHandNode(-1), m_iRightHandNode(-1), m_iBubbleNode(-1), m_pLeftGlove(TNULL), m_pRightGlove(TNULL), m_pTurret(TNULL),
      m_fAttackEndTime(-1.0f)
{
}

ABob::~ABob()
{
    AModelFactory::ms_pSingleton->DestroyInstance(m_pLeftGlove);
    AModelFactory::ms_pSingleton->DestroyInstance(m_pRightGlove);
}

void ABob::Create()
{
    AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_Bubble, 20);
    APlayerEntity::Create();
    APlayerManager::ms_pSingleton->AddCharacter(this);
    m_iRightHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_r_locator");
    m_iLeftHandNode = GetModelComponent()->m_pModelInstance->GetNode("ch_l_locator");
    m_iBubbleNode = GetModelComponent()->m_pModelInstance->GetNode("ch_r_locator");
    m_pLeftGlove = AModelFactory::ms_pSingleton->CreateInstance("data/common/bob_karateglove_l.trb", TTRUE);
    m_pLeftGlove->SetVisible(TFALSE);
    m_pRightGlove = AModelFactory::ms_pSingleton->CreateInstance("data/common/bob_karateglove_r.trb", TTRUE);
    m_pRightGlove->SetVisible(TFALSE);
}

void ABob::OnDataLoad() { APlayerEntity::OnDataLoad(); }

void ABob::CreateBehaviour() { m_pBehaviour = new APlayerBehaviour(this); }

void ABob::CreateSchedule() { m_pSchedule = new APlayerSchedule(this); }

void ABob::OnEnterState(TINT a_iState)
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
        Attack(GetData()->m_fAttackAngle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_BobMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRadius, GetData()->m_fAttackHeight,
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
        Attack(GetData()->m_fAttack3Angle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_BobMelee, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius, GetData()->m_fAttack3Height,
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
        AGenericProjectile *pBubble = (AGenericProjectile *)AProjectileManager::ms_pSingleton->CreateProjectile(PROJECTILETYPE_Bubble);
        if (pBubble) {
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iBubbleNode, &oMatrix);
            pBubble->SetPosition(oMatrix.GetTranslation());
            TVector4 vVelocity = GetAimDirection();
            vVelocity *= GetData()->m_fBubbleSpeed;
            vVelocity.y -= GetData()->m_fBubbleRiseSpeed;
            pBubble->SetVelocity(vVelocity);
            TVector4 vAcceleration = GetAimDirection();
            vAcceleration.NormaliseXZ();
            vAcceleration.Negate3(vAcceleration);
            vAcceleration *= GetData()->m_fBubbleDeceleration;
            vAcceleration.y = GetData()->m_fBubbleGravity;
            pBubble->SetAcceleration(vAcceleration);
            pBubble->SetAttackType(AAttackMessage::ATTACK_BobBubble);
            pBubble->m_iDamage = GetData()->m_iBubbleDamage;
            pBubble->m_iRecoil = GetData()->m_iBubbleRecoil;
            pBubble->m_fLifetime = GetData()->m_fBubbleLifetime;
            pBubble->m_fRadius = GetData()->m_fBubbleRadius;
            pBubble->Activate(this);
        }
        break;
    }
    case STATE_Turret:
    case STATE_TurretThrown:
        SetVisible(TFALSE);
        break;
    case STATE_TurretEnd:
        m_fStateLength = GetPoseController()->GetPoseLength(STATE_TurretEnd);
        break;
    }
}

void ABob::OnLeaveState(TINT a_iState)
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
        ShowGloves(TFALSE);
        break;
    case STATE_Turret:
        SetVisible(TTRUE);
        break;
    case STATE_TurretEnd:
    case STATE_TurretThrown:
        SetVisible(TTRUE);
        m_pTurret = TNULL;
        break;
    }
}

void ABob::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    switch (a_rcPacket.m_iMessage) {
    case AEntityIOPacket::MESSAGE_StartTurret: {
        // He becomes the turret, which gets the packet too.
        ATurretBobStart *pStart = (ATurretBobStart *)a_rcPacket.m_pData;
        pStart->m_oController = m_pEntry->GetController();
        m_pTurret = pStart->m_pTurret;
        m_pTurret->HandleEntityIO(this, a_rcPacket);
        m_pTurret->SetMatrix(GetTransform());
        SetState(STATE_Turret);
        return;
    }
    case AEntityIOPacket::MESSAGE_EndTurret:
        // The turret is over.
        SetMatrix(a_pCaller->GetTransform());
        GetMotor()->SetFacing(GetTransform().AsBasisVector4(BASISVECTOR_FORWARD));
        if (m_iEntityState == STATE_Turret)
            SetState(STATE_TurretEnd);
        else if (m_bHuman == TTRUE && m_pEntry->m_iHealth <= 0)
            SetState(STATE_Dead);
        else
            SetState(STATE_KnockGetUp);
        break;
    }
    APlayerEntity::HandleEntityIO(a_pCaller, a_rcPacket);
}

void ABob::Tick(TFLOAT a_fDeltaTime)
{
    UpdateTurret();
    APlayerEntity::Tick(a_fDeltaTime);
}

void ABob::UpdateTurret()
{
    if (m_iEntityState == STATE_TurretEnd) {
        if (GetTimeInState() >= m_fStateLength)
            SetState(GetMoveState());
    } else if (m_iEntityState == STATE_TurretThrown) {
        m_pTurret->SetMatrix(GetTransform());
    } else if (m_iEntityState != STATE_Turret && m_pTurret) {
        // Something else has moved him on.
        m_pTurret->HandleEntityIO(this, AEntityIOPacket(AEntityIOPacket::MESSAGE_EndTurret, TNULL));
        m_pTurret = TNULL;
    }
}

TBOOL ABob::IsRecoilState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_TurretThrown || APlayerEntity::IsRecoilState(a_iState))
        bResult = TTRUE;
    return bResult;
}

TBOOL ABob::CanJumpFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ABob::CanSwapFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ABob::CanUseFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ABob::CanClimbFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

void ABob::UpdateAttack(TFLOAT a_fDeltaTime)
{
    APlayerEntity::UpdateAttack(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_Shoot:
    case STATE_ShootHit:
    case STATE_RunShoot:
    case STATE_RunShootHit:
    case STATE_AirShoot:
        if (HasStateTimedOut() == TTRUE)
            SetState(m_iEntityState + 1);
        break;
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
                SetState(GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunDoubleJumpFall : STATE_DoubleJumpFall);
            }
        } else if (GetMotor()->IsOnGround(g_fLanded) == TTRUE) {
            SetState(GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunDoubleJumpLand : STATE_DoubleJumpLand);
        }
        break;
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

void ABob::ShowGloves(TBOOL a_bShow)
{
    m_pRightGlove->SetVisible(a_bShow);
    m_pLeftGlove->SetVisible(a_bShow);
}

void ABob::UpdateGloves()
{
    TMatrix44 oMatrix;
    TMatrix44 oBone;
    GetModelComponent()->m_pModelInstance->GetScaledBoneTransform(m_iLeftHandNode, &oBone);
    oMatrix = GetTransform();
    oMatrix.Multiply(s_oBobRotateY180);
    oMatrix.Multiply(oBone);
    oMatrix.RotateX2(g_fPi * -0.5f);
    oMatrix.RotateZ2(g_fPi);
    m_pLeftGlove->SetMatrix(oMatrix);

    GetModelComponent()->m_pModelInstance->GetScaledBoneTransform(m_iRightHandNode, &oBone);
    oMatrix = GetTransform();
    oMatrix.Multiply(s_oBobRotateY180);
    oMatrix.Multiply(oBone);
    oMatrix.RotateX2(g_fPi * -0.5f);
    oMatrix.RotateZ2(g_fPi);
    m_pRightGlove->SetMatrix(oMatrix);
}

TINT ABob::GetSpecialState()
{
    if (GetMotor()->IsOnGround(g_fNearGround) != TTRUE)
        return STATE_AirShoot;
    return GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunShoot : STATE_Shoot;
}

TFLOAT ABob::GetSpecialCost() { return GetData()->m_fSpecialCost; }

TBOOL ABob::IsSpecialState(TINT a_iState)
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

TINT ABob::GetFirstAttackState()
{
    // One he has blown up gets the last attack at once.
    if (HasBlownUpEnemy(GetData()->m_fAttack3Angle, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius,
                        GetData()->m_fAttack3Height * 2.0f) == TTRUE)
        return STATE_Attack3;
    return STATE_Attack1;
}

TINT ABob::GetNextAttackState(TINT a_iState)
{
    if (m_iNumAttacks > 3)
        return STATE_Attack3;
    if (a_iState == STATE_Attack1)
        return STATE_Attack2;
    return STATE_Attack1;
}

TBOOL ABob::IsComboState(TINT a_iState)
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

TBOOL ABob::CanChainFromState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_Attack1End || a_iState == STATE_Attack2End)
        bResult = TTRUE;
    return bResult;
}

TBOOL ABob::CanAttackFromState(TINT a_iState)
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

TBOOL ABob::CanMove()
{
    TBOOL bResult = TFALSE;
    if (GetState() != STATE_Turret && GetState() != STATE_TurretEnd && APlayerEntity::CanMove())
        bResult = TTRUE;
    return bResult;
}

void ABob::ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection)
{
    if (m_iEntityState == STATE_Turret) {
        // The hit throws the turret.
        m_pTurret->HandleEntityIO(this, AEntityIOPacket(AEntityIOPacket::MESSAGE_ThrowTurret, TNULL));
        SetState(STATE_TurretThrown);
        GetMotor()->SetFacing(a_rcDirection * -1.0f);
        TVector4 vVelocity = a_rcDirection;
        vVelocity *= GetData()->m_fThrownSpeed;
        vVelocity.y = -GetData()->m_fThrownRiseSpeed;
        GetMotor()->Launch(vVelocity, GetData()->m_fThrownTime, GetData()->m_fThrownDrag, TFALSE);
    } else {
        APlayerEntity::ApplyRecoil(a_iRecoil, a_rcDirection);
    }
}

const APlayerEntity::States ABob::ms_oStates = {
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

const APlayerEntity::States *ABob::GetStates() { return &ms_oStates; }

const APlayerEntity::ClimbStates ABob::ms_oClimbStates = {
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

const APlayerEntity::ClimbStates *ABob::GetClimbStates() { return &ms_oClimbStates; }

const TCHAR *ABob::GetIconSection() { return GetData()->m_szIcon; }
TINT ABob::DoesAIBlock() { return GetData()->m_bAIBlocks != TFALSE; }
TINT ABob::DoesAIFightBack() { return GetData()->m_bAIFightsBack != TFALSE; }
TFLOAT ABob::GetTargetRange() { return GetData()->m_fTargetRange; }
TFLOAT ABob::GetTargetMinDot() { return GetData()->m_fTargetMinDot; }
TFLOAT ABob::GetSpecialRange() { return GetData()->m_fSpecialRange; }
TFLOAT ABob::GetSpecialMinDot() { return GetData()->m_fSpecialMinDot; }
TFLOAT ABob::GetSpecialAngle() { return GetData()->m_fSpecialAngle; }
TFLOAT ABob::GetTargetAngle() { return GetData()->m_fTargetAngle; }
const TCHAR *ABob::GetModelName() { return GetData()->m_szModel; }

TINT ABob::GetNumFidgets() { return 4; }

TINT ABob::GetFidgetState(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return STATE_Fidget1;
    case 1:
        return STATE_Fidget2;
    case 2:
        return STATE_Fidget3;
    case 3:
        return STATE_Fidget4;
    default:
        return -1;
    }
}

TBOOL ABob::IsFidgetState(TINT a_iState)
{
    return a_iState == STATE_Fidget1 || a_iState == STATE_Fidget2 || a_iState == STATE_Fidget3 || a_iState == STATE_Fidget4;
}

void ABob::InitBlockState() { SetState(STATE_Block); }

TBOOL ABob::UpdateBlockState(TFLOAT a_fDeltaTime) { return HasStateFinished(); }

TBOOL ABob::CanBeHit(TINT a_iType)
{
    TBOOL bResult = TFALSE;
    if (a_iType != AAttackMessage::ATTACK_BobBubbleStream && APlayerEntity::CanBeHit(a_iType))
        bResult = TTRUE;
    return bResult;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ABob_Stripped()
{
    return -1.0f;
}
