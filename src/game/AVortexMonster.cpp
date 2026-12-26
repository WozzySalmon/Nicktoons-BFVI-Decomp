// Unit 0x7F0EE7E8-0x7F0F23F4: AVortexMonster, a boss.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "string.h"
#include "game/AAttackMessage.h"
#include "game/ACamera.h"
#include "game/AEnemyManager.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AEntityParams.h"
#include "game/AModel.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileVortexOozeBall.h"
#include "game/APropCatapult.h"
#include "game/ARandom.h"
#include "game/AVortexLookAt.h"
#include "game/AVortexMonster.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFactory.h"
#include "game/AEntityFlags.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/AEntityHash.h"
#include "game/AWaypointData.h"
#include "game/APlayerManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ACollisionMasks.h"


template <> void T2DynamicStack<TString8>::PopBack();
template <> void T2DynamicStack<TString8>::Clear();
template <> TINT T2DynamicStack<TString8>::Size() const;
template <> TString8 &T2DynamicStack<TString8>::At(TINT a_iIndex);
template <> TString8 &T2DynamicStack<TString8>::Back();
template <> void T2DynamicStack<TString8>::PushBack(const TString8 &a_rcItem);

static const TCHAR *s_szVortexMonsterModel = "vortexmonster.trb";

// In this file only: it needs the string above.
inline const TCHAR *AVortexMonster::GetModelName() { return s_szVortexMonsterModel; }

inline AVortexMonsterData *AVortexMonster::GetData() const { return (AVortexMonsterData *)GetTypeData(); }

inline TINT AVortexMonster::GetNextPoint()
{
    if (GetPoint(m_iPoint + 1) != -1)
        return m_iPoint + 1;
    return 0;
}

TDEFINE_CLASS(AVortexMonster, AVisibleEntity, 0x10000, 16);

AVortexMonster::AVortexMonster()
    : m_pCollision(TNULL), m_pPath(TNULL), m_iPhase(PHASE_Throw), m_iFloor(0), m_fSpeed(0.0f), m_fSubmergeTime(0.0f), m_fFistTime(0.0f),
      m_iLastState(0), m_iPoint(0), m_iThrowNode(-1), m_iVomitNode(-1), m_iLeftHandNode(-1), m_iRightHandNode(-1), m_iTrailNode(-1),
      m_iPath(-1), m_bVomitNext(TTRUE), m_bActive(TFALSE), m_iNumThrown(0), m_fNoFlinchTime(0.0f)
{
    for (TINT i = 0; i < NUM_FLOORS; i++) {
        for (TINT j = 0; j < NUM_PHASES; j++) {
            for (TINT k = 0; k < NUM_HEALTH_STAGES; k++) {
                for (TINT l = 0; l < MAX_POINTS; l++)
                    m_aiPoints[i][j][k][l] = -1;
            }
        }
    }
    SetState(STATE_StartThrow);
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
    m_afUnusedDD4[0] = 2.0f;
    m_afUnusedDD4[1] = 4.0f;
    m_afUnusedDD4[2] = 6.0f;
    for (TINT n = 0; n < MAX_BALLS; n++) {
        m_aBalls[n].m_iUnused0 = -1;
        m_aBalls[n].m_iUnused4 = -1;
    }
}

AVortexMonster::~AVortexMonster()
{
    if (m_pCollision) {
        delete m_pCollision->m_pModelInstance;
        delete m_pCollision;
    }
    m_oHealthBar.RemoveSelf();
}

void AVortexMonster::Create()
{
    AVisibleEntity::Create();
    m_pCollision = new ACollisionObject(this, 1, -1);
    ACollisionModelSet *pMeshes = GetModelComponent()->m_pModelInstance->m_pModel->m_pCollision;
    if (pMeshes) {
        ACollisionModelInstance *pMesh = new ACollisionModelInstance();
        pMesh->Create(pMeshes, GetModelComponent()->m_pModelInstance->m_pSceneObject);
        GetCollisionObject()->m_pModelInstance = pMesh;
    }
    m_oHealthBar.Init();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oHealthBar);
    m_oHealthBar.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_oHealthBar.SetTransform(0.0f, 20.0f, 0.0f);
    m_oHealthBar.Hide();
}

void AVortexMonster::ProcessParams(AEntityParams *a_pParams)
{
    AVisibleEntity::ProcessParams(a_pParams);
    ATriggerUtil::ProcessParams(a_pParams);
    TINT iFloor = 0;
    a_pParams->GetValue(&iFloor, "FloorStage");
    m_iFloor = --iFloor;
    AModelInstance *pInstance = GetModelComponent()->m_pModelInstance;
    m_iThrowNode = pInstance->GetNode("locator_throw");
    m_iVomitNode = pInstance->GetNode("locator_sandblast");
    m_iLeftHandNode = pInstance->GetNode("ch_locator_lh");
    m_iRightHandNode = pInstance->GetNode("ch_locator_rh");
    m_iTrailNode = pInstance->GetNode("ch_trail");
    if (a_pParams->m_iPairCount > 0) {
        m_iPath = a_pParams->m_pPairs->m_iPath;
        m_pPath = &g_pWaypointData->GetPath(m_iPath);
    }

    // The points of the path, for each phase and health stage.
    TString8 sPoints00;
    TString8 sPoints01;
    TString8 sPoints02;
    TString8 sPoints10;
    TString8 sPoints11;
    TString8 sPoints12;
    TString8 sPoints20;
    if (m_iFloor == 0) {
        sPoints00 = GetData()->m_aszFloor1[0];
        sPoints01 = GetData()->m_aszFloor1[1];
        sPoints02 = GetData()->m_aszFloor1[2];
        sPoints10 = GetData()->m_aszFloor1[3];
        sPoints11 = GetData()->m_aszFloor1[4];
        sPoints12 = GetData()->m_aszFloor1[5];
    } else if (m_iFloor == 1) {
        sPoints00 = GetData()->m_aszFloor2[0];
        sPoints01 = GetData()->m_aszFloor2[1];
        sPoints02 = GetData()->m_aszFloor2[2];
        sPoints10 = GetData()->m_aszFloor2[3];
        sPoints11 = GetData()->m_aszFloor2[4];
        sPoints12 = GetData()->m_aszFloor2[5];
        sPoints20 = GetData()->m_aszFloor2[6];
    } else {
        sPoints00 = GetData()->m_aszFloor3[0];
        sPoints01 = GetData()->m_aszFloor3[1];
        sPoints02 = GetData()->m_aszFloor3[2];
        sPoints10 = GetData()->m_aszFloor3Phase2[0];
        sPoints11 = GetData()->m_aszFloor3Phase2[1];
        sPoints12 = GetData()->m_aszFloor3Phase2[2];
        sPoints20 = GetData()->m_aszFloor3[3];
    }

    StringStack oStrings(&g_oGlobalAllocator, 0x40);
    SplitString(sPoints00, oStrings);
    for (TINT i = 0; i < MAX_POINTS && i < oStrings.Size(); i++)
        m_aiPoints[m_iFloor][0][0][i] = oStrings.At(i).ToInt();
    oStrings.Clear();
    SplitString(sPoints01, oStrings);
    for (TINT i = 0; i < MAX_POINTS && i < oStrings.Size(); i++)
        m_aiPoints[m_iFloor][0][1][i] = oStrings.At(i).ToInt();
    oStrings.Clear();
    SplitString(sPoints02, oStrings);
    for (TINT i = 0; i < MAX_POINTS && i < oStrings.Size(); i++)
        m_aiPoints[m_iFloor][0][2][i] = oStrings.At(i).ToInt();
    oStrings.Clear();
    SplitString(sPoints10, oStrings);
    for (TINT i = 0; i < MAX_POINTS && i < oStrings.Size(); i++)
        m_aiPoints[m_iFloor][1][0][i] = oStrings.At(i).ToInt();
    oStrings.Clear();
    SplitString(sPoints11, oStrings);
    for (TINT i = 0; i < MAX_POINTS && i < oStrings.Size(); i++)
        m_aiPoints[m_iFloor][1][1][i] = oStrings.At(i).ToInt();
    oStrings.Clear();
    SplitString(sPoints12, oStrings);
    for (TINT i = 0; i < MAX_POINTS && i < oStrings.Size(); i++)
        m_aiPoints[m_iFloor][1][2][i] = oStrings.At(i).ToInt();
    oStrings.Clear();
    SplitString(sPoints20, oStrings);
    for (TINT i = 0; i < MAX_POINTS && i < oStrings.Size(); i++)
        m_aiPoints[m_iFloor][2][0][i] = oStrings.At(i).ToInt();
    m_iPoint = 0;
    m_iMaxHealth = GetData()->m_iMaxHealth;
    if (m_iFloor == 2)
        m_oHealthBar.m_iMax = m_iMaxHealth;
    m_iHealth = m_iMaxHealth;
}

void AVortexMonster::PostCreate()
{
    ATriggerUtil::PostCreate();
    m_oVomitFX.Initialize("Chr_VMonster_OozeVomit");
    m_oTailFX.Initialize("Chr_VortexMonster_Tail");
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iTrailNode, &oMatrix);
    m_oTailFX.TriggerEffect(oMatrix);
    SetBBox(*GetData()->m_pHalfSize);
    TINT iStage = GetHealthStage();
    SetPosition(m_pPath->GetPoint(m_aiPoints[m_iFloor][m_iPhase][iStage][m_iPoint]).m_pNode->m_vPosition);
    AEntityFactory::ms_pSingleton->AddEnemyCount(6, 2, TFALSE);
    AProjectileManager::GetSingleton()->InitPool(PROJECTILETYPE_VortexOozeBall, 4);
    FindLookAts(m_iPath);
    m_fEntityRadius = 20.0f;
    SetState(STATE_Move);
}

void AVortexMonster::FindLookAts(TINT a_iPath)
{
    for (TINT i = 0; i < MAX_LOOKATS; i++)
        m_avLookAts[i] = TVector4::VEC_ZERO;
    T2DList<ABaseEntity> &rEntities = AEntityFactory::ms_pSingleton->m_oEntities;
    for (T2DList<ABaseEntity>::Iterator it = rEntities.Begin(); it != rEntities.End(); ++it) {
        if (it->IsA(&AVortexLookAt::ms_oClass)) {
            AVortexLookAt *pLookAt = (AVortexLookAt *)(ABaseEntity *)it;
            if (pLookAt->m_iPath == m_iPath)
                m_avLookAts[pLookAt->m_iPoint] = pLookAt->GetPosition();
        }
    }
}

TVector4 AVortexMonster::GetPointPosition(TINT a_iPoint)
{
    TINT iStage = m_iPhase == PHASE_Fist ? 0 : GetHealthStage();
    return m_pPath->GetPoint(m_aiPoints[m_iFloor][m_iPhase][iStage][a_iPoint]).m_pNode->m_vPosition;
}

TINT AVortexMonster::GetPoint(TINT a_iPoint)
{
    TINT iStage = m_iPhase == PHASE_Fist ? 0 : GetHealthStage();
    return m_aiPoints[m_iFloor][m_iPhase][iStage][a_iPoint];
}

void AVortexMonster::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PropAttack) {
        if (GetState() == STATE_Vomit || GetState() == STATE_Flinch)
            return;
        const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
        m_iHealth -= pMessage->m_iDamage;
        if (m_iHealth < 0)
            m_iHealth = 0;
        if (m_iFloor == 2)
            m_oHealthBar.SetValue(m_iHealth);
        m_iLastState = GetState();
        if (m_fNoFlinchTime <= 0.0f && GetState() != STATE_Submerge && GetState() != STATE_Emerge && GetState() != STATE_StartVomit &&
            GetState() != STATE_Vomit && GetState() != STATE_EndVomit) {
            m_fNoFlinchTime = 3.0f;
            SetState(STATE_Flinch);
            ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.2f, 1.0f);
        } else {
            ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.05f, 0.5f);
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        if (!m_bActive) {
            m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
            m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Asleep;
            // By reference: the manager's pointer is then read after the store.
            TBOOL &rActive = m_bActive;
            rActive = TTRUE;
            AEnemyManager::ms_pSingleton->ReleaseActiveEnemies(6);
            AEnemyManager::ms_pSingleton->ReleaseActiveEnemies(7);
        }
    }
}

void AVortexMonster::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_bActive)
        return;
    if (m_fNoFlinchTime > 0.0f)
        m_fNoFlinchTime -= a_fDeltaTime;
    AVisibleEntity::Tick(a_fDeltaTime);
    UpdateDeath();
    switch (GetState()) {
        case STATE_StartThrow:
            if (IsStateDone()) {
                ThrowBalls();
                SetState(STATE_EndThrow);
            }
            break;
        case STATE_Flinch:
            if (HasPoseFinished())
                SetState(m_iLastState);
            break;
        case STATE_Submerge:
            if (HasPoseFinished())
                SetState(STATE_Submerged);
            break;
        case STATE_EndVomit:
            if (HasPoseFinished())
                SetState(STATE_Submerge);
            break;
    }
    switch (m_iPhase) {
        case PHASE_Throw:
            UpdateThrowPhase(a_fDeltaTime);
            break;
        case PHASE_Vomit:
            UpdateVomitPhase(a_fDeltaTime);
            break;
        case PHASE_Fist:
            UpdateFistPhase(a_fDeltaTime);
            break;
    }
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iTrailNode, &oMatrix);
    m_oTailFX.SetTransform(oMatrix);
    m_oVomitFX.Update(a_fDeltaTime);
    m_oTailFX.Update(a_fDeltaTime);
    Unk7F0F2098();
    Unk7F0F1318();
}

void AVortexMonster::UpdateDeath()
{
    if (GetState() == STATE_Leave1 || GetState() == STATE_Leave2 || GetState() == STATE_Death) {
        if (HasPoseFinished()) {
            m_oTailFX.StopInstant();
            SetVisible(TFALSE);
            SetHash(0);
            TriggerAllTargets(this);
            m_oHealthBar.Hide();
            m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
            m_pFlags->m_uFlags |= AEntityFlags::FLAG_Asleep;
        }
    } else if (m_iFloor == 2 && m_iHealth <= 0) {
        SetState(STATE_Death);
    }
}

TBOOL AVortexMonster::IsMoving()
{
    TBOOL bMoving = TFALSE;
    if (GetState() == STATE_Move || GetState() == STATE_MoveRight || GetState() == STATE_MoveLeft)
        bMoving = TTRUE;
    return bMoving;
}

TBOOL AVortexMonster::IsStateDone()
{
    if (GetStateComponent()->GetStateLength(GetState()) > 0.0f)
        return HasStateTimedOut();
    return HasPoseFinished();
}

void AVortexMonster::UpdateThrowPhase(TFLOAT a_fDeltaTime)
{
    if (IsMoving())
        UpdateMovement(a_fDeltaTime, TFALSE);
    switch (GetState()) {
        case STATE_EndThrow:
            if (IsStateDone())
                StartMoving();
            break;
        case STATE_Emerge:
            if (IsStateDone())
                SetState(STATE_StartThrow);
            break;
        case STATE_Submerged:
            m_fSubmergeTime -= a_fDeltaTime;
            if (m_fSubmergeTime < 0.0f) {
                TINT iNext = GetNextPoint();
                SetPosition(GetPointPosition(iNext));
                m_iPoint = iNext;
                SetVisible(TTRUE);
                SetHash(1);
                SetState(STATE_Emerge);
            }
            break;
    }
}

void AVortexMonster::UpdateLookAt()
{
    TINT iNext = GetNextPoint();
    TVector4 vNext = GetPointPosition(iNext);
    if (m_avLookAts[GetPoint(m_iPoint)].IsEqual(TVector4::VEC_ZERO) || m_avLookAts[GetPoint(iNext)].IsEqual(TVector4::VEC_ZERO))
        return;
    TFLOAT fT = 1.0f - TVector4::DistanceSq(GetPosition(), vNext) / TVector4::DistanceSq(GetPointPosition(m_iPoint), vNext);
    TVector4 vLookAt = TMath::LERPVector4Clip(m_avLookAts[GetPoint(m_iPoint)], m_avLookAts[GetPoint(iNext)], fT);
    TVector4 vDirection = vLookAt - GetPosition();
    vDirection.Normalise();
    TMatrix44 oMatrix = GetTransform();
    oMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    SetMatrix(oMatrix);
}

void AVortexMonster::UpdateVomitPhase(TFLOAT a_fDeltaTime)
{
    if (IsMoving())
        UpdateMovement(a_fDeltaTime, TFALSE);
    switch (GetState()) {
        case STATE_EndThrow:
            if (IsStateDone())
                SetState(STATE_Submerge);
            break;
        case STATE_Submerged:
            m_fSubmergeTime -= a_fDeltaTime;
            if (m_fSubmergeTime < 0.0f) {
                TINT iNext = GetNextPoint();
                SetPosition(GetPointPosition(iNext));
                m_iPoint = iNext;
                SetVisible(TTRUE);
                SetHash(1);
                SetState(STATE_Emerge);
            }
            break;
        case STATE_Emerge:
            if (HasPoseFinished())
                OnPointReached();
            break;
        case STATE_StartVomit:
            if (HasPoseFinished())
                SetState(STATE_Vomit);
            break;
        case STATE_Vomit: {
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iVomitNode, &oMatrix);
            m_oVomitFX.SetTransform(oMatrix);
            HitVomit();
            UpdateMovement(a_fDeltaTime, TTRUE);
            break;
        }
    }
}

void AVortexMonster::UpdateFistPhase(TFLOAT a_fDeltaTime)
{
    m_fFistTime -= a_fDeltaTime;
    switch (GetState()) {
        case STATE_EndThrow:
            if (IsStateDone())
                SetState(STATE_Submerge);
            break;
        case STATE_Submerged:
            m_fSubmergeTime -= a_fDeltaTime;
            if (m_fSubmergeTime < 0.0f) {
                if (m_fFistTime < 0.0f) {
                    m_iPhase = PHASE_Throw;
                    m_iPoint = 0;
                    SetPosition(GetPointPosition(0));
                } else {
                    m_iPoint = MoveToPlayer();
                }
                SetVisible(TTRUE);
                SetHash(1);
                SetState(STATE_Emerge);
            }
            break;
        case STATE_Emerge:
            if (HasPoseFinished())
                SetState(STATE_StartFist);
            break;
        case STATE_StartFist:
            if (HasStateTimedOut())
                SetState(STATE_Fist);
            break;
        case STATE_Fist:
            if (HasStateTimedOut())
                SetState(STATE_Submerge);
            break;
    }
}

TINT AVortexMonster::MoveToPlayer()
{
    TVector4 vPlayer;
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1) {
        TINT iOther = ARandom::GetSingleton()->m_oRandom.GetInt(2);
        vPlayer = APlayerManager::ms_pSingleton->GetPlayer(iOther)->m_pPlayer->GetPosition();
    } else {
        vPlayer = APlayerManager::ms_pSingleton->GetPlayer(0)->m_pPlayer->GetPosition();
    }
    TVector4 vPoint = m_pPath->GetPoint(m_aiPoints[m_iFloor][m_iPhase][0][0]).m_pNode->m_vPosition;
    TINT iClosest = 0;
    TFLOAT fClosest = TVector4::DistanceSq(vPlayer, vPoint);
    for (TINT i = 1; i < MAX_POINTS && GetPoint(i) != -1; i++) {
        vPoint = m_pPath->GetPoint(m_aiPoints[m_iFloor][m_iPhase][0][i]).m_pNode->m_vPosition;
        if (TVector4::DistanceSq(vPlayer, vPoint) < fClosest) {
            fClosest = TVector4::DistanceSq(vPlayer, vPoint);
            iClosest = i;
        }
    }
    SetPosition(m_pPath->GetPoint(m_aiPoints[m_iFloor][m_iPhase][0][iClosest]).m_pNode->m_vPosition);
    return iClosest;
}

void AVortexMonster::OnPointReached()
{
    switch (m_iPhase) {
        case PHASE_Throw:
            if (m_iFloor == 0) {
                if (m_iNumThrown < 10) {
                    if (AEnemyManager::ms_pSingleton->GetNumActive(7) <= 3)
                        SetState(STATE_StartThrow);
                } else if (AEnemyManager::ms_pSingleton->GetNumActive(7) == 0) {
                    SetState(STATE_Leave1);
                }
            } else if (m_iFloor == 1) {
                if (m_iNumThrown >= 3) {
                    if (AEnemyManager::ms_pSingleton->GetNumActive(6) == 0)
                        SetState(STATE_Leave2);
                } else if (AEnemyManager::ms_pSingleton->GetNumActive(6) == 0) {
                    SetState(STATE_StartThrow);
                }
            } else {
                SetState(STATE_StartThrow);
            }
            break;
        case PHASE_Vomit:
            if (m_bVomitNext) {
                m_bVomitNext = TFALSE;
                SetState(STATE_StartVomit);
            } else {
                m_bVomitNext = TTRUE;
                SetState(STATE_EndVomit);
            }
            break;
    }
    if (IsMoving())
        StartMoving();
}

void AVortexMonster::OnPathEnd()
{
    m_iPoint = -1;
    switch (m_iPhase) {
        case PHASE_Throw:
            if (m_iFloor == 0) {
                if (m_iNumThrown < 10) {
                    if (AEnemyManager::ms_pSingleton->GetNumActive(7) <= 3)
                        SetState(STATE_StartThrow);
                } else if (AEnemyManager::ms_pSingleton->GetNumActive(7) == 0) {
                    SetState(STATE_Leave1);
                }
                m_iPoint = 0;
            } else if (m_iFloor == 1) {
                if (m_iNumThrown < 3) {
                    if (AEnemyManager::ms_pSingleton->GetNumActive(6) == 0)
                        SetState(STATE_StartThrow);
                } else if (AEnemyManager::ms_pSingleton->GetNumActive(6) == 0) {
                    SetState(STATE_Leave2);
                }
                m_iPoint = 0;
            } else {
                m_iPhase = PHASE_Vomit;
                SetState(STATE_Submerge);
            }
            break;
        case PHASE_Vomit:
            if (GetState() == STATE_Vomit)
                SetState(STATE_EndVomit);
            if (m_iFloor == 2) {
                m_iPhase = PHASE_Fist;
                m_fFistTime = GetData()->m_fFistTime;
            }
            break;
    }
}

// The cross product seen from above.
static inline TFLOAT CrossXZ(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    return a_rcVec1.x * a_rcVec2.z - a_rcVec1.z * a_rcVec2.x;
}

void AVortexMonster::StartMoving()
{
    TVector4 vDirection = GetPointPosition(GetNextPoint());
    vDirection -= GetPosition();
    vDirection.NormaliseXZ();
    TFLOAT fSide = CrossXZ(vDirection, m_oMatrix.AsBasisVector4(BASISVECTOR_FORWARD));
    if (fSide < 0.0f)
        SetState(STATE_MoveLeft);
    else if (fSide > 0.0f)
        SetState(STATE_MoveRight);
    else
        SetState(STATE_Move);
}

void AVortexMonster::OnEnterState(TINT a_iState)
{
    switch (GetState()) {
        case STATE_Submerged:
            SetHash(0);
            SetVisible(TFALSE);
            m_fSubmergeTime = GetData()->m_fSubmergeTime;
            break;
        case STATE_Emerge:
            if (!m_avLookAts[GetPoint(m_iPoint)].IsEqual(TVector4::VEC_ZERO)) {
                TMatrix44 oMatrix = GetTransform();
                TVector4 vDirection = m_avLookAts[GetPoint(m_iPoint)] - GetPosition();
                vDirection.Normalise();
                oMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
                SetMatrix(oMatrix);
            }
            break;
        case STATE_Fist:
            HitFists();
            break;
        case STATE_Vomit: {
            TMatrix44 oMatrix;
            GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iVomitNode, &oMatrix);
            m_oVomitFX.TriggerEffect(oMatrix);
            break;
        }
        case STATE_EndVomit:
            if (!m_oVomitFX.IsFinished() && !(m_oVomitFX.m_uiFlags & AFXCompositionInstance::FLAGS_STOPPING))
                m_oVomitFX.Stop();
            break;
    }
}

void AVortexMonster::UpdateMovement(TFLOAT a_fDeltaTime, TBOOL a_bVomiting)
{
    UpdateLookAt();
    TVector4 vNext = GetPointPosition(GetNextPoint());
    if (TVector4::DistanceSq(GetPosition(), vNext) > 0.0001f) {
        vNext -= GetPosition();
        m_fSpeed += GetData()->m_fAcceleration * a_fDeltaTime;
        if (a_bVomiting) {
            if (m_fSpeed > GetData()->m_fMaxVomitSpeed)
                m_fSpeed = GetData()->m_fMaxVomitSpeed;
        } else {
            if (m_fSpeed > GetData()->m_fMaxSpeed)
                m_fSpeed = GetData()->m_fMaxSpeed;
        }
        TFLOAT fSpeed = m_fSpeed;
        if (vNext.Magnitude() < 1.0f)
            fSpeed = m_fSpeed * vNext.Magnitude();
        vNext.ClampLength(fSpeed * a_fDeltaTime);
        vNext += GetPosition();
        SetPosition(vNext);
    } else {
        m_iPoint++;
        if (m_iPoint >= MAX_POINTS || GetPoint(m_iPoint + 1) == -1)
            OnPathEnd();
        else
            OnPointReached();
        m_fSpeed = 0.0f;
    }
}

void AVortexMonster::ThrowBalls()
{
    TVector4 vPlayer = APlayerManager::ms_pSingleton->GetClosestCharacter(GetPosition(), TFALSE)->GetPosition();
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iThrowNode, &oMatrix);
    TVector4 vStart = oMatrix.GetTranslation();
    TINT iNumBalls = m_iFloor == 0 ? 1 : (m_iFloor == 1 ? 2 : 1);
    for (TINT i = 0; i < iNumBalls; i++) {
        TVector4 vTarget = m_iFloor == 2 ? vPlayer : GetBallTarget(vPlayer, i);
        TFLOAT fScale = 0.25f;
        TFLOAT fSpeed = GetData()->m_fBallSpeed;
        TFLOAT fGravity = GetData()->m_fBallGravity * 9.8f;
        TFLOAT fTime = TVector4::DistanceXZ(vStart, vTarget) / fSpeed;
        TFLOAT fDrop = fTime * 9.8f;
        fDrop *= fScale;
        fDrop *= fTime;
        TVector4 vVelocity = vTarget - vStart;
        vVelocity.NormaliseXZ();
        vVelocity.Multiply(fSpeed);
        vVelocity.y = (vTarget.y - vStart.y - fDrop) / fTime;
        AProjectileVortexOozeBall *pBall =
            (AProjectileVortexOozeBall *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_VortexOozeBall);
        if (pBall) {
            pBall->SetPosition(vStart);
            pBall->SetVelocity(vVelocity);
            pBall->SetAcceleration(TVector4(0.0f, fGravity, 0.0f));
            pBall->SetAttackType(AAttackMessage::ATTACK_Other);
            pBall->m_iDamage = GetData()->m_iBallDamage;
            pBall->m_iRecoil = GetData()->m_iBallRecoil;
            pBall->Activate(this);
            pBall->m_uiProjectileFlags |= AGenericProjectile::FLAG_Collides | AGenericProjectile::FLAG_HasLifetime;
            pBall->SetTarget(vTarget);
            pBall->SetRadius(GetData()->m_fBallRadius);
        }
    }
    for (TINT n = 0; n < MAX_BALLS; n++) {
        m_aBalls[n].m_iUnused0 = -1;
        m_aBalls[n].m_iUnused4 = -1;
    }
    m_iNumThrown++;
}

void AVortexMonster::CreateEnemy(const TVector4 &a_rcPosition)
{
    switch (m_iFloor) {
        case 0: {
            TVector4 vFacing = GetPosition() - a_rcPosition;
            vFacing.NormaliseXZ();
            AEnemyManager::ms_pSingleton->CreateEnemy(7, a_rcPosition, vFacing, 14, 0, TFALSE, -1, TNULL, -1);
            break;
        }
        case 1: {
            TVector4 vFacing = GetPosition() - a_rcPosition;
            vFacing.Normalise();
            AEnemyManager::ms_pSingleton->CreateEnemy(6, a_rcPosition, vFacing, 14, 0, TFALSE, -1, TNULL, -1);
            break;
        }
        case 2:
            break;
    }
}

TINT AVortexMonster::GetHealthStage()
{
    TFLOAT fHealth = (TFLOAT)m_iHealth;
    TFLOAT fMaxHealth = (TFLOAT)m_iMaxHealth;
    if (fHealth < fMaxHealth * 0.3f)
        return 2;
    return fHealth < fMaxHealth * 0.6f;
}

void AVortexMonster::Unk7F0F1318() {}

void AVortexMonster::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
    m_pCollision->SetHalfSize(a_vHalfSize);
    m_pCollision->m_iGroups = CollisionMask_Solid;
}

void AVortexMonster::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    TVector4 vCenter = a_rcPosition;
    vCenter.y -= m_pCollision->m_vHalfSize.y;
    m_pCollision->SetCenter(vCenter);
}

TVector4 AVortexMonster::GetBasePosition()
{
    if (m_pCollision)
        return m_pCollision->GetCenter();
    return ABaseEntity::GetBasePosition();
}

void AVortexMonster::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    if (m_pCollision->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        m_pCollision->SetMatrix(oMatrix);
    }
}

// Stands in for a function the linker removed (TSTRIPPED): the names of the
// attacks. Only the strings are left.
static TSTRIPPED const TCHAR *AVortexMonster_GetAttackName(TINT a_iPhase)
{
    switch (a_iPhase) {
        case AVortexMonster::PHASE_Throw:
            return "missile";
        case AVortexMonster::PHASE_Vomit:
            return "vortex";
        case AVortexMonster::PHASE_Fist:
            return "fistSlam";
        default:
            return "none";
    }
}

void AVortexMonster::HitFists()
{
    TVector4 vLeft;
    TVector4 vRight;
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iLeftHandNode, &oMatrix);
    vLeft = oMatrix.GetTranslation();
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iRightHandNode, &oMatrix);
    oMatrix.GetTranslation(vRight);
    TVector4 vCenter = (vRight - vLeft) * 0.5f + vLeft;
    vCenter.y += 2.0f;
    TUINT32 uiCount;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Query(vCenter, GetData()->m_fFistRange, &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        if (pEntity == this)
            continue;
        TUINT uiFlags = pEntity->GetFlags();
        if (!(uiFlags & 0x10)) {
            if (!(uiFlags & 0x8))
                continue;
        }
        APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
        if (pPlayer->IsInCatapult()) {
            TObject *pProp = pPlayer->m_pUsable;
            if (pProp->IsA(&APropCatapult::ms_oClass))
                ((APropCatapult *)pProp)->Release();
        }
        TVector4 vDirection = pEntity->GetPosition() - GetPosition();
        vDirection.NormaliseXZ();
        AAttackMessage oMessage(AAttackMessage::ATTACK_Other, pEntity->GetPosition(), GetData()->m_iFistDamage, GetData()->m_iFistRecoil, vDirection, 0);
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oMessage);
        pEntity->HandleEntityIO(this, oPacket);
    }
    ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.1f, 1.0f);
}

TVector4 AVortexMonster::GetBallTarget(const TVector4 &a_rcPlayer, TINT a_iBall)
{
    TVector4 vTarget;
    if (m_iFloor == 0) {
        switch (ARandom::GetSingleton()->m_oRandom.GetInt(4)) {
            case 0:
                vTarget.Set(-11.64f, 1.16f, -37.96f, 1.0f);
                break;
            case 1:
                vTarget.Set(-6.79f, 1.16f, -36.58f, 1.0f);
                break;
            case 2:
                vTarget.Set(-3.68f, 1.16f, -40.24f, 1.0f);
                break;
            case 3:
                vTarget.Set(-9.19f, 1.16f, -42.63f, 1.0f);
                break;
        }
    } else if (m_iFloor == 1) {
        switch (a_iBall) {
            case 0:
                vTarget.Set(98.68f, -179.99f, 269.09f, 1.0f);
                break;
            case 1:
                vTarget.Set(103.0f, -179.99f, 264.18f, 1.0f);
                break;
        }
    }
    return vTarget;
}

void AVortexMonster::HitVomit()
{
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iVomitNode, &oMatrix);
    TVector4 vStart = oMatrix.GetTranslation();
    TVector4 vDirection(oMatrix.AsBasisVector3(BASISVECTOR_RIGHT));
    TVector4 vCenter = vStart + vDirection * (GetData()->m_fVomitRange * 0.5f);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vCenter, GetData()->m_fVomitRange * 0.5f + 1.0f, &uiCount, TNULL,
                                                                            TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (pEntity == this)
            continue;
        TUINT uiFlags = pEntity->GetFlags();
        if (!(uiFlags & 0x10)) {
            if (!(uiFlags & 0x8))
                continue;
        }
        // The distance to the line the vomit flies along.
        TVector4 vToEntity = pEntity->GetPosition() - vStart;
        TFLOAT fAlong = TVector4::DotProduct3(vDirection, vToEntity);
        TVector4 vClosest = vStart + vDirection * fAlong;
        vToEntity = pEntity->GetPosition() - vClosest;
        TFLOAT fDistanceSq = vToEntity.MagnitudeSq();
        if (vToEntity.MagnitudeSq() < GetData()->m_fVomitWidth * GetData()->m_fVomitWidth) {
            APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
            if (pPlayer->IsInCatapult()) {
                TObject *pProp = pPlayer->m_pUsable;
                if (pProp->IsA(&APropCatapult::ms_oClass))
                    ((APropCatapult *)pProp)->Release();
            }
            TVector4 vPush = pEntity->GetPosition() - GetPosition();
            vPush.NormaliseXZ();
            AAttackMessage oMessage(AAttackMessage::ATTACK_Other, pEntity->GetPosition(), GetData()->m_iVomitDamage, GetData()->m_iVomitRecoil, vPush, 0);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oMessage);
            pEntity->HandleEntityIO(this, oPacket);
        }
    }
}

void AVortexMonster::Unk7F0F2098() {}

void AVortexMonster::SplitString(const TCHAR *a_szText, StringStack &a_rStrings)
{
    TString8 sWord;
    const TCHAR *pStart = TNULL;
    const TCHAR *pText = a_szText;
    for (;; pText++) {
        if (*pText == '\0' || *pText == ' ' || *pText == '\n' || *pText == '\t' || *pText == ',') {
            if (pStart) {
                TCHAR szWord[256];
                TINT iLength = pText - pStart;
                memcpy(szWord, pStart, iLength);
                szWord[iLength] = '\0';
                a_rStrings.PushBack(TString8(szWord));
                pStart = TNULL;
            }
            if (*pText == '\0')
                break;
        } else if (!pStart) {
            pStart = pText;
        }
    }
}

// The template's functions, specialised so that they come here, before the
// static initialiser, as in the original.
template <> void T2DynamicStack<TString8>::PopBack()
{
    TINT iIndex = m_iCount - 1;
    ((TString8 *)((TUINT8 *)GetBlocks()[iIndex / m_iBlockItems] + (iIndex % m_iBlockItems) * m_iItemSize))->~TString8();
    Pop();
}

template <> void T2DynamicStack<TString8>::Clear()
{
    while (m_iCount != 0)
        PopBack();
}

template <> TINT T2DynamicStack<TString8>::Size() const
{
    return m_iCount;
}

template <> TString8 &T2DynamicStack<TString8>::At(TINT a_iIndex)
{
    return *(TString8 *)((TUINT8 *)GetBlocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

template <> TString8 &T2DynamicStack<TString8>::Back()
{
    TINT iIndex = m_iCount - 1;
    return *(TString8 *)((TUINT8 *)GetBlocks()[iIndex / m_iBlockItems] + (iIndex % m_iBlockItems) * m_iItemSize);
}

template <> void T2DynamicStack<TString8>::PushBack(const TString8 &a_rcItem)
{
    Push();
    new (&Back()) TString8(a_rcItem);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AVortexMonster_Stripped() { return -1.0f; }
