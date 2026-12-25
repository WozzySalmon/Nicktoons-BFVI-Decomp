// Unit 0x7F116E94-0x7F1181C4: ASam (include/game/ASam.h).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityComponents.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AEntityParams.h"
#include "game/AGenericProjectile.h"
#include "game/AModelInstance.h"
#include "game/APickupSamPowerSuit.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerSchedule.h"
#include "game/AProjectileManager.h"
#include "game/ASam.h"
#include "game/ASamPeelerSuit.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayer.h"
#include "game/APlayerManager.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "game/AAttackMessage.h"
#include "game/APickupTypes.h"

extern const TFLOAT g_fMinSpeed;
extern const TFLOAT g_fNearGround;
extern const TFLOAT g_fLanded;

TDEFINE_CLASS(ASam, APlayerEntity, 0x10000, 16);

ASam::ASam() : m_iHandNode(-1), m_bCanDoubleJump(TTRUE), m_iSuitID(-1), m_bInSuit(TFALSE), m_pSuit(TNULL) {}

ASam::~ASam() {}

void ASam::ProcessParams(AEntityParams *a_pParams)
{
    APlayerEntity::ProcessParams(a_pParams);
    if (a_pParams->m_iNumLinks > 0)
        m_iSuitID = a_pParams->m_piLinks[0];
}

void ASam::Create()
{
    APlayerEntity::Create();
    APlayerManager::ms_pSingleton->AddCharacter(this);
    m_iHandNode = GetModelComponent()->m_pModelInstance->GetNode("cb_handr");
    AProjectileManager::ms_pSingleton->InitPool(PROJECTILETYPE_Peeler, 10);
}

void ASam::PostCreate()
{
    APlayerEntity::PostCreate();
    if (m_iSuitID != -1) {
        m_pSuit = (ASamPeelerSuit *)sm_EntityHash[m_iSuitID];
        m_pSuit->m_pSam = this;
    }
}

void ASam::CreateBehaviour() { m_pBehaviour = new APlayerBehaviour(this); }

void ASam::CreateSchedule() { m_pSchedule = new APlayerSchedule(this); }

void ASam::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_bInSuit)
        APlayerEntity::Tick(a_fDeltaTime);
}

TINT ASam::DoesAIFightBack() { return GetData()->m_bAIFightsBack != TFALSE; }
TINT ASam::DoesAIBlock() { return GetData()->m_bAIBlocks != TFALSE; }
const TCHAR *ASam::GetModelName() { return GetData()->m_szModel; }
TFLOAT ASam::GetVisualRange() { return GetData()->m_fVisualRange; }
TFLOAT ASam::GetTargetRange() { return GetData()->m_fTargetRange; }
TFLOAT ASam::GetTargetMinDot() { return GetData()->m_fTargetMinDot; }
TFLOAT ASam::GetSpecialRange() { return GetData()->m_fSpecialRange; }
TFLOAT ASam::GetSpecialMinDot() { return GetData()->m_fSpecialMinDot; }
TFLOAT ASam::GetSpecialAngle() { return GetData()->m_fSpecialAngle; }
TFLOAT ASam::GetTargetAngle() { return GetData()->m_fTargetAngle; }

const APlayerEntity::States ASam::ms_oStates = {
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

const APlayerEntity::States *ASam::GetStates() { return &ms_oStates; }

const APlayerEntity::ClimbStates ASam::ms_oClimbStates = {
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

const APlayerEntity::ClimbStates *ASam::GetClimbStates() { return &ms_oClimbStates; }

void ASam::OnEnterState(TINT a_iState)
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
        Attack(GetData()->m_fAttackAngle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_SamMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRadius, GetData()->m_fAttackHeight,
               GetData()->m_iDamage, GetData()->m_iRecoil);
        break;
    case STATE_Attack3: {
        GetPoseController()->ClearPose();
        TFLOAT fTime = GetStateComponent()->GetStateLength(STATE_Attack3) + GetStateComponent()->GetStateLength(STATE_Attack3Hit);
        Lunge(fTime, GetData()->m_fLunge3Speed, GetData()->m_fLunge3Drag);
        break;
    }
    case STATE_Attack3Hit:
        Attack(GetData()->m_fAttack3Angle, AEntityIOPacket::MESSAGE_PlayerAttack, AAttackMessage::ATTACK_SamMelee, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius, GetData()->m_fAttack3Height,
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
        AGenericProjectile *pPeeler = (AGenericProjectile *)AProjectileManager::ms_pSingleton->CreateProjectile(PROJECTILETYPE_Peeler);
        if (pPeeler) {
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHandNode, &oMatrix);
            pPeeler->SetPosition(oMatrix.GetTranslation());
            {
                TVector4 vVelocity = GetAimDirection() * GetData()->m_fPeelerSpeed;
                pPeeler->SetVelocity(vVelocity);
            }
            TVector4 vAcceleration = GetAimDirection();
            vAcceleration.NormaliseXZ();
            vAcceleration.Negate3(vAcceleration);
            vAcceleration *= GetData()->m_fPeelerDeceleration;
            vAcceleration.y = GetData()->m_fPeelerGravity;
            pPeeler->SetAcceleration(vAcceleration);
            pPeeler->SetAttackType(AAttackMessage::ATTACK_SamPeeler);
            pPeeler->m_iDamage = GetData()->m_iPeelerDamage;
            pPeeler->m_iRecoil = GetData()->m_iPeelerRecoil;
            pPeeler->m_fLifetime = GetData()->m_fPeelerLifetime;
            pPeeler->Activate(this);
        }
        break;
    }
    case STATE_Jump:
    case STATE_RunJump:
        m_bCanDoubleJump = TTRUE;
        break;
    }
}

TBOOL ASam::CanDoubleJump()
{
    TBOOL bResult = TFALSE;
    if (m_bCanDoubleJump && APlayerEntity::CanDoubleJump())
        bResult = TTRUE;
    return bResult;
}

void ASam::UpdateAttack(TFLOAT a_fDeltaTime)
{
    APlayerEntity::UpdateAttack(a_fDeltaTime);
    switch (m_iEntityState) {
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

TINT ASam::GetFirstAttackState()
{
    // One she has blown up gets the last attack at once.
    if (HasBlownUpEnemy(GetData()->m_fAttack3Angle, GetData()->m_fAttack3MinDot, GetData()->m_fAttack3Radius,
                        GetData()->m_fAttack3Height * 2.0f) == TTRUE)
        return STATE_Attack3;
    return STATE_Attack1;
}

TINT ASam::GetNextAttackState(TINT a_iState)
{
    if (m_iNumAttacks > 3)
        return STATE_Attack3;
    if (a_iState == STATE_Attack1)
        return STATE_Attack2;
    if (a_iState == STATE_Attack2)
        return STATE_Attack1;
    return -1;
}

TBOOL ASam::CanChainFromState(TINT a_iState)
{
    TBOOL bResult = TFALSE;
    if (a_iState == STATE_Attack1End || a_iState == STATE_Attack2End)
        bResult = TTRUE;
    return bResult;
}

TBOOL ASam::IsComboState(TINT a_iState)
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

TINT ASam::GetSpecialState()
{
    if (GetMotor()->IsOnGround(g_fNearGround) != TTRUE)
        return STATE_AirShoot;
    return GetMotor()->GetCurrentSpeed() > g_fMinSpeed ? STATE_RunShoot : STATE_Shoot;
}

TFLOAT ASam::GetSpecialCost() { return GetData()->m_fSpecialCost; }

TBOOL ASam::IsSpecialState(TINT a_iState)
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

TBOOL ASam::CanAttackFromState(TINT a_iState)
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

TBOOL ASam::CanJumpFromState(TINT a_iState) { return a_iState == STATE_AttackIdle; }
TBOOL ASam::CanSwapFromState(TINT a_iState) { return a_iState == STATE_AttackIdle; }

const TCHAR *ASam::GetIconSection() { return GetData()->m_szIcon; }

void ASam::InitBlockState() { SetState(STATE_Block); }

TBOOL ASam::UpdateBlockState(TFLOAT a_fDeltaTime) { return HasStateFinished(); }

void ASam::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Collect && ((TINT *)a_rcPacket.m_pData)[0] == PICKUPTYPE_SamPowerSuit) {
        TFLOAT fTime = ((TINT *)a_rcPacket.m_pData)[1];
        m_pEntry->StartInvulnerability(fTime);
        m_pEntry->StartDamageBoost(fTime, ((APickupSamPowerSuit *)a_pCaller)->GetFactor());
        m_pEntry->StartUnlimitedEnergy(fTime);
        SetInSuit(TTRUE);
    } else {
        APlayerEntity::HandleEntityIO(a_pCaller, a_rcPacket);
    }
}

void ASam::SetInSuit(TBOOL a_bInSuit)
{
    if (m_bInSuit == a_bInSuit)
        return;
    m_bInSuit = a_bInSuit;
    APlayerEntity *pOld;
    APlayerEntity *pNew;
    if (a_bInSuit) {
        pOld = this;
        pNew = m_pSuit;
    } else {
        pOld = m_pSuit;
        pNew = this;
    }
    {
        TMatrix44 oNewTransform = pNew->GetTransform();
        TMatrix44 oOldTransform = pOld->GetTransform();
        TVector4 vNewVelocity = pNew->GetMotor()->GetVelocity();
        TVector4 vOldVelocity = pOld->GetMotor()->GetVelocity();

        pNew->SetVisible(TTRUE);
        pNew->SetHash(1);
        pNew->SetMatrix(oOldTransform);
        pNew->SetPosition(pOld->GetPosition());
        pNew->GetMotor()->SetVelocity(vOldVelocity);
        pNew->m_pShell = pOld->m_pShell;
        pNew->SetState(pNew->GetMoveState());
        pNew->SetRespawnPoint(pOld->m_vRespawnPoint);

        pOld->SetVisible(TFALSE);
        pOld->SetHash(0);
        pOld->SetMatrix(oNewTransform);
        pOld->SetPosition(pNew->GetPosition());
        pOld->GetMotor()->SetVelocity(vNewVelocity);
        pOld->m_pShell = TNULL;
        APlayerManager::ms_pSingleton->ReplaceCharacter(pOld, pNew);
    }
    TParticleEffectManager *pEffects = TParticleSystem::GetSingleton()->GetEffectManager();
    TINT iEffect = pEffects->FindEffect("Chr_MagicPoof");
    if (iEffect >= 0) {
        TParticleEffectInstance *pEffect = pEffects->StartEffect(pEffects->GetEffect(iEffect));
        if (pEffect) {
            TMatrix44 oMatrix = TMatrix44::IDENTITY;
            oMatrix.SetTranslation(GetCollisionObject()->GetCenter());
            pEffect->SetTransform(oMatrix);
        }
    }
}

TINT ASam::GetNumFidgets() { return 2; }

TINT ASam::GetFidgetState(TINT a_iIndex)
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

TBOOL ASam::IsFidgetState(TINT a_iState) { return a_iState == STATE_Fidget1 || a_iState == STATE_Fidget2; }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASam_Stripped()
{
    return -1.0f;
}
