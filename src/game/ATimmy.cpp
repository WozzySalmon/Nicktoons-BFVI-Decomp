// Unit 0x7F114A70-0x7F115954: ATimmy (include/game/ATimmy.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/ATimmy.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityFactory.h"
#include "game/APlayerManager.h"
#include "toshi/TModelAnimInterface.h"
#include "game/AAttackMessage.h"
#include "game/AMoveConstants.h"


TDEFINE_CLASS(ATimmy, APlayerEntity, 0x10000, 16);

ATimmy::ATimmy()
    : m_pCosmo(TNULL), m_pWanda(TNULL), m_pMallet(TNULL), m_iMalletNode(-1), m_fAttackEndTime(-1.0f)
{
}

ATimmy::~ATimmy() { AModelFactory::ms_pSingleton->DestroyInstance(m_pMallet); }

void ATimmy::Create()
{
    APlayerEntity::Create();
    APlayerManager::ms_pSingleton->AddCharacter(this);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
}

void ATimmy::PostCreate()
{
    APlayerEntity::PostCreate();
    m_pCosmo = (AFairy *)AEntityFactory::ms_pSingleton->CreateEntity("ACosmo");
    m_pWanda = (AFairy *)AEntityFactory::ms_pSingleton->CreateEntity("AWanda");
    m_pMallet = AModelFactory::ms_pSingleton->CreateInstance("prop_cmallet.trb", TTRUE);
    TINT iAnimation = m_pMallet->m_pAnimInterface->GetAnimID("idle");
    m_pMallet->m_pAnimInterface->AddAnim(iAnimation, 0.15f, 1.0f, 1.0f);
    m_pMallet->SetVisible(TFALSE);
    m_iMalletNode = GetModelComponent()->m_pModelInstance->GetNode("ch_r_locator");
}

void ATimmy::CreateBehaviour() { m_pBehaviour = new APlayerBehaviour(this); }

void ATimmy::CreateSchedule() { m_pSchedule = new APlayerSchedule(this); }

TINT ATimmy::DoesAIFightBack() { return GetData()->m_bAIFightsBack != TFALSE; }
TINT ATimmy::DoesAIBlock() { return GetData()->m_bAIBlocks != TFALSE; }
const TCHAR *ATimmy::GetModelName() { return GetData()->m_szModel; }
TFLOAT ATimmy::GetVisualRange() { return GetData()->m_fVisualRange; }
TFLOAT ATimmy::GetTargetRange() { return GetData()->m_fTargetRange; }
TFLOAT ATimmy::GetTargetMinDot() { return GetData()->m_fTargetMinDot; }
TFLOAT ATimmy::GetSpecialRange() { return GetData()->m_fSpecialRange; }
TFLOAT ATimmy::GetSpecialMinDot() { return GetData()->m_fSpecialMinDot; }
TFLOAT ATimmy::GetSpecialAngle() { return GetData()->m_fSpecialAngle; }
TFLOAT ATimmy::GetTargetAngle() { return GetData()->m_fTargetAngle; }

const APlayerEntity::States ATimmy::ms_oStates = {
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
    STATE_Unused1,
    STATE_Unused2,
    STATE_Celebrate,
};

const APlayerEntity::States *ATimmy::GetStates() { return &ms_oStates; }

const APlayerEntity::ClimbStates ATimmy::ms_oClimbStates = {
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

const APlayerEntity::ClimbStates *ATimmy::GetClimbStates() { return &ms_oClimbStates; }

const TCHAR *ATimmy::GetIconSection() { return GetData()->m_szIcon; }

void ATimmy::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Recoil2:
    case STATE_Recoil3:
    case STATE_KnockUp:
    case STATE_BlownUp: {
        TVector4 vPosition = GetPosition();
        vPosition.y -= GetData()->m_fHeight;
        if (TVector4::Distance(vPosition, m_pCosmo->GetPosition()) < GetData()->m_fTumbleDistance)
            m_pCosmo->SetState(AFairy::STATE_Tumble);
        if (TVector4::Distance(vPosition, m_pWanda->GetPosition()) < GetData()->m_fTumbleDistance)
            m_pWanda->SetState(AFairy::STATE_Tumble);
        break;
    }
    case STATE_Attack1:
    case STATE_Attack2: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(a_iState) + GetStateComponent()->GetStateLength(a_iState + 1);
        Lunge(fTime, GetData()->m_fLungeSpeed, GetData()->m_fLungeDrag);
        break;
    }
    case STATE_Attack1Hit:
    case STATE_Attack2Hit:
        Attack(GetData()->m_fAttackAngle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_TimmyMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRadius, GetData()->m_fAttackHeight,
               GetData()->m_iDamage, GetData()->m_iRecoil);
        break;
    case STATE_Attack3: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(STATE_Attack3) + GetStateComponent()->GetStateLength(STATE_Attack3Hit);
        Lunge(fTime, GetData()->m_fLunge3Speed, GetData()->m_fLunge3Drag);
        break;
    }
    case STATE_Attack3Hit:
        Attack(GetData()->m_fAttack3Angle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_TimmyMelee, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius, GetData()->m_fAttack3Height,
               GetData()->m_iDamage3, GetData()->m_iRecoil3);
        break;
    }
    if (IsMalletState(a_iState) == TTRUE) {
        // Cosmo turns into the mallet.
        m_pMallet->SetVisible(TTRUE);
        UpdateMallet();
        m_pCosmo->SetState(AFairy::STATE_Attack);
    }
    if (IsCatapultState(a_iState) == TTRUE) {
        m_pCosmo->SetState(AFairy::STATE_Hidden);
        m_pWanda->SetState(AFairy::STATE_Hidden);
    }
    APlayerEntity::OnEnterState(a_iState);
}

void ATimmy::OnLeaveState(TINT a_iState)
{
    APlayerEntity::OnLeaveState(a_iState);
    if (IsMalletState(a_iState) == TTRUE) {
        m_pMallet->SetVisible(TFALSE);
        m_pCosmo->SetState(AFairy::STATE_Follow);
    }
    if (IsCatapultState(a_iState) == TTRUE) {
        m_pCosmo->SetState(AFairy::STATE_Follow);
        m_pWanda->SetState(AFairy::STATE_Follow);
    }
}

void ATimmy::Tick(TFLOAT a_fDeltaTime) { APlayerEntity::Tick(a_fDeltaTime); }

void ATimmy::SetInDeathZone(TBOOL a_bInDeathZone)
{
    if (a_bInDeathZone == TTRUE) {
        m_pWanda->SetState(m_pWanda->IsTumbling() ? AFairy::STATE_StopTumbling : AFairy::STATE_Stop);
        m_pCosmo->SetState(m_pCosmo->IsTumbling() ? AFairy::STATE_StopTumbling : AFairy::STATE_Stop);
    } else {
        m_pWanda->SetState(m_pWanda->IsTumbling() ? AFairy::STATE_StopTumbling : AFairy::STATE_Follow);
        m_pCosmo->SetState(m_pCosmo->IsTumbling() ? AFairy::STATE_StopTumbling : AFairy::STATE_Follow);
    }
    APlayerEntity::SetInDeathZone(a_bInDeathZone);
}

TINT ATimmy::GetSpecialState() { return STATE_Special; }

TFLOAT ATimmy::GetSpecialCost() { return GetData()->m_fSpecialCost; }

TBOOL ATimmy::CanUseSpecial()
{
    TBOOL bResult = TFALSE;
    if (m_pWanda->CanAttack() && APlayerEntity::CanUseSpecial())
        bResult = TTRUE;
    return bResult;
}

void ATimmy::UpdateAttack(TFLOAT a_fDeltaTime)
{
    TINT iOldState = m_iEntityState;
    APlayerEntity::UpdateAttack(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_Special:
        // Wanda does it.
        SetState(iOldState);
        m_pWanda->SetState(AFairy::STATE_Attack);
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
    if (IsMalletState(m_iEntityState) == TTRUE) {
        UpdateMallet();
        m_pMallet->Update(a_fDeltaTime);
    } else {
        m_fAttackEndTime = -1.0f;
    }
}

TINT ATimmy::GetFirstAttackState()
{
    // One he has blown up gets the last attack at once.
    if (HasBlownUpEnemy(GetData()->m_fAttack3Angle, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius,
                        GetData()->m_fAttack3Height * 2.0f) == TTRUE)
        return STATE_Attack3;
    return STATE_Attack1;
}

TINT ATimmy::GetNextAttackState(TINT a_iState)
{
    if (m_iNumAttacks > 3)
        return STATE_Attack3;
    if (a_iState == STATE_Attack1)
        return STATE_Attack2;
    if (a_iState == STATE_Attack2)
        return STATE_Attack1;
    return -1;
}

TBOOL ATimmy::CanChainFromState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_Attack1End || a_iState == STATE_Attack2End)
        bResult = TTRUE;
    return bResult;
}

TBOOL ATimmy::IsComboState(TINT a_iState)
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

TBOOL ATimmy::CanJumpFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ATimmy::CanSwapFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ATimmy::CanAttackFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ATimmy::CanClimbFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ATimmy::CanUseFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

TBOOL ATimmy::IsMalletState(TINT a_iState)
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
    case STATE_AttackIdle:
    case STATE_AttackRun:
        return TTRUE;
    }
    return TFALSE;
}

void ATimmy::UpdateMallet()
{
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iMalletNode, &oMatrix);
    m_pMallet->SetMatrix(oMatrix);
}

void ATimmy::ResetMotor(TBOOL a_bSetRespawnPoint)
{
    APlayerEntity::ResetMotor(a_bSetRespawnPoint);
    m_pCosmo->SetState(AFairy::STATE_Teleport);
    m_pWanda->SetState(AFairy::STATE_Teleport);
}

void ATimmy::InitBlockState() { SetState(STATE_Block); }

TBOOL ATimmy::UpdateBlockState(TFLOAT a_fDeltaTime) { return HasStateFinished(); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ATimmy_Stripped()
{
    return -1.0f;
}
