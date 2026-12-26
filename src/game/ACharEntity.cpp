// Unit 0x7F0C2A84-0x7F0C4B38: ACharEntity, a character driven by the AI
// (names from OpenToshi).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/ACharEntity.h"
#include "game/AConsoleVar.h"
#include "game/AModelInstance.h"
#include "game/APathfindingComponent.h"
#include "game/ASoundBreakpointComponent.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionModelInstance.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"
#include "game/AGndMotorManager.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"

ACharEntity::EntityData *ACharEntity::ms_pEntityData = TNULL;
TTRB *ACharEntity::ms_pTRB = TNULL;


TDEFINE_CLASS_NORUNTIME(ACharEntity, AVisibleEntity, 0x10000, 1);

// Not read in this game.
static AConsoleVar s_cvCharShowMelee("char_show_melee", false);

ACharEntity::ACharEntity()
    : m_bHuman(TFALSE), m_iHealth(0), m_fTurnSpeed(0.0f), m_iTurnFlags(TURNFLAG_None), m_iRecoil(RECOIL_Unset), m_vRecoilDirection(TVector4::VEC_ZERO),
      m_eCurrentTask(TASK_Invalid), m_pMotor(TNULL), m_pCollision(TNULL), m_pBehaviour(TNULL), m_pSchedule(TNULL),
      m_pPathfinding(TNULL), m_bAttackFailed(TFALSE), m_pHint(TNULL)
{
}

ACharEntity::~ACharEntity()
{
    delete m_pSchedule;
    delete m_pBehaviour;
    delete m_pPathfinding;
    delete m_pCollision;
    delete m_pMotor;
}

void ACharEntity::Create()
{
    const TVector4 &rHalfSize = GetHalfSize();
    AVisibleEntity::Create();
    AddComponents();
    SetCanWalk(TTRUE);
    m_iHealth = GetMaxLife();
    AGndMotorComponent *pMotor = GetMotor();
    pMotor->m_fSpeed = GetRunSpeed();
    m_fEntityRadius = rHalfSize.Magnitude();
    GetCollisionObject()->SetHalfSize(rHalfSize);
    if (IsFlagged(AEntityFlags::FLAG_AlwaysUpdate)) {
        AGndMotorManager *pManager = AGndMotorManager::ms_pSingleton;
        pManager->Add(GetMotor());
    }
}

void ACharEntity::InitialiseStatic()
{
    TString8 strPath("data/entities/GlobalData/ACharEntityData.trb");
    ms_pTRB = new TTRB();
    if (ms_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK) {
        delete ms_pTRB;
        ms_pTRB = TNULL;
        return;
    }
    ms_pEntityData = (EntityData *)ms_pTRB->GetSymbolAddress("Main");
}

void ACharEntity::DeinitialiseStatic()
{
    ms_pEntityData = TNULL;
    delete ms_pTRB;
    ms_pTRB = TNULL;
}

void ACharEntity::AddComponents()
{
    m_pMotor = new AGndMotorComponent(this);
    m_pCollision = new ACollisionObject(this, 1, -1);
    m_pCollision->m_iGroups = CollisionMask_Solid;
    m_pPathfinding = new APathfindingComponent(this, m_pMotor);
    CreateBehaviour();
    CreateSchedule();
    InitialiseComponents();
}

void ACharEntity::InitialiseComponents()
{
    GetMotor()->ResetComponent();
    GetPathfinding()->ResetComponent();
    GetBehaviour()->ResetComponent();
    GetSchedule()->ResetComponent();
    GetMotor()->m_bEnabled = 1;
    GetPathfinding()->m_bEnabled = 1;
    GetBehaviour()->m_bEnabled = 1;
    GetSchedule()->m_bEnabled = 1;
}

void ACharEntity::Tick(TFLOAT a_fDeltaTime)
{
    UpdateComponents(a_fDeltaTime);
    AVisibleEntity::Tick(a_fDeltaTime);
    if (!m_bHuman)
        UpdateStatesForTask(a_fDeltaTime);
    // The footsteps sound like the ground.
    GetModelComponent()->m_pModelInstance->m_pSoundBreakpoints->m_iSurface = m_pMotor->m_pSurface->m_iType;
}

void ACharEntity::UpdateComponents(TFLOAT a_fDeltaTime)
{
    TVector4 vOldPosition = GetPosition();
    AAIHint *pHint = m_pHint;
    m_pHint = TNULL;
    if (m_pMotor->IsEnabled() == TTRUE)
        m_pMotor->Tick(a_fDeltaTime);
    // It still touches the hint if it hasn't moved.
    if (TVector4::DistanceSq(vOldPosition, GetPosition()) < g_fEpsilon && pHint)
        m_pHint = pHint;
    if (m_pPathfinding->IsEnabled() == TTRUE)
        m_pPathfinding->Tick(a_fDeltaTime);
    if (m_pBehaviour && m_pBehaviour->IsEnabled() == TTRUE)
        m_pBehaviour->Tick(a_fDeltaTime);
    if (m_pSchedule && m_pSchedule->IsEnabled() == TTRUE)
        m_pSchedule->Tick(a_fDeltaTime);
}

void ACharEntity::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Hint)
        m_pHint = (AAIHint *)a_pCaller;
    if (!m_bHuman && m_pBehaviour)
        m_pBehaviour->HandleEntityIO(a_pCaller, a_rcPacket);
}

void ACharEntity::InitRecoilState()
{
    ApplyRecoil(m_iRecoil, m_vRecoilDirection);
}

TBOOL ACharEntity::UpdateRecoilState(TFLOAT a_fDeltaTime)
{
    return UpdateKnock(a_fDeltaTime);
}

void ACharEntity::SetRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection)
{
    m_iRecoil = a_iRecoil;
    m_vRecoilDirection = a_rcDirection;
    m_vRecoilDirection.NormaliseXZ();
}

TINT ACharEntity::CheckMeleeCollision(TFLOAT a_fAngle, TINT a_iMessage, TINT a_iAttackType, TFLOAT a_fMinDot,
                                      TFLOAT a_fRadius, TFLOAT a_fHeight, TFLOAT a_fForward, TINT a_iDamage,
                                      TINT a_iRecoil)
{
    TVector4 vCentre = GetPosition() + m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * a_fForward;
    TINT iNumHits = 0;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vCentre, a_fRadius, &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    TVector4 vFacing = m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vFacing.RotateY(a_fAngle);
    // y points down.
    TFLOAT fBottom = vCentre.y;
    TFLOAT fTop = vCentre.y - a_fHeight;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (this == pEntity || !pEntity->GetCollisionObject())
            continue;
        if (!pEntity->GetCollisionObject()->IsInGroup(GetCollisionObject()->m_iGroups) || !CanHit(pEntity))
            continue;
        TINT iNumParts;
        if (pEntity->GetCollisionObject()->m_pModelInstance)
            iNumParts = pEntity->GetCollisionObject()->m_pModelInstance->m_pMeshes->Size();
        else
            iNumParts = 1;
        for (TINT j = 0; j < iNumParts; j++) {
            TVector4 vPosition;
            TVector4 vHalfSize;
            if (pEntity->GetCollisionObject()->m_pModelInstance) {
                ACollisionModelInstance *pMeshes = pEntity->GetCollisionObject()->m_pModelInstance;
                vHalfSize = pMeshes->m_pMeshes->GetMeshes()[j]->GetWorldHalfSize(pMeshes);
                vPosition = pMeshes->m_pMeshes->GetMeshes()[j]->GetWorldCenter(pMeshes);
                vPosition.y += vHalfSize.y;
            } else {
                vPosition = pEntity->GetPosition();
                vHalfSize = pEntity->GetHalfSize();
            }
            TVector4 vDirection = vPosition - vCentre;
            TFLOAT fDistance = vDirection.MagnitudeXZ();
            vDirection.NormaliseXZ();
            TVector4 vCorner = vHalfSize;
            vCorner.NormaliseXZ();
            TVector4 vAbs = vDirection;
            vAbs.Abs4();
            fDistance -= vHalfSize.MagnitudeXZ() * (vAbs.x * vCorner.x + vAbs.z * vCorner.z);
            if (fDistance <= a_fRadius && fBottom >= vPosition.y - vHalfSize.y - vHalfSize.y && fTop <= vPosition.y &&
                vFacing.x * vDirection.x + vFacing.z * vDirection.z >= a_fMinDot) {
                iNumHits++;
                AAttackMessage oHit(a_iAttackType, vCentre + vDirection * fDistance - TVector4(0.0f, a_fHeight * 0.5f, 0.0f, 1.0f),
                                  a_iDamage, a_iRecoil, vDirection, 0);
                AdjustAttackMessage(pEntity, &oHit);
                AEntityIOPacket oPacket(a_iMessage, &oHit);
                pEntity->HandleEntityIO(this, oPacket);
                break;
            }
        }
    }
    return iNumHits;
}

void ACharEntity::StartStatesForTask(TINT a_eTask)
{
    m_eCurrentTask = a_eTask;
    switch (a_eTask) {
    case BASETASK_RecoilWait:
    case BASETASK_FaceEnemy:
    case BASETASK_AttackWait:
    case BASETASK_Idle:
    case BASETASK_WaitForGround:
        InitIdleState();
        break;
    case BASETASK_Fidget:
        InitFidgetState();
        break;
    case BASETASK_GotoLeader:
    case BASETASK_Flee:
    case BASETASK_MoveToGoal:
    case BASETASK_GotoGoal:
    case BASETASK_GotoAttack:
        InitMoveState();
        break;
    case BASETASK_Block:
        InitBlockState();
        break;
    case BASETASK_Attack:
        InitAttackState();
        break;
    case BASETASK_Recoil:
        InitRecoilState();
        break;
    case BASETASK_Death:
        InitDeathState();
        break;
    }
}

void ACharEntity::UpdateStatesForTask(TFLOAT a_fDeltaTime)
{
    if (UpdateCurrentStateTask(a_fDeltaTime) == TTRUE && m_eCurrentTask != TASK_Invalid)
        m_eCurrentTask = TASK_Invalid;
}

TBOOL ACharEntity::UpdateCurrentStateTask(TFLOAT a_fDeltaTime)
{
    switch (m_eCurrentTask) {
    case BASETASK_RecoilWait:
    case BASETASK_FaceEnemy:
    case BASETASK_AttackWait:
    case BASETASK_Idle:
    case BASETASK_WaitForGround:
        return UpdateIdleState(a_fDeltaTime);
    case BASETASK_Fidget:
        return UpdateFidgetState(a_fDeltaTime);
    case BASETASK_Death:
        return UpdateDeathState(a_fDeltaTime);
    case BASETASK_Recoil:
        return UpdateRecoilState(a_fDeltaTime);
    case BASETASK_GotoLeader:
    case BASETASK_Flee:
    case BASETASK_MoveToGoal:
    case BASETASK_GotoGoal:
    case BASETASK_GotoAttack:
        return UpdateMoveState(a_fDeltaTime);
    case BASETASK_Block:
        return UpdateBlockState(a_fDeltaTime);
    case BASETASK_Attack:
        return UpdateAttackState(a_fDeltaTime);
    case TASK_Invalid:
        return TTRUE;
    }
    return TTRUE;
}

void ACharEntity::StartInvalidTask()
{
    m_eCurrentTask = TASK_Invalid;
    InitIdleState();
    GetPoseController()->Tick(0.0f);
}

void ACharEntity::HandleTaskFailed(TINT a_eTask)
{
    InitIdleState();
    m_eCurrentTask = TASK_Invalid;
}

void ACharEntity::HandleTaskFinished(TINT a_eTask, TBOOL a_bScheduleDone)
{
    if (!GetSchedule()->m_bScheduleActive) {
        InitIdleState();
        m_eCurrentTask = TASK_Invalid;
    }
}

void ACharEntity::UpdateFacing(TFLOAT a_fDeltaTime)
{
    TVector4 vFacing = GetDesiredFacing();
    const TurnSettings *pSettings = GetTurnSettings();
    TurnToFace(a_fDeltaTime, vFacing, *pSettings);
}

TVector4 ACharEntity::GetDesiredFacing()
{
    return m_pMotor->m_vFacing;
}

const ACharEntity::TurnSettings *ACharEntity::GetTurnSettings()
{
    static TurnSettings s_oDefault = { 0.05f, g_fPi * 2.0f, 0.1f, 18.0f, 18.0f };
    return &s_oDefault;
}

void ACharEntity::TurnToFace(TFLOAT a_fDeltaTime, const TVector4 &a_rcTarget, const TurnSettings &a_rcSettings)
{
    TMatrix44 oMatrix = GetTransform();
    TVector4 vFacing = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    TFLOAT fAngle = TMath::AngleBetweenXZ(vFacing, a_rcTarget);
    // Faster and faster while it is far from the target, slower close to it.
    if (TMath::Abs(fAngle) > 0.08f && m_fTurnSpeed < a_rcSettings.m_fMaxTurnSpeed)
        m_fTurnSpeed += a_rcSettings.m_fAcceleration * a_fDeltaTime;
    else if (TMath::Abs(fAngle) <= 0.3f && m_fTurnSpeed > a_rcSettings.m_fMinTurnSpeed)
        m_fTurnSpeed -= a_rcSettings.m_fDeceleration * a_fDeltaTime;
    if (m_fTurnSpeed < a_rcSettings.m_fMinTurnSpeed)
        m_fTurnSpeed = a_rcSettings.m_fMinTurnSpeed;
    if (m_fTurnSpeed > a_rcSettings.m_fMaxTurnSpeed)
        m_fTurnSpeed = a_rcSettings.m_fMaxTurnSpeed;
    if (fAngle > a_rcSettings.m_fMinAngle) {
        m_iTurnFlags = TURNFLAG_Right;
        TFLOAT fStep = g_fPi * m_fTurnSpeed * a_fDeltaTime;
        if (fStep > fAngle)
            fStep = fAngle;
        oMatrix.RotateY(fStep);
        SetMatrix(oMatrix);
    } else if (fAngle < -a_rcSettings.m_fMinAngle) {
        m_iTurnFlags = TURNFLAG_Left;
        TFLOAT fStep = -g_fPi * m_fTurnSpeed * a_fDeltaTime;
        if (fStep < fAngle)
            fStep = fAngle;
        oMatrix.RotateY(fStep);
        SetMatrix(oMatrix);
    } else {
        m_iTurnFlags = TURNFLAG_None;
        m_fTurnSpeed = 0.0f;
    }
}

TVector4 ACharEntity::GetEyePosition()
{
    const TVector4 &rPosition = GetPosition();
    return TVector4(rPosition.x, rPosition.y - GetCollisionObject()->GetHalfSize().y * 2.0f, rPosition.z, 1.0f);
}

void ACharEntity::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    TVector4 vCentre = a_rcPosition;
    vCentre.y -= m_oVec50.y;
    m_pCollision->SetCenter(vCentre);
}

void ACharEntity::ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection)
{
    TFLOAT fForce = 0.0f;
    TFLOAT fDrag = 0.0f;
    TFLOAT fLift = 0.0f;
    TFLOAT fTime = 0.0f;
    TVector4 vFacing = a_rcDirection;
    vFacing.Negate3();
    GetMotor()->SetFacing(vFacing);
    switch (a_iRecoil) {
    case RECOIL_None:
        break;
    case RECOIL_1:
        fForce = ms_pEntityData->m_fForce1;
        fDrag = ms_pEntityData->m_fDrag1;
        fTime = ms_pEntityData->m_fTime1;
        break;
    case RECOIL_2:
        fForce = ms_pEntityData->m_aRecoils[0].m_fForce;
        fDrag = ms_pEntityData->m_aRecoils[0].m_fDrag;
        fLift = ms_pEntityData->m_aRecoils[0].m_fLift;
        fTime = ms_pEntityData->m_aRecoils[0].m_fTime;
        break;
    case RECOIL_3:
        fForce = ms_pEntityData->m_aRecoils[1].m_fForce;
        fDrag = ms_pEntityData->m_aRecoils[1].m_fDrag;
        fLift = ms_pEntityData->m_aRecoils[1].m_fLift;
        fTime = ms_pEntityData->m_aRecoils[1].m_fTime;
        break;
    case RECOIL_KnockUp:
        fForce = ms_pEntityData->m_aRecoils[2].m_fForce;
        fDrag = ms_pEntityData->m_aRecoils[2].m_fDrag;
        fLift = ms_pEntityData->m_aRecoils[2].m_fLift;
        fTime = ms_pEntityData->m_aRecoils[2].m_fTime;
        break;
    case RECOIL_BlownUp:
        fForce = ms_pEntityData->m_aRecoils[3].m_fForce;
        fDrag = ms_pEntityData->m_aRecoils[3].m_fDrag;
        fLift = ms_pEntityData->m_aRecoils[3].m_fLift;
        fTime = ms_pEntityData->m_aRecoils[3].m_fTime;
        break;
    }
    TVector4 vForce = a_rcDirection;
    vForce *= fForce * GetRecoilFactor();
    vForce.y = -fLift * GetRecoilFactor();
    if (vForce.MagnitudeSq() > 0.0f)
        GetMotor()->Launch(vForce, fTime, fDrag, TFALSE);
    OnRecoil(a_iRecoil);
}

TVector4 ACharEntity::GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity)
{
    TVector4 vDirection = a_pEntity->GetPosition() - GetPosition();
    vDirection.NormaliseXZ();
    return vDirection * 4.5f;
}

TBOOL ACharEntity::CanOccupyPosition(const TVector4 &a_rcPosition)
{
    TVector4 vCentre = a_rcPosition;
    vCentre.y -= GetCollisionObject()->GetHalfSize().y;
    return ACollisionManager2::GetSingleton()->CollideAABB(vCentre, GetCollisionObject()->GetHalfSize(), GetCollisionObject(), TNULL, 2,
                                                      GetCollisionMask(), 0x27) == TNULL;
}

TBOOL ACharEntity::HasStateFinished()
{
    if (GetStateComponent()->GetStateLength(m_iEntityState) > 0.0f)
        return HasStateTimedOut();
    else
        return HasPoseFinished();
}

void ACharEntity::OnLODChanging(TINT a_iLOD)
{
    if (!IsFlagged(AEntityFlags::FLAG_AlwaysUpdate)) {
        if (a_iLOD == AEntityFlags::LOD_High) {
            AGndMotorManager *pManager = AGndMotorManager::ms_pSingleton;
            pManager->Add(GetMotor());
        } else if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
            AGndMotorManager *pManager = AGndMotorManager::ms_pSingleton;
            pManager->Remove(GetMotor());
        }
    }
    AVisibleEntity::OnLODChanging(a_iLOD);
}

AGndMotorComponent *ACharEntity::GetMotor()
{
    return m_pPathfinding->GetMotor();
}

void ACharEntity::SetCanWalk(TBOOL a_bCanWalk)
{
    APathfindingComponent *pPathfinding = m_pPathfinding;
    if (a_bCanWalk)
        pPathfinding->m_uiFlags |= APathfindingComponent::FLAG_Walk;
    else
        pPathfinding->m_uiFlags &= ~APathfindingComponent::FLAG_Walk;
}

void ACharEntity::SetCanJump(TBOOL a_bCanJump)
{
    APathfindingComponent *pPathfinding = m_pPathfinding;
    if (a_bCanJump)
        pPathfinding->m_uiFlags |= APathfindingComponent::FLAG_Jump;
    else
        pPathfinding->m_uiFlags &= ~APathfindingComponent::FLAG_Jump;
}

void ACharEntity::SetCanDoubleJump(TBOOL a_bCanDoubleJump)
{
    APathfindingComponent *pPathfinding = m_pPathfinding;
    if (a_bCanDoubleJump)
        pPathfinding->m_uiFlags |= APathfindingComponent::FLAG_DoubleJump;
    else
        pPathfinding->m_uiFlags &= ~APathfindingComponent::FLAG_DoubleJump;
}

void ACharEntity::SetClimbing(TBOOL a_bOn)
{
    APathfindingComponent *pPathfinding = m_pPathfinding;
    if (a_bOn)
        pPathfinding->m_uiFlags |= APathfindingComponent::FLAG_Climb;
    else
        pPathfinding->m_uiFlags &= ~APathfindingComponent::FLAG_Climb;
}

void ACharEntity::SetUseNetwork(TBOOL a_bUseNetwork)
{
    APathfindingComponent *pPathfinding = m_pPathfinding;
    if (a_bUseNetwork)
        pPathfinding->m_uiFlags |= APathfindingComponent::FLAG_Network;
    else
        pPathfinding->m_uiFlags &= ~APathfindingComponent::FLAG_Network;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
