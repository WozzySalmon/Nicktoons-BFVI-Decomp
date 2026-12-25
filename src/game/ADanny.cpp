// Unit 0x7F110EAC-0x7F111BDC: ADanny (include/game/ADanny.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ADanny.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AGenericProjectile.h"
#include "game/AModelInstance.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/AProjectileManager.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerManager.h"
#include "game/AAttackMessage.h"

extern const TFLOAT g_fMinSpeed;
extern const TFLOAT g_fNearGround;
extern const TFLOAT g_fLanded;

TDEFINE_CLASS(ADanny, APlayerEntity, 0x0, 16);

ADanny::ADanny() {}

ADanny::~ADanny() {}

void ADanny::Create()
{
    APlayerEntity::Create();
    APlayerManager::ms_pSingleton->AddCharacter(this);
    AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_EctoBolt, 20);
    m_iBoltNode = GetModelComponent()->m_pModelInstance->GetNode("ch_r_locator");
}

void ADanny::CreateBehaviour() { m_pBehaviour = new APlayerBehaviour(this); }

void ADanny::CreateSchedule() { m_pSchedule = new APlayerSchedule(this); }

void ADanny::OnDataLoad() { APlayerEntity::OnDataLoad(); }

void ADanny::OnEnterState(TINT a_iState)
{
    APlayerEntity::OnEnterState(a_iState);
    switch (a_iState) {
    case STATE_Attack1:
    case STATE_Attack2: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(a_iState) + GetStateComponent()->GetStateLength(a_iState + 1);
        Lunge(fTime, GetData()->m_fLungeSpeed, GetData()->m_fLungeDrag);
        break;
    }
    case STATE_Attack1Hit:
    case STATE_Attack2Hit:
        Attack(GetData()->m_fAttackAngle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_DannyMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRadius, GetData()->m_fAttackHeight,
               GetData()->m_iDamage, GetData()->m_iRecoil);
        break;
    case STATE_Attack3: {
        TFLOAT fTime = GetStateComponent()->GetStateLength(STATE_Attack3) + GetStateComponent()->GetStateLength(STATE_Attack3Hit);
        Lunge(fTime, GetData()->m_fLunge3Speed, GetData()->m_fLunge3Drag);
        break;
    }
    case STATE_Attack3Hit:
        Attack(GetData()->m_fAttack3Angle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_DannyMelee, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius, GetData()->m_fAttack3Height,
               GetData()->m_iDamage3, GetData()->m_iRecoil3);
        break;
    case STATE_Shoot:
    case STATE_RunShoot:
    case STATE_AirShoot:
        GetPoseController()->ClearPose();
        break;
    case STATE_ShootHit:
    case STATE_RunShootHit:
    case STATE_AirShootHit: {
        AGenericProjectile *pBolt = (AGenericProjectile *)AProjectileManager::ms_pSingleton->CreateProjectile(PROJECTILETYPE_EctoBolt);
        if (pBolt) {
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iBoltNode, &oMatrix);
            pBolt->SetPosition(oMatrix.GetTranslation());
            {
                TVector4 vVelocity = GetAimDirection() * GetData()->m_fBoltSpeed;
                pBolt->SetVelocity(vVelocity);
            }
            TVector4 vAcceleration = GetAimDirection();
            vAcceleration.NormaliseXZ();
            vAcceleration.Negate3(vAcceleration);
            vAcceleration *= GetData()->m_fBoltDeceleration;
            vAcceleration.y = GetData()->m_fBoltGravity;
            pBolt->SetAcceleration(vAcceleration);
            pBolt->SetAttackType(AAttackMessage::ATTACK_DannyBolt);
            pBolt->m_iDamage = GetData()->m_iBoltDamage;
            pBolt->m_iRecoil = GetData()->m_iBoltRecoil;
            pBolt->m_fLifetime = GetData()->m_fBoltLifetime;
            pBolt->Activate(this);
        }
        break;
    }
    }
}

void ADanny::OnLeaveState(TINT a_iState) { APlayerEntity::OnLeaveState(a_iState); }

void ADanny::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) { APlayerEntity::HandleEntityIO(a_pCaller, a_rcPacket); }

void ADanny::Tick(TFLOAT a_fDeltaTime) { APlayerEntity::Tick(a_fDeltaTime); }

void ADanny::UpdateAttack(TFLOAT a_fDeltaTime)
{
    APlayerEntity::UpdateAttack(a_fDeltaTime);
    switch (m_iEntityState) {
    case STATE_AirShootHit:
    case STATE_AirShootEnd:
        if (HasStateTimedOut() == TTRUE) {
            if (m_iEntityState == STATE_AirShootHit)
                SetState(STATE_AirShootEnd);
            else
                SetState(GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunDoubleJumpFall : STATE_DoubleJumpFall);
        } else if (GetMotor()->IsOnGround(g_fLanded) == TTRUE) {
            SetState(GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunDoubleJumpLand : STATE_DoubleJumpLand);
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
        if (HasStateTimedOut() == TTRUE)
            SetState(STATE_AttackIdle);
        break;
    case STATE_Attack3Hit:
    case STATE_ShootEnd:
    case STATE_RunShootEnd:
        if (HasStateTimedOut() == TTRUE)
            SetState(GetMoveState());
        break;
    case STATE_AttackIdle:
        if (HasStateTimedOut() == TTRUE || GetMotor()->GetCurrentSpeed() > g_fMinSpeed)
            SetState(GetMoveState());
        break;
    }
}

TINT ADanny::GetFirstAttackState()
{
    // One it has blown up gets the last attack at once.
    if (HasBlownUpEnemy(GetData()->m_fAttack3Angle, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius,
                        GetData()->m_fAttack3Height * 2.0f) == TTRUE)
        return STATE_Attack3;
    return STATE_Attack2;
}

TINT ADanny::GetNextAttackState(TINT a_iState)
{
    if (m_iNumAttacks > 3)
        return STATE_Attack3;
    if (a_iState == STATE_Attack1)
        return STATE_Attack2;
    if (a_iState == STATE_Attack2)
        return STATE_Attack1;
    return -1;
}

TBOOL ADanny::CanChainFromState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_Attack1End || a_iState == STATE_Attack2End)
        bResult = TTRUE;
    return bResult;
}

TBOOL ADanny::IsComboState(TINT a_iState)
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

TINT ADanny::GetSpecialState()
{
    if (GetMotor()->IsOnGround(g_fNearGround) != TTRUE)
        return STATE_AirShoot;
    return GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunShoot : STATE_Shoot;
}

TFLOAT ADanny::GetSpecialCost() { return GetData()->m_fSpecialCost; }

TBOOL ADanny::IsSpecialState(TINT a_iState)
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
    default:
        return TFALSE;
    }
}

TBOOL ADanny::CanJumpFromState(TINT a_iState) { return a_iState == STATE_AttackIdle; }
TBOOL ADanny::CanSwapFromState(TINT a_iState) { return a_iState == STATE_AttackIdle; }

TBOOL ADanny::CanAttackFromState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_AttackIdle:
    case STATE_ShootEnd:
    case STATE_RunShootEnd:
    case STATE_AirShootEnd:
        return TTRUE;
    }
    return TFALSE;
}

const APlayerEntity::States ADanny::ms_oStates = {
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

const APlayerEntity::States *ADanny::GetStates() { return &ms_oStates; }

const APlayerEntity::ClimbStates ADanny::ms_oClimbStates = {
    STATE_ClimbIdle, STATE_ClimbLeft, STATE_ClimbRight, STATE_ClimbUp, STATE_ClimbDown,
    STATE_ClimbDownFrom, STATE_ClimbOff, STATE_ClimbLeap, STATE_ClimbLeapFall,
};

const APlayerEntity::ClimbStates *ADanny::GetClimbStates() { return &ms_oClimbStates; }

const TCHAR *ADanny::GetIconSection() { return GetData()->m_szIcon; }
TINT ADanny::DoesAIBlock() { return GetData()->m_bAIBlocks != TFALSE; }
TINT ADanny::DoesAIFightBack() { return GetData()->m_bAIFightsBack != TFALSE; }
TFLOAT ADanny::GetTargetRange() { return GetData()->m_fTargetRange; }
TFLOAT ADanny::GetTargetMinDot() { return GetData()->m_fTargetMinDot; }
TFLOAT ADanny::GetSpecialRange() { return GetData()->m_fSpecialRange; }
TFLOAT ADanny::GetSpecialMinDot() { return GetData()->m_fSpecialMinDot; }
TFLOAT ADanny::GetSpecialAngle() { return GetData()->m_fSpecialAngle; }
TFLOAT ADanny::GetTargetAngle() { return GetData()->m_fTargetAngle; }
const TCHAR *ADanny::GetModelName() { return GetData()->m_szModel; }

TBOOL ADanny::CanMove()
{
    TBOOL bResult = TFALSE;
    if (!Unk7F111A34() && APlayerEntity::CanMove())
        bResult = TTRUE;
    return bResult;
}

TBOOL ADanny::Unk7F111A34() { return TFALSE; }

TINT ADanny::GetNumFidgets() { return 2; }

TINT ADanny::GetFidgetState(TINT a_iIndex)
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

TBOOL ADanny::IsFidgetState(TINT a_iState) { return a_iState == STATE_Fidget1 || a_iState == STATE_Fidget2; }

TBOOL ADanny::CanBeHit(TINT a_iType)
{
    TBOOL bResult = TFALSE;
    if (!Unk7F111A34() && APlayerEntity::CanBeHit(a_iType))
        bResult = TTRUE;
    return bResult;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ADanny_Stripped()
{
    return -1.0f;
}
