// Unit 0x7F0E36A4-0x7F0E5820: ACrustyArmoured.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEnemySchedule.h"
#include "game/ACrustyArmoured.h"
#include "game/ACrustyArmouredBehaviour.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileCrustyBoomerang.h"
#include "game/AProjectileManager.h"
#include "game/APropCrustyShell.h"
#include "game/ARandom.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "game/AModelFactory.h"
#include "game/AAttackMessage.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"


TDEFINE_CLASS(ACrustyArmoured, AEnemy, 0x10000, 16);

APropCrustyShell **ACrustyArmoured::ms_ppShells = TNULL;
TINT ACrustyArmoured::ms_iNumShells = 0;

ACrustyArmoured::ACrustyArmoured()
    : m_iUnused1F8(0), m_pShell(TNULL), m_pTargetShell(TNULL), m_bLostShell(TFALSE), m_pEyes(TNULL), m_iArmNode(-1), m_iShellNode(-1),
      m_pBoomerang(TNULL), m_fShellTimer(-1.0f), m_iLookAnim(-1), m_iNumBadJumps(0), m_fBadJumpTimer(0.0f)
{
    m_pEyes = AModelFactory::ms_pSingleton->CreateInstance("CrustyEyes.trb", 1);
    m_pEyes->m_uiFlags &= ~1;
}

ACrustyArmoured::~ACrustyArmoured()
{
    AModelFactory::ms_pSingleton->DestroyInstance(m_pEyes);
}

void ACrustyArmoured::CreateBehaviour() { m_pBehaviour = new ACrustyArmouredBehaviour(this); }

void ACrustyArmoured::CreateSchedule() { m_pSchedule = new ACrustyArmouredSchedule(this); }

void ACrustyArmoured::Create()
{
    AEnemy::Create();
    m_iArmNode = GetModelComponent()->m_pModelInstance->GetNode("CB_ArmForeR");
    m_iShellNode = GetModelComponent()->m_pModelInstance->GetNode("ch_ShellLocator");
}

void ACrustyArmoured::SetActive(TBOOL a_bActive, TBOOL a_bHidden)
{
    AEnemy::SetActive(a_bActive, TFALSE);
    if (a_bActive) {
        GetSchedule()->ResetComponent();
        m_pTargetShell = TNULL;
        m_iUnused1F8 = 0;
        APropCrustyShell *pShell = GetFreeShell();
        m_bLostShell = TFALSE;
        m_pShell = pShell;
        if (m_pShell) {
            m_pShell->SetOwner(this);
            m_pShell->SetActive(a_bActive, a_bHidden);
            m_iShellHealth = GetData()->m_iShellLife;
            if (a_bHidden) {
                // It waits under the shell.
                TVector4 vFacing = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
                vFacing.w = 1.0f;
                m_bHiding = TTRUE;
                SetState(STATE_Hide);
                GetMotor()->m_bEnabled = 0;
                m_pShell->SetPosition(GetPosition());
                m_pShell->SetFacing(vFacing);
                m_pEyes->m_uiFlags |= 1;
            } else {
                TMatrix44 oMatrix;
                GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iShellNode, &oMatrix);
                TVector4 vPosition = oMatrix.GetTranslation();
                m_pShell->SetPosition(vPosition);
                TVector4 vFacing = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
                vFacing.w = 1.0f;
                m_pShell->SetFacing(vFacing);
                m_bHiding = TFALSE;
                SetState(STATE_Appear);
            }
        }
    } else if (m_pShell) {
        m_pShell->SetActive(TFALSE, TFALSE);
    }
}

void ACrustyArmoured::OnDataLoad()
{
    SetBBox(*GetData()->m_pvHalfSize);
    AEnemy::OnDataLoad();
}

void ACrustyArmoured::PostCreate()
{
    AEnemy::PostCreate();
    m_iLookAnim = m_pEyes->m_pAnimInterface->GetAnimID("Look");
}

void ACrustyArmoured::Tick(TFLOAT a_fDeltaTime)
{
    AEnemy::Tick(a_fDeltaTime);
    if (m_iLookAnim >= 0 && !m_pEyes->m_pAnimInterface->GetAnimation(m_iLookAnim))
        m_pEyes->m_pAnimInterface->AddAnim(m_iLookAnim, 0.15f, 1.0f, 1.0f);
    if (m_pShell) {
        if (m_iEntityState == STATE_Hide) {
            if (m_pShell->GetState() == APropCrustyShell::STATE_Uncovered) {
                GetSchedule()->StartSchedule(AEnemySchedule::ENEMYSCHEDULE_Spawn);
                m_bHiding = TFALSE;
            }
            SetPosition(m_pShell->GetPosition());
        } else {
            TVector4 vPosition;
            if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
                TMatrix44 oMatrix;
                GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iShellNode, &oMatrix);
                oMatrix.RotateY(-g_fHalfPi);
                oMatrix.RotateZ(g_fHalfPi);
                m_pShell->SetMatrix(oMatrix);
                vPosition = oMatrix.GetTranslation();
            } else {
                vPosition = GetPosition();
                vPosition.y -= GetHalfSize().y * 2.0f;
            }
            m_pShell->SetPosition(vPosition);
        }
    }
    if (!m_pShell && !m_pTargetShell && !IsDead()) {
        if (m_fShellTimer < 0.0f)
            FindShell();
        else
            m_fShellTimer -= a_fDeltaTime;
    }
    if (m_pTargetShell && m_pTargetShell->GetState() != APropCrustyShell::STATE_Targeted)
        m_pTargetShell->SetTargeted(TFALSE);
    if (m_fBadJumpTimer > 0.0f) {
        m_fBadJumpTimer -= a_fDeltaTime;
        if (m_fBadJumpTimer <= 0.0f)
            ResetBadJumps();
    }
}

void ACrustyArmoured::PreRenderUpdate()
{
    AEnemy::PreRenderUpdate();
    m_pEyes->SetMatrix(m_oMatrix);
}

void ACrustyArmoured::StartStatesForTask(TINT a_eTask)
{
    switch (a_eTask) {
    case ACrustyArmouredSchedule::TASK_GotoShell:
        GetCollisionObject()->m_iGroups = CollisionMask_Solid & ~CollisionMask_Props;
        SetState(STATE_Run);
        break;
    case ACrustyArmouredSchedule::TASK_PickUpShell:
        SetState(STATE_PickUpStart);
        GetCollisionObject()->m_iGroups = CollisionMask_Solid;
        break;
    }
    AEnemy::StartStatesForTask(a_eTask);
}

TBOOL ACrustyArmoured::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case ACrustyArmouredSchedule::TASK_GotoShell:
        return TFALSE;
    case ACrustyArmouredSchedule::TASK_PickUpShell:
        return UpdatePickUpState();
    default:
        return AEnemy::UpdateCurrentStateTask(a_fDeltaTime);
    }
}

void ACrustyArmoured::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Throw:
        ResetBadJumps();
        break;
    case STATE_Hide:
        SetVisible(TFALSE);
        m_iCollisionMask = 0;
        m_pCollision->m_iGroups = 0;
        break;
    case STATE_Appear:
        SetVisible(TTRUE);
        m_iCollisionMask = CollisionMask_Enemies;
        m_pCollision->m_iGroups = CollisionMask_Solid;
        GetMotor()->m_bEnabled = 1;
        CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_CrustyArmouredMelee, -1.0f, GetData()->m_fAttackRadius, GetHalfSize().y * 2.0f, 0.0f,
                            GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
        break;
    case STATE_JumpLand:
    case STATE_ChargeLand:
        UpdateJump(0.0f);
        break;
    case STATE_PickUp: {
        m_pTargetShell->GetCollisionObject()->m_iGroups = 0;
        m_pTargetShell->m_iCollisionMask = 0;
        SetPosition(m_pTargetShell->GetPosition());
        TVector4 vFacing = m_pTargetShell->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
        vFacing.w = 1.0f;
        vFacing.NormaliseXZ();
        SetFacing(vFacing);
        break;
    }
    case STATE_PickUpEnd:
        if (!m_pShell && m_pTargetShell) {
            m_pShell = m_pTargetShell;
            m_pShell->PutOn(this);
            m_pTargetShell = TNULL;
            m_iShellHealth = GetData()->m_iShellLife;
        }
    case STATE_Charge:
        LaunchJump(TFALSE);
        break;
    default:
        AEnemy::OnEnterState(a_iState);
        break;
    }
}

void ACrustyArmoured::OnLeaveState(TINT a_iState)
{
    switch (a_iState) {
    case STATE_Hide:
        if (m_pEyes)
            m_pEyes->m_uiFlags &= ~1;
    case STATE_ThrowEnd:
        ThrowBoomerang();
        break;
    default:
        AEnemy::OnLeaveState(a_iState);
        break;
    }
}

void ACrustyArmoured::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (m_bHiding || m_eCurrentTask == ACrustyArmouredSchedule::TASK_PickUpShell)
        return;
    AEnemy::HandleEntityIO(a_pCaller, a_rcPacket);
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PropAttack) {
        if (m_pShell && m_iShellHealth <= 0) {
            // It loses its shell, which flies away from the one who hit it.
            m_bLostShell = TTRUE;
            TVector4 vVelocity = GetPosition() - a_pCaller->GetPosition();
            TFLOAT fAngle = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(GetData()->m_fShellAngle, GetData()->m_fShellAngle + g_fHalfPi);
            if (ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f) > 0.0f)
                vVelocity.RotateY(fAngle);
            else
                vVelocity.RotateY(-fAngle);
            TFLOAT fSpeed = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(GetData()->m_fShellSpeedMin, GetData()->m_fShellSpeedMax);
            vVelocity.NormaliseXZ();
            TFLOAT fLift = GetData()->m_fShellLift * 0.4f;
            vVelocity *= fSpeed * fLift;
            vVelocity.y = -GetData()->m_fShellLift;
            m_pShell->Throw(vVelocity);
            m_pShell = TNULL;
        }
        if (m_pTargetShell)
            ForgetShell();
    }
}

void ACrustyArmoured::TakeDamage(TINT a_iDamage)
{
    if (m_pShell)
        m_iShellHealth -= a_iDamage;
    else
        m_iHealth -= a_iDamage;
}

void ACrustyArmoured::InitAttackState()
{
    switch (GetBehaviour()->GetCurrentAttackType()) {
    case ACrustyArmouredBehaviour::ATTACKTYPE_Charge:
        if (StartJump(TVector4::VEC_ZERO, TTRUE)) {
            TVector4 vFacing = m_vJump;
            vFacing.NormaliseXZ();
            GetMotor()->SetFacing(vFacing);
            SetState(STATE_ChargeStart);
        }
        break;
    case ACrustyArmouredBehaviour::ATTACKTYPE_Jump:
        SetState(STATE_JumpStart);
        break;
    case ACrustyArmouredBehaviour::ATTACKTYPE_Throw:
        SetState(STATE_Throw);
        break;
    default:
        SetState(STATE_JumpStart);
        break;
    }
}

TBOOL ACrustyArmoured::UpdateAttackState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
    case STATE_JumpStart:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        if (HasStateTimedOut()) {
            if (!StartJump(TVector4::VEC_ZERO, TFALSE))
                return TTRUE;
            SetState(m_iEntityState + 1);
        }
        return TFALSE;
    default:
        return TTRUE;
    case STATE_ChargeStart:
        if (HasStateFinished())
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_Jump:
    case STATE_Charge:
        if (HasStateTimedOut() || !UpdateJump(a_fDeltaTime))
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_JumpLand:
    case STATE_ThrowRecover:
    case STATE_ChargeLand:
        return HasStateTimedOut();
    case STATE_Throw:
        ((AEnemyBehaviour *)GetBehaviour())->FaceEnemyPredictedPosition(0.5f, TFALSE, TNULL);
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_ThrowEnd:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    }
}

void ACrustyArmoured::ThrowBoomerang()
{
    m_pBoomerang = (AProjectileCrustyBoomerang *)AProjectileManager::GetSingleton()->CreateProjectile(3);
    if (m_pBoomerang) {
        m_pBoomerang->m_fRadius = 1.0f;
        m_pBoomerang->m_iAttackType = AAttackMessage::ATTACK_CrustyBoomerang;
        m_pBoomerang->m_iDamage = GetData()->m_iBoomerangDamage;
        m_pBoomerang->m_iRecoil = GetData()->m_iBoomerangRecoil;
        m_pBoomerang->SetOwner(this);
        m_pBoomerang->m_uiProjectileFlags |= 1;
        m_pBoomerang->m_uiProjectileFlags |= 2;
        TMatrix44 oMatrix;
        GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iArmNode, &oMatrix);
        TVector4 vPosition = oMatrix.GetTranslation();
        m_pBoomerang->SetPosition(vPosition);
        m_pBoomerang->Launch();
        m_pBoomerang = TNULL;
    }
}

TBOOL ACrustyArmoured::StartJump(const TVector4 &a_rcTarget, TBOOL a_bNoMotor)
{
    TVector4 vTarget = TVector4::VEC_ZERO;
    if (GetBehaviour()->GetCurrentAttackType() == ACrustyArmouredBehaviour::ATTACKTYPE_Charge) {
        // It charges to a point beside its enemy.
        TFLOAT fDistance = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(GetData()->m_fChargeDistanceMin, GetData()->m_fChargeDistanceMax);
        TVector4 vDirection;
        if (GetBehaviour()->GetSelectedEnemy())
            vDirection = GetBehaviour()->GetSelectedEnemy()->GetPosition() - GetPosition();
        else
            vDirection = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
        vDirection.NormaliseXZ();
        vDirection.RotateY(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-GetData()->m_fChargeAngle, GetData()->m_fChargeAngle));
        if (((AEnemyBehaviour *)GetBehaviour())->GetSurroundPoint(vTarget, this, fDistance, TTRUE, TFALSE, TFALSE, TTRUE, vDirection) != 0)
            return TFALSE;
    }
    return AEnemy::StartJump(vTarget, a_bNoMotor);
}

TBOOL ACrustyArmoured::Unk112(ABaseEntity *a_pEntity)
{
    if (a_pEntity->GetFlags() & AEntityFlags::FLAG_Player) {
        TBOOL bResult = TFALSE;
        if (((APlayerEntity *)a_pEntity)->DoesAIBlock() || ((APlayerEntity *)a_pEntity)->DoesAIFightBack())
            bResult = TTRUE;
        return bResult;
    }
    return a_pEntity->IsA(&AVisibleEntity::ms_oClass);
}

void ACrustyArmoured::CheckAttackCollision()
{
    if (GetBehaviour()->GetCurrentAttackType() == ACrustyArmouredBehaviour::ATTACKTYPE_Jump)
        CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_CrustyArmouredMelee, GetData()->m_fAttackMinDot, GetData()->m_fAttackRadius, GetHalfSize().y * 2.0f,
                            0.0f, GetData()->m_iAttackDamage, GetData()->m_iAttackRecoil);
    else
        CheckMeleeCollision(0.0f, AEntityIOPacket::MESSAGE_EnemyAttack, AAttackMessage::ATTACK_CrustyArmouredMelee, GetData()->m_fChargeMinDot, GetData()->m_fChargeRadius, GetHalfSize().y * 2.0f,
                            0.0f, GetData()->m_iChargeDamage, GetData()->m_iChargeRecoil);
}

TBOOL ACrustyArmoured::CanJumpAnyway(TVector4 &a_rvGoal, TINT a_iResult)
{
    TFLOAT fRadius = m_fEntityRadius;
    if (GetBehaviour()->GetSelectedEnemy())
        fRadius += GetBehaviour()->GetSelectedEnemy()->m_fEntityRadius;
    fRadius *= fRadius;
    TBOOL bResult = a_iResult != 4 && TVector4::DistanceSq(GetPosition(), a_rvGoal) <= fRadius;
    if (!bResult) {
        m_iNumBadJumps++;
        m_fBadJumpTimer = 2.5f;
    }
    return bResult;
}

void ACrustyArmoured::ResetBadJumps()
{
    m_iNumBadJumps = 0;
    m_fBadJumpTimer = 0.0f;
}

void ACrustyArmoured::InitAppearState() { SetState(STATE_Appear); }

TBOOL ACrustyArmoured::UpdateAppearState(TFLOAT a_fDeltaTime)
{
    TBOOL bResult = TFALSE;
    switch (m_iEntityState) {
    case STATE_Appear:
        if (HasStateTimedOut())
            SetState(STATE_Idle);
        break;
    default:
        bResult = TTRUE;
        break;
    }
    return bResult;
}

void ACrustyArmoured::UpdateTurnState(TFLOAT a_fDeltaTime)
{
    if (GetState() == STATE_Idle) {
        switch (m_iTurnFlags) {
        case TURNFLAG_None:
            SetState(STATE_Idle);
            break;
        case TURNFLAG_Left:
            SetState(STATE_Walk);
            break;
        case TURNFLAG_Right:
            SetState(STATE_Walk);
            break;
        }
    }
}

void ACrustyArmoured::FindShell()
{
    APropCrustyShell *pClosest = TNULL;
    TFLOAT fRange = GetData()->m_fShellRange;
    TFLOAT fClosest = fRange * fRange;
    for (TINT i = 0; i < ms_iNumShells; i++) {
        if (ms_ppShells[i]->IsFlagged(AEntityFlags::FLAG_Visible) && ms_ppShells[i]->GetState() == APropCrustyShell::STATE_Idle && !ms_ppShells[i]->IsHit() &&
            !ms_ppShells[i]->IsExploding()) {
            TFLOAT fDistance = TVector4::DistanceSq(GetPosition(), ms_ppShells[i]->GetPosition());
            if (fDistance < fClosest) {
                // DEADLOCAL: 16 bytes of the original's frame, before vDirection,
                // that no instruction touches. The type and name are guesses.
                TVector4 vUnused;
                TFLOAT fHitDistance = fRange;
                TVector4 vDirection;
                vDirection = ms_ppShells[i]->GetPosition() - GetEyePosition();
                vDirection.Normalise();
                ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRaySolidFast(GetEyePosition(), vDirection, fHitDistance, GetCollisionObject(), TNULL, 0, ~0xB0, 39);
                if (!pHit || pHit->m_pOwner == ms_ppShells[i]) {
                    fClosest = fDistance;
                    pClosest = ms_ppShells[i];
                }
            }
        }
    }
    if (pClosest) {
        m_pTargetShell = pClosest;
        pClosest->SetTargeted(TTRUE);
    }
}

TBOOL ACrustyArmoured::UpdatePickUpState()
{
    switch (GetState()) {
    case STATE_PickUpStart:
    case STATE_PickUp:
        if (HasStateTimedOut())
            SetState(m_iEntityState + 1);
        return TFALSE;
    case STATE_PickUpEnd:
    default:
        return HasStateTimedOut();
    }
}

void ACrustyArmoured::ForgetShell()
{
    m_pTargetShell->SetTargeted(TFALSE);
    m_pTargetShell = TNULL;
    m_fShellTimer = GetData()->m_fShellTime;
}

void ACrustyArmoured::FindOtherShell()
{
    ForgetShell();
    FindShell();
}

TVector4 ACrustyArmoured::GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity)
{
    if (m_bHiding)
        return TVector4::VEC_ZERO;
    return AEnemy::GetReactionForce(a_pUnused, a_pEntity);
}

const TCHAR *ACrustyArmoured::GetModelName() { return GetData()->m_szModelName; }

TINT ACrustyArmoured::GetMaxLife() { return GetData()->m_iMaxLife; }

TFLOAT ACrustyArmoured::GetWalkSpeed() { return GetData()->m_fWalkSpeed; }

TFLOAT ACrustyArmoured::GetRunSpeed() { return GetData()->m_fRunSpeed; }

TFLOAT ACrustyArmoured::GetVisualRange() { return GetData()->m_fVisualRange; }

TINT ACrustyArmoured::GetMaxTasks() { return GetData()->m_iMaxTasks; }

TFLOAT ACrustyArmoured::GetWidthScale() { return GetData()->m_fWidthScale; }

TFLOAT ACrustyArmoured::GetRecoilFactor() { return GetData()->m_fRecoilFactor; }

TFLOAT ACrustyArmoured::GetBoomerangSide() { return GetData()->m_fBoomerangSide; }

TFLOAT ACrustyArmoured::GetBoomerangTurnSpeed() { return GetData()->m_fBoomerangTurnSpeed; }

TFLOAT ACrustyArmoured::GetBoomerangSpin() { return GetData()->m_fBoomerangSpin; }

TFLOAT ACrustyArmoured::GetBoomerangMaxSpeed() { return GetData()->m_fBoomerangMaxSpeed; }

TFLOAT ACrustyArmoured::GetBoomerangHeight() { return GetData()->m_fBoomerangHeight; }

TFLOAT ACrustyArmoured::GetBoomerangMinSpeed() { return GetData()->m_fBoomerangMinSpeed; }

TINT ACrustyArmoured::GetShellDamage() { return GetData()->m_iShellDamage; }

TINT ACrustyArmoured::GetShellRecoil() { return GetData()->m_iShellRecoil; }

TFLOAT ACrustyArmoured::GetShellRadius() { return GetData()->m_fShellRadius; }

TFLOAT ACrustyArmoured::GetJumpSpeed()
{
    if (GetBehaviour()->GetCurrentAttackType() == ACrustyArmouredBehaviour::ATTACKTYPE_Charge)
        return GetData()->m_fChargeSpeed;
    return GetData()->m_fJumpSpeed;
}

TFLOAT ACrustyArmoured::GetJumpMin() { return GetData()->m_fJumpMin; }

TFLOAT ACrustyArmoured::GetJumpMax() { return GetData()->m_fJumpMax; }

void ACrustyArmoured::CreateShells(TINT a_iNumCrabs)
{
    if (a_iNumCrabs > 0) {
        ms_iNumShells = a_iNumCrabs + 3;
        ms_ppShells = new APropCrustyShell *[ms_iNumShells];
        for (TINT i = 0; i < ms_iNumShells; i++) {
            ms_ppShells[i] = (APropCrustyShell *)AEntityFactory::ms_pSingleton->CreateEntity("APropCrustyShell");
            ms_ppShells[i]->Initialise(TNULL);
        }
    }
}

void ACrustyArmoured::DestroyShells()
{
    if (ms_ppShells) {
        delete[] ms_ppShells;
        ms_ppShells = TNULL;
    }
    ms_iNumShells = 0;
}

APropCrustyShell *ACrustyArmoured::GetFreeShell()
{
    for (TINT i = 0; i < ms_iNumShells; i++) {
        if (ms_ppShells[i]->GetState() == APropCrustyShell::STATE_Free)
            return ms_ppShells[i];
    }
    return TNULL;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ACrustyArmoured_Stripped()
{
    return -1.0f;
}

inline TINT ACrustyArmoured::GetSquad() { return 11; }

inline TFLOAT ACrustyArmoured::GetJumpExtra() { return 0.0f; }
