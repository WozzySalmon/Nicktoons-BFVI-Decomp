// Unit 0x7F0E8FF4-0x7F0ECF50: AGreatCarapace, a boss.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "game/AAttackMessage.h"
#include "game/ACamera.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AEntityParams.h"
#include "game/AGreatCarapace.h"
#include "game/AGreatCarapaceBack.h"
#include "game/AGreatCarapaceHead.h"
#include "game/AModel.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/APropCatapult.h"
#include "game/ARandom.h"
#include "game/SoundFunctions.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AGameEventManager.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityFactory.h"
#include "game/AEntityFlags.h"
#include "game/ACameraManager.h"
#include "game/AEntityHash.h"
#include "game/APlayerManager.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"


TMatrix44 g_mCarapaceTurnX(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mCarapaceTurnY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mCarapaceTurnXBack(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mCarapaceTurnXY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

static const TCHAR *s_szGreatCarapaceModel = "greatcarapace.trb";

// In this file only: it needs the string above.
inline const TCHAR *AGreatCarapace::GetModelName() { return s_szGreatCarapaceModel; }

TDEFINE_CLASS(AGreatCarapace, AVisibleEntity, 0x10000, 16);

// Where its attacks land.
static TVector4 s_avAttackPositions[AGreatCarapace::NUM_ATTACK_POSITIONS] = {
    TVector4(60.5f, 2.7f, -18.0f, 1.0f),
    TVector4(59.5f, 2.7f, -7.0f, 1.0f),
    TVector4(59.0f, 2.7f, -11.0f, 1.0f),
    TVector4(59.5f, 2.7f, -15.0f, 1.0f),
    TVector4(60.5f, 2.7f, -4.0f, 1.0f),
};

inline void AGreatCarapace::Bind(APlayerEntity *a_pPlayer)
{
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &m_oBindMessage);
    a_pPlayer->HandleEntityIO(this, oPacket);
    Bound *pBound = GetFreeBound();
    if (pBound) {
        pBound->m_pPlayer = a_pPlayer;
        pBound->m_fTime = m_fSandBindLength;
        if (pBound->m_oPileFX.IsFinished())
            pBound->m_oPileFX.TriggerEffect(a_pPlayer->GetTransform());
    }
}

AGreatCarapace::AGreatCarapace()
    : m_iPosition(POSITION_Close), m_bActive(TFALSE), m_iNumBreaks(0), m_iPartHits(0), m_iNumAttacks(0), m_iPlayer(-1),
      m_iAttackPosition(-1), m_bHasHit(TFALSE), m_pCollision(TNULL), m_pHead(TNULL), m_pCarapace(TNULL), m_pLeftShoulder(TNULL),
      m_pRightShoulder(TNULL), m_bEvent6Done(TFALSE), m_iFlinches(0), m_fFlinchTime(0.0f), m_iNextState(-1), m_fSandTime(0.0f),
      m_oBindMessage(AAttackMessage::ATTACK_Catch, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_ZERO, 0),
      m_oReleaseMessage(AAttackMessage::ATTACK_Release, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_ZERO, 0),
      m_cvShowRanges("carapace_show_ranges", false), m_cvShowSandBlast("carapace_show_sandblast", false)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_aSandPileFX[0].Initialize("FXC_SandPileBuildUpLarge");
    m_aSandDebrisFX[0].Initialize("Dbr_Small_Sand");
    m_aSandPileFX[1].Initialize("FXC_SandPileBuildUpLarge");
    m_aSandDebrisFX[1].Initialize("Dbr_Small_Sand");
    m_aSandPileFX[2].Initialize("FXC_SandPileBuildUpLarge");
    m_aSandDebrisFX[2].Initialize("Dbr_Small_Sand");
    m_oBreakFX.Initialize("Dbr_Large_Rock");
    for (TINT i = 0; i < MAX_BOUND; i++) {
        m_aBound[i].m_oPileFX.Initialize("FXC_SandPileBuildUp");
        m_aBound[i].m_oStruggleFX.Initialize("Dbr_Small_SandOnly");
        m_aBound[i].m_oFreeFX.Initialize("Dbr_Small_Sand");
    }
    m_bBreakShown1 = TFALSE;
    m_bBreakShown2 = TFALSE;
    m_bBreakShown3 = TFALSE;
}

AGreatCarapace::~AGreatCarapace()
{
    if (m_pCollision) {
        delete m_pCollision->m_pModelInstance;
        delete m_pCollision;
    }
}

void AGreatCarapace::ProcessParams(AEntityParams *a_pParams)
{
    AVisibleEntity::ProcessParams(a_pParams);
    ATriggerUtil::ProcessParams(a_pParams);
    a_pParams->GetValue(&m_aiBreakHits[0], "Carapace1Break");
    a_pParams->GetValue(&m_aiBreakHits[1], "Carapace2Break");
    a_pParams->GetValue(&m_aiBreakHits[2], "CarapaceDestroyed");
    a_pParams->GetValue(&m_aiNumAttacks[0], "AttackPatternOK");
    a_pParams->GetValue(&m_aiNumAttacks[1], "AttackPattern1Break");
    a_pParams->GetValue(&m_aiNumAttacks[2], "AttackPattern2Breaks");
    m_aiNumAttacks[3] = m_aiNumAttacks[2];
    a_pParams->GetValue(&m_iRecoil, "KnockbackType");
    a_pParams->GetValue(&m_iDamage, "DamageDealt");
    a_pParams->GetValue(&m_aafIdleTimes[0][0], "Stage00IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[0][1], "Stage01IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[0][2], "Stage02IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[0][3], "Stage03IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[1][0], "Stage10IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[1][1], "Stage11IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[1][2], "Stage12IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[1][3], "Stage13IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[2][0], "Stage20IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[2][1], "Stage21IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[2][2], "Stage22IdleTime");
    a_pParams->GetValue(&m_aafIdleTimes[2][3], "Stage23IdleTime");
    a_pParams->GetValue(&m_afKnockbackRanges[0], "KnockbackRange1");
    a_pParams->GetValue(&m_afKnockbackRanges[1], "KnockbackRange2");
    a_pParams->GetValue(&m_afKnockbackRanges[2], "KnockbackRange3");
    a_pParams->GetValue(&m_afKnockbackRanges[3], "KnockbackRange4");
    a_pParams->GetValue(&m_afKnockbackRanges[4], "KnockbackRange5");
    a_pParams->GetValue(&m_iMaxFlinches, "FlinchCount");
    a_pParams->GetValue(&m_fFlinchTimeout, "FlinchTimeout");
    a_pParams->GetValue(&m_fCatapultSandTimer, "CatapultSandTimer");
    a_pParams->GetValue(&m_fSandBindLength, "SandBindLength");
    a_pParams->GetValue(&m_fSandBindReduction, "SandBindReduction");
    a_pParams->GetValue(&m_fSandStruggleInterval, "SandStruggleInterval");
    a_pParams->GetValue(&m_fSandBlastRange, "SandBlastRange");
    a_pParams->GetValue(&m_fSandBlastArc, "SandBlastArc");
    const TCHAR *szDebris;
    a_pParams->GetValue(&szDebris, "CarapaceDebris");
    CreateParts(szDebris);
    m_iCollisionMask = CollisionMask_Props;
    if (!GetCollisionObject()) {
        m_pCollision = new ACollisionObject(this, 1, -1);
        ACollisionModelSet *pMeshes = GetModelComponent()->m_pModelInstance->m_pModel->m_pCollision;
        if (pMeshes) {
            ACollisionModelInstance *pMesh = new ACollisionModelInstance();
            pMesh->Create(pMeshes, GetModelComponent()->m_pModelInstance->m_pSceneObject);
            m_pCollision->m_pModelInstance = pMesh;
        } else {
            m_pCollision->SetHalfSize(GetHalfSize());
        }
        m_pCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
        m_pCollision->m_iGroups = CollisionMask_Solid;
    }
    SetState(STATE_Idle);
}

void AGreatCarapace::Create()
{
    AVisibleEntity::Create();
    AEntityModelComponent *pPositions = new AEntityModelComponent(this, "gc_positions.trb");
    TMatrix44 oMatrix = TMatrix44::IDENTITY * g_mCarapaceTurnY;
    pPositions->SetTransform(oMatrix);
    TINT iNode = pPositions->m_pModelInstance->GetNode("locator_close");
    pPositions->m_pModelInstance->GetBoneMatrix(iNode, &oMatrix);
    m_avPositions[POSITION_Close] = oMatrix.GetTranslation();
    iNode = pPositions->m_pModelInstance->GetNode("locator_med");
    pPositions->m_pModelInstance->GetBoneMatrix(iNode, &oMatrix);
    m_avPositions[POSITION_Medium] = oMatrix.GetTranslation();
    iNode = pPositions->m_pModelInstance->GetNode("locator_far");
    pPositions->m_pModelInstance->GetBoneMatrix(iNode, &oMatrix);
    m_avPositions[POSITION_Far] = oMatrix.GetTranslation();
    iNode = pPositions->m_pModelInstance->GetNode("locator_wf");
    pPositions->m_pModelInstance->GetBoneMatrix(iNode, &oMatrix);
    m_avPositions[POSITION_Water] = oMatrix.GetTranslation();
    delete pPositions;
}

void AGreatCarapace::PostCreate()
{
    ATriggerUtil::PostCreate();
    m_iCarapaceNode = GetModelComponent()->m_pModelInstance->GetNode("locator_cara");
    m_iLeftShoulderNode = GetModelComponent()->m_pModelInstance->GetNode("locator_lshoulder");
    m_iRightShoulderNode = GetModelComponent()->m_pModelInstance->GetNode("locator_rshoulder");
    m_iHeadNode = GetModelComponent()->m_pModelInstance->GetNode("locator_head-c");
    m_iSandBlastNode = GetModelComponent()->m_pModelInstance->GetNode("locator_sandblast");
    m_apCatapults[0] = (APropCatapult *)GetEntityTarget(2);
    m_apCatapults[1] = (APropCatapult *)GetEntityTarget(3);
    m_apCatapults[2] = (APropCatapult *)GetEntityTarget(4);
    SetPosition(m_avPositions[POSITION_Close]);
    SetVisible(TFALSE);
}

void AGreatCarapace::Tick(TFLOAT a_fDeltaTime)
{
    AVisibleEntity::Tick(a_fDeltaTime);
    if (!m_bActive)
        return;

    m_fFlinchTime -= a_fDeltaTime;
    if (m_fFlinchTime < 0.0f)
        m_iFlinches = 0;
    if (m_fSandTime > 0.0f) {
        m_fSandTime -= a_fDeltaTime;
        if (m_fSandTime <= 0.0f) {
            m_aSandPileFX[0].StopInstant();
            m_aSandPileFX[1].StopInstant();
            m_aSandPileFX[2].StopInstant();
            if (m_aSandDebrisFX[0].IsFinished())
                m_aSandDebrisFX[0].TriggerEffect(m_apCatapults[0]->GetTransform());
            if (m_aSandDebrisFX[1].IsFinished())
                m_aSandDebrisFX[1].TriggerEffect(m_apCatapults[1]->GetTransform());
            if (m_aSandDebrisFX[2].IsFinished())
                m_aSandDebrisFX[2].TriggerEffect(m_apCatapults[2]->GetTransform());
            m_apCatapults[0]->m_bHasAmmo = 1;
            m_apCatapults[1]->m_bHasAmmo = 1;
            m_apCatapults[2]->m_bHasAmmo = 1;
        }
    }
    m_aSandPileFX[0].Update(a_fDeltaTime);
    m_aSandPileFX[1].Update(a_fDeltaTime);
    m_aSandPileFX[2].Update(a_fDeltaTime);
    m_aSandDebrisFX[0].Update(a_fDeltaTime);
    m_aSandDebrisFX[1].Update(a_fDeltaTime);
    m_aSandDebrisFX[2].Update(a_fDeltaTime);
    m_oBreakFX.Update(a_fDeltaTime);
    if (HasBound() || IsPlayingFX())
        UpdateBound(a_fDeltaTime);
    UpdateState(a_fDeltaTime);
    UpdateParts();
    Unk7F0ECC64();
}

void AGreatCarapace::CreateParts(const TCHAR *a_szDebris)
{
    m_pHead = new AGreatCarapaceHead();
    m_pHead->CreateHead(this);
    m_pHead->PostCreate();
    AEntityFactory::ms_pSingleton->AddEntity(m_pHead);
    m_pCarapace = new AGreatCarapaceBack();
    m_pCarapace->CreatePart(this, AGreatCarapaceBack::PART_Carapace, a_szDebris);
    m_pCarapace->PostCreate();
    AEntityFactory::ms_pSingleton->AddEntity(m_pCarapace);
    m_pLeftShoulder = new AGreatCarapaceBack();
    m_pLeftShoulder->CreatePart(this, AGreatCarapaceBack::PART_LeftShoulder, a_szDebris);
    m_pLeftShoulder->PostCreate();
    AEntityFactory::ms_pSingleton->AddEntity(m_pLeftShoulder);
    m_pRightShoulder = new AGreatCarapaceBack();
    m_pRightShoulder->CreatePart(this, AGreatCarapaceBack::PART_RightShoulder, a_szDebris);
    m_pRightShoulder->PostCreate();
    AEntityFactory::ms_pSingleton->AddEntity(m_pRightShoulder);
}

void AGreatCarapace::UpdateParts()
{
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iCarapaceNode, &oMatrix);
    oMatrix.RotateY2(g_fPi);
    m_pCarapace->SetMatrix(oMatrix);
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iLeftShoulderNode, &oMatrix);
    oMatrix.RotateY2(g_fPi);
    m_pLeftShoulder->SetMatrix(oMatrix);
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iRightShoulderNode, &oMatrix);
    oMatrix.RotateY2(g_fPi);
    m_pRightShoulder->SetMatrix(oMatrix);
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iHeadNode, &oMatrix);
    oMatrix.RotateY2(g_fPi);
    m_pHead->SetMatrix(oMatrix);
}

void AGreatCarapace::OnEnterState(TINT a_iState)
{
    APlayerEntity *pPlayer;
    switch (a_iState) {
        case STATE_StepForward: {
            TFLOAT fPoseLength = GetPoseController()->GetPoseLength(STATE_StepForward);
            m_fMoveLength = fPoseLength - GetStateComponent()->GetStateLength(STATE_StepForward);
            m_fMoveTime = 0.0f;
            break;
        }
        case STATE_LeaveWater:
        case STATE_StepForwardFar:
            m_fMoveLength = GetPoseController()->GetPoseLength(a_iState);
            m_fMoveTime = 0.0f;
            break;
        case STATE_FallIntoWater:
        case STATE_Death:
            m_fMoveLength = GetStateComponent()->GetStateLength(a_iState);
            m_fMoveTime = 0.0f;
            break;
        case STATE_StepBack:
            m_fMoveLength = GetStateComponent()->GetStateLength(STATE_StepBack);
            m_fMoveTime = 0.0f;
            m_vMoveStart = GetPosition();
            break;
        case STATE_Flinch1:
        case STATE_Flinch1 + 1:
        case STATE_Flinch1 + 2:
            m_fFlinchTime = m_fFlinchTimeout;
            break;
        case STATE_SandBlast1:
            for (TINT i = 0; i < 4; i++) {
                m_aBound[i].m_pPlayer = TNULL;
                m_aBound[i].m_fTime = -1.0f;
                m_aBound[i].m_fStruggleTime = -1.0f;
            }
            m_fSandTime = m_fCatapultSandTimer + 2.0f;
            break;
        case STATE_SandBlast2:
            if (m_aSandPileFX[2].IsFinished()) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.SetTranslation(m_apCatapults[2]->GetPosition());
                oMatrix.m_f42 += 1.0f;
                m_aSandPileFX[2].TriggerEffect(oMatrix);
            }
            m_apCatapults[2]->m_bHasAmmo = 0;
            pPlayer = (APlayerEntity *)m_apCatapults[2]->m_pUser;
            if (pPlayer) {
                m_apCatapults[2]->Release();
                Bind(pPlayer);
            }
            break;
        case STATE_SandBlast3:
            if (m_bBreakShown1 == TTRUE)
                break;
            if (m_aSandPileFX[1].IsFinished()) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.SetTranslation(m_apCatapults[1]->GetPosition());
                oMatrix.m_f42 += 1.0f;
                m_aSandPileFX[1].TriggerEffect(oMatrix);
            }
            m_apCatapults[1]->m_bHasAmmo = 0;
            pPlayer = (APlayerEntity *)m_apCatapults[1]->m_pUser;
            if (pPlayer) {
                m_apCatapults[1]->Release();
                Bind(pPlayer);
            }
            break;
        case STATE_SandBlast4:
            if (m_aSandPileFX[0].IsFinished()) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.SetTranslation(m_apCatapults[0]->GetPosition());
                oMatrix.m_f42 += 1.0f;
                m_aSandPileFX[0].TriggerEffect(oMatrix);
            }
            m_apCatapults[0]->m_bHasAmmo = 0;
            pPlayer = (APlayerEntity *)m_apCatapults[0]->m_pUser;
            if (pPlayer) {
                m_apCatapults[0]->Release();
                Bind(pPlayer);
            }
            break;
        case STATE_EndSandBlast:
            m_fSandTime = m_fCatapultSandTimer;
            break;
    }
}

void AGreatCarapace::OnLeaveState(TINT a_iState) {}

void AGreatCarapace::UpdateState(TFLOAT a_fDeltaTime)
{
    switch (GetState()) {
        case STATE_Idle:
            if (GetTimeInState() > m_aafIdleTimes[m_iPosition][m_iNumBreaks]) {
                if (m_iPosition == POSITION_Close) {
                    if (m_iNumBreaks > 0 && !m_bBreakShown1)
                        SetState(STATE_BreakCatapult);
                    else if (m_iNumBreaks > 1 && !m_bBreakShown2)
                        SetState(STATE_Break2);
                    else if (m_iNumBreaks > 2 && !m_bBreakShown3)
                        SetState(STATE_Break3);
                    else
                        SetState(STATE_StartAttack);
                } else if (m_iPosition == POSITION_Medium) {
                    SetState(STATE_StepForward);
                } else {
                    SetState(STATE_StepForwardFar);
                }
            }
            break;
        case STATE_StepBack:
            m_fMoveTime += a_fDeltaTime;
            if (m_fMoveTime <= m_fMoveLength) {
                TVector4 vPosition = m_vMoveStart;
                TVector4::Lerp3(vPosition, vPosition, m_avPositions[m_iPosition + 1], m_fMoveTime / m_fMoveLength);
                SetPosition(vPosition);
            }
            if (HasPoseFinished()) {
                m_iPosition++;
                SetPosition(m_avPositions[m_iPosition]);
                SetState(STATE_Idle);
            }
            break;
        case STATE_BreakCatapult:
            if (!m_bHasHit && HasStateTimedOut()) {
                m_bHasHit = TTRUE;
                ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.1f, 1.0f);
                APlayerEntity *pPlayer = (APlayerEntity *)m_apCatapults[1]->m_pUser;
                if (pPlayer) {
                    m_apCatapults[1]->Release();
                    TVector4 vDirection = m_apCatapults[1]->GetPosition() - s_avAttackPositions[m_iAttackPosition];
                    vDirection.y = 0.0f;
                    vDirection.NormaliseXZ();
                    AAttackMessage oMessage(AAttackMessage::ATTACK_Other, s_avAttackPositions[m_iAttackPosition], m_iDamage, m_iRecoil, vDirection, 0);
                    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
                    pPlayer->HandleEntityIO(this, oPacket);
                }
                AAttackMessage oMessage(AAttackMessage::ATTACK_Other, TVector4::VEC_ZERO, 0, 0, TVector4::VEC_ZERO, 0);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
                m_apCatapults[1]->HandleEntityIO(this, oPacket);
                if (!m_aSandPileFX[1].IsFinished()) {
                    m_aSandPileFX[1].StopInstant();
                    if (m_aSandDebrisFX[1].IsFinished())
                        m_aSandDebrisFX[1].TriggerEffect(m_apCatapults[1]->GetTransform());
                }
            }
            if (HasPoseFinished()) {
                m_bHasHit = TFALSE;
                m_bBreakShown1 = TTRUE;
                SetState(STATE_Idle);
            }
            break;
        case STATE_Break2:
            if (!m_bHasHit && HasStateTimedOut()) {
                m_bHasHit = TTRUE;
                ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.1f, 1.0f);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Trigger, TNULL);
                GetEntityTarget(1)->HandleEntityIO(this, oPacket);
            }
            if (HasPoseFinished()) {
                m_bHasHit = TFALSE;
                m_bBreakShown2 = TTRUE;
                SetState(STATE_Idle);
            }
            break;
        case STATE_Break3:
            if (!m_bHasHit && HasStateTimedOut()) {
                m_bHasHit = TTRUE;
                ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.1f, 1.0f);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Trigger, TNULL);
                GetEntityTarget(0)->HandleEntityIO(this, oPacket);
            }
            if (HasPoseFinished()) {
                m_bHasHit = TFALSE;
                m_bBreakShown3 = TTRUE;
                SetState(STATE_Idle);
            }
            break;
        case STATE_StartAttack:
            if (HasPoseFinished()) {
                m_iNumAttacks = m_aiNumAttacks[m_iNumBreaks];
                ChooseAttack();
            }
            break;
        case STATE_Attack1:
        case STATE_Attack1 + 1:
        case STATE_Attack1 + 2:
        case STATE_Attack1 + 3:
        case STATE_Attack1 + 4:
        case STATE_AttackAgain1:
        case STATE_AttackAgain1 + 1:
        case STATE_AttackAgain1 + 2:
        case STATE_AttackAgain1 + 3:
        case STATE_AttackAgain1 + 4:
            if (!m_bHasHit && HasStateTimedOut()) {
                m_bHasHit = TTRUE;
                ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, 0.1f, 1.0f);
                HitAttackPosition();
            }
            if (HasPoseFinished()) {
                m_iNumAttacks--;
                if (m_iNumAttacks == 0) {
                    m_iAttackPosition = -1;
                    SetState(STATE_EndAttack);
                } else {
                    ChooseAttack();
                }
                m_bHasHit = TFALSE;
            }
            break;
        case STATE_EndAttack:
            if (HasPoseFinished())
                SetState(STATE_Recover);
            break;
        case STATE_Recover:
            if (HasPoseFinished())
                SetState(STATE_Idle);
            break;
        case STATE_FallIntoWater:
            m_fMoveTime += a_fDeltaTime;
            if (m_fMoveTime <= m_fMoveLength) {
                TVector4 vPosition = m_avPositions[POSITION_Far];
                TVector4::Lerp3(vPosition, vPosition, m_avPositions[POSITION_Water], m_fMoveTime / m_fMoveLength);
                SetPosition(vPosition);
            }
            if (HasPoseFinished()) {
                if (m_iNumBreaks == 3) {
                    AGameEventManager::ms_pSingleton->DoEvent(TString8("A1L5-003"), 0);
                } else {
                    m_iPosition = POSITION_Water;
                    SetPosition(m_avPositions[POSITION_Water]);
                    SetState(STATE_LeaveWater);
                }
            }
            break;
        case STATE_LeaveWater: {
            m_fMoveTime += a_fDeltaTime;
            TVector4 vPosition = m_avPositions[POSITION_Water];
            TVector4::Lerp3(vPosition, vPosition, m_avPositions[POSITION_Far], m_fMoveTime / m_fMoveLength);
            SetPosition(vPosition);
            if (HasPoseFinished()) {
                m_iPosition = POSITION_Far;
                SetPosition(m_avPositions[POSITION_Far]);
                SetState(STATE_Idle);
            }
            break;
        }
        case STATE_Death:
            m_fMoveTime += a_fDeltaTime;
            if (m_fMoveTime <= m_fMoveLength) {
                TVector4 vPosition = m_avPositions[POSITION_Far];
                TVector4::Lerp3(vPosition, vPosition, m_avPositions[POSITION_Water], m_fMoveTime / m_fMoveLength);
                SetPosition(vPosition);
            }
            if (HasStateTimedOut())
                AGameEventManager::ms_pSingleton->DoEvent(TString8("A1L5-003"), 0);
            break;
        case STATE_StepForward:
            if (HasStateTimedOut()) {
                m_fMoveTime += a_fDeltaTime;
                if (m_fMoveTime >= m_fMoveLength * 0.6f)
                    m_iPosition = POSITION_Close;
                TVector4 vPosition = m_avPositions[POSITION_Medium];
                TVector4::Lerp3(vPosition, vPosition, m_avPositions[POSITION_Close], m_fMoveTime / m_fMoveLength);
                SetPosition(vPosition);
                if (HasPoseFinished()) {
                    m_iPosition = POSITION_Close;
                    SetPosition(m_avPositions[POSITION_Close]);
                    SetState(STATE_StartSandBlast);
                }
            }
            break;
        case STATE_StepForwardFar: {
            m_fMoveTime += a_fDeltaTime;
            TVector4 vPosition = m_avPositions[POSITION_Far];
            TVector4::Lerp3(vPosition, vPosition, m_avPositions[POSITION_Close], m_fMoveTime / m_fMoveLength);
            SetPosition(vPosition);
            if (m_fMoveTime >= m_fMoveLength * 0.7f)
                m_iPosition = POSITION_Close;
            else if (m_fMoveTime >= m_fMoveLength * 0.4f)
                m_iPosition = POSITION_Medium;
            if (HasPoseFinished()) {
                m_iPosition = POSITION_Close;
                SetPosition(m_avPositions[POSITION_Close]);
                if (m_iNumBreaks > 0 && !m_bBreakShown1)
                    SetState(STATE_BreakCatapult);
                else if (m_iNumBreaks > 1 && !m_bBreakShown2)
                    SetState(STATE_Break2);
                else if (m_iNumBreaks > 2 && !m_bBreakShown3)
                    SetState(STATE_Break3);
                else
                    SetState(STATE_Idle);
            }
            break;
        }
        case STATE_Flinch1:
        case STATE_Flinch1 + 1:
        case STATE_Flinch1 + 2:
            if (HasPoseFinished()) {
                if (m_iNextState == -1) {
                    SetState(STATE_Idle);
                } else {
                    SetState(m_iNextState);
                    m_iNextState = -1;
                }
            }
            break;
        case STATE_StartSandBlast:
            if (HasStateTimedOut())
                SetState(STATE_SandBlast1);
            break;
        case STATE_SandBlast1:
        case STATE_SandBlast2:
        case STATE_SandBlast3:
        case STATE_SandBlast4:
            HitSandBlast();
            if (HasStateTimedOut())
                SetState(GetState() + 1);
            break;
        case STATE_EndSandBlast:
            if (HasStateTimedOut()) {
                if (m_iNumBreaks > 0 && !m_bBreakShown1)
                    SetState(STATE_BreakCatapult);
                else if (m_iNumBreaks > 1 && !m_bBreakShown2)
                    SetState(STATE_Break2);
                else if (m_iNumBreaks > 2 && !m_bBreakShown3)
                    SetState(STATE_Break3);
                else
                    SetState(STATE_StartAttack);
            }
            break;
    }
}

void AGreatCarapace::ChooseAttack()
{
    TINT iClosest = 0;
    TFLOAT fClosest = 3.4028235e+38f;
    if (m_iPlayer == -1 || (m_iPlayer == 1 && APlayerManager::ms_pSingleton->m_oPlayers.Size() != 2))
        m_iPlayer = 0;
    APlayer *pEntry = APlayerManager::ms_pSingleton->GetPlayerAt(m_iPlayer);
    if (pEntry) {
        APlayerEntity *pPlayer = pEntry->m_pPlayer;
        for (TINT i = 0; i < NUM_ATTACK_POSITIONS; i++) {
            TFLOAT fDistance = TVector4::DistanceSq(pPlayer->GetPosition(), s_avAttackPositions[i]);
            if (fDistance < fClosest) {
                fClosest = fDistance;
                iClosest = i;
            }
        }
    } else {
        iClosest = ARandom::GetSingleton()->m_oRandom.GetInt(NUM_ATTACK_POSITIONS);
    }
    m_iAttackPosition = iClosest;
    if (GetState() == iClosest + STATE_Attack1 || GetState() == iClosest + STATE_AttackAgain1)
        GetPoseController()->ClearPose();
    if (GetState() == m_iAttackPosition + STATE_Attack1)
        SetState(m_iAttackPosition + STATE_AttackAgain1);
    else
        SetState(m_iAttackPosition + STATE_Attack1);
}

void AGreatCarapace::HitAttackPosition()
{
    TUINT32 uiCount = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(
        s_avAttackPositions[m_iAttackPosition], m_afKnockbackRanges[m_iAttackPosition], &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (!pEntity->GetCollisionObject())
            continue;
        TBOOL bInCatapult = TFALSE;
        if (pEntity->GetFlags() & AEntityFlags::FLAG_Player) {
            for (TINT j = 0; j < NUM_CATAPULTS; j++) {
                if (pEntity == m_apCatapults[j]->m_pUser) {
                    m_apCatapults[j]->Release();
                    bInCatapult = TTRUE;
                }
            }
        }
        if (!(pEntity->m_pFlags->m_uFlags & AEntityFlags::FLAG_Player) && !pEntity->IsFlagged(AEntityFlags::FLAG_Enemy))
            continue;
        TVector4 vDirection;
        if (bInCatapult)
            vDirection = pEntity->GetPosition() - GetPosition();
        else
            vDirection = pEntity->GetPosition() - s_avAttackPositions[m_iAttackPosition];
        vDirection.y = 0.0f;
        vDirection.NormaliseXZ();
        AAttackMessage oMessage(AAttackMessage::ATTACK_Other, s_avAttackPositions[m_iAttackPosition], m_iDamage, m_iRecoil, vDirection, 0);
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
        pEntity->HandleEntityIO(this, oPacket);
    }
}

void AGreatCarapace::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    TINT iType = a_rcPacket.m_iMessage;
    if (iType == 10) {
        Reset();
    } else if (iType == 1) {
        SetVisible(TTRUE);
        m_bActive = TTRUE;
    }
}

void AGreatCarapace::OnPartHit(ABaseEntity *a_pCatapult, TINT a_iPart)
{
    if (GetState() == STATE_FallIntoWater || GetState() == STATE_LeaveWater || GetState() == STATE_StepBack)
        return;
    TMatrix44 oMatrix = m_pCarapace->GetTransform();
    TVector4 vPosition = oMatrix.GetTranslation();
    m_iPartHits++;
    if (m_iPartHits == m_aiBreakHits[0]) {
        m_iNumBreaks = 1;
        m_pRightShoulder->SetVisible(TFALSE);
        oMatrix = m_pRightShoulder->GetTransform();
        oMatrix.GetTranslation(vPosition);
        PlaySoundAtPosition(0x34B, vPosition, -1, -1.0f);
        if (m_oBreakFX.IsFinished()) {
            TMatrix44 oTransform = m_pRightShoulder->GetTransform();
            m_oBreakFX.TriggerEffect(oTransform);
        }
    } else if (m_iPartHits == m_aiBreakHits[1]) {
        m_iNumBreaks = 2;
        m_pLeftShoulder->SetVisible(TFALSE);
        oMatrix = m_pLeftShoulder->GetTransform();
        oMatrix.GetTranslation(vPosition);
        PlaySoundAtPosition(0x34B, vPosition, -1, -1.0f);
        if (m_oBreakFX.IsFinished()) {
            TMatrix44 oTransform = m_pLeftShoulder->GetTransform();
            m_oBreakFX.TriggerEffect(oTransform);
        }
    } else if (m_iPartHits == m_aiBreakHits[2]) {
        m_iNumBreaks = 3;
        m_pCarapace->SetVisible(TFALSE);
        PlaySoundAtPosition(0x34B, vPosition, -1, -1.0f);
        if (m_oBreakFX.IsFinished()) {
            TMatrix44 oTransform = m_pCarapace->GetTransform();
            m_oBreakFX.TriggerEffect(oTransform);
        }
    }
    m_pCarapace->StartShaking();
    m_pLeftShoulder->StartShaking();
    m_pRightShoulder->StartShaking();
    PlaySoundAtPosition(0x348, vPosition, -1, -1.0f);
    TObject *pPlayer = ((APropCatapult *)a_pCatapult)->m_pUser;
    if (pPlayer)
        m_iPlayer = APlayerManager::ms_pSingleton->GetPlayerIndex(pPlayer);
}

void AGreatCarapace::OnHeadHit(ABaseEntity *a_pCatapult)
{
    if (GetState() == STATE_Death || GetState() == STATE_FallIntoWater || GetState() == STATE_LeaveWater ||
        GetState() == STATE_StepBack || GetState() == STATE_SandBlast1 || GetState() == STATE_SandBlast2 ||
        GetState() == STATE_SandBlast3 || GetState() == STATE_SandBlast4 || GetState() == STATE_EndSandBlast ||
        GetState() == STATE_StartSandBlast)
        return;
    m_iFlinches++;
    if (m_iFlinches >= m_iMaxFlinches) {
        m_iNextState = -1;
        if (m_iPosition == POSITION_Far) {
            if (!m_bEvent6Done && m_iNumBreaks != 3) {
                SetPosition(m_avPositions[POSITION_Far]);
                SetState(STATE_Idle);
                AGameEventManager::ms_pSingleton->DoEvent(TString8("A1L5-006"), 0);
                m_bEvent6Done = TTRUE;
            } else if (m_iNumBreaks == 3) {
                SetState(STATE_Death);
            } else {
                SetState(STATE_FallIntoWater);
            }
        } else {
            SetState(STATE_StepBack);
        }
    } else {
        if (GetState() == STATE_Attack1 || GetState() == STATE_AttackAgain1 || GetState() == STATE_Attack1 + 1 ||
            GetState() == STATE_AttackAgain1 + 1 || GetState() == STATE_Attack1 + 2 || GetState() == STATE_AttackAgain1 + 2 ||
            GetState() == STATE_Attack1 + 3 || GetState() == STATE_AttackAgain1 + 3 || GetState() == STATE_Attack1 + 4 ||
            GetState() == STATE_AttackAgain1 + 4)
            m_iNextState = GetState();
        SetState(ARandom::GetSingleton()->m_oRandom.GetInt(3) + STATE_Flinch1);
    }
    TObject *pPlayer = ((APropCatapult *)a_pCatapult)->m_pUser;
    if (pPlayer)
        m_iPlayer = APlayerManager::ms_pSingleton->GetPlayerIndex(pPlayer);
    m_bHasHit = TFALSE;
}

void AGreatCarapace::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    if (m_pCollision->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        m_pCollision->SetMatrix(oMatrix);
    }
}

void AGreatCarapace::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
    m_pCollision->SetHalfSize(a_vHalfSize);
    m_pCollision->m_iGroups = CollisionMask_Solid;
}

void AGreatCarapace::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    const TMatrix44 &rcMatrix = GetTransform();
    TVector4 vUp;
    vUp.Set(rcMatrix.AsBasisVector3(BASISVECTOR_UP) * GetCollisionObject()->m_vHalfSize.y);
    TVector4 vCenter = a_rcPosition - vUp;
    m_pCollision->SetCenter(vCenter);
}

TVector4 AGreatCarapace::GetBasePosition()
{
    if (m_pCollision)
        return m_pCollision->GetCenter();
    return ABaseEntity::GetBasePosition();
}

void AGreatCarapace::Reset()
{
    m_iPosition = POSITION_Close;
    m_iNumBreaks = 0;
    m_iPartHits = 0;
    m_iNumAttacks = 0;
    m_bHasHit = TFALSE;
    m_bEvent6Done = TFALSE;
    m_iPlayer = -1;
    m_iAttackPosition = -1;
    m_pCarapace->Reset();
    m_pLeftShoulder->Reset();
    m_pRightShoulder->Reset();
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Reset, TNULL);
    GetEntityTarget(0)->HandleEntityIO(this, oPacket);
    GetEntityTarget(1)->HandleEntityIO(this, oPacket);
    m_apCatapults[0]->HandleEntityIO(this, oPacket);
    m_apCatapults[1]->HandleEntityIO(this, oPacket);
    m_apCatapults[2]->HandleEntityIO(this, oPacket);
    m_bBreakShown1 = TFALSE;
    m_bBreakShown2 = TFALSE;
    m_bBreakShown3 = TFALSE;
    m_aSandPileFX[0].StopInstant();
    m_aSandPileFX[1].StopInstant();
    m_aSandPileFX[2].StopInstant();
    SetPosition(m_avPositions[POSITION_Close]);
    SetState(STATE_Idle);
}

TBOOL AGreatCarapace::HasBound()
{
    for (TINT i = 0; i < MAX_BOUND; i++) {
        if (m_aBound[i].m_fTime > 0.0f)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL AGreatCarapace::IsPlayingFX()
{
    for (TINT i = 0; i < MAX_BOUND; i++) {
        if (!m_aBound[i].m_oPileFX.IsFinished() || !m_aBound[i].m_oStruggleFX.IsFinished() || !m_aBound[i].m_oFreeFX.IsFinished())
            return TTRUE;
    }
    return TFALSE;
}

void AGreatCarapace::UpdateBound(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < MAX_BOUND; i++) {
        Bound &rBound = m_aBound[i];
        if (rBound.m_fTime > 0.0f) {
            if (rBound.m_fStruggleTime > 0.0f) {
                rBound.m_fStruggleTime -= a_fDeltaTime;
            } else if (rBound.m_pPlayer->IsStruggling()) {
                if (rBound.m_oStruggleFX.IsFinished()) {
                    TMatrix44 oMatrix = rBound.m_pPlayer->GetTransform();
                    oMatrix.Translate(0.0f, -0.5f, 0.0f);
                    rBound.m_oStruggleFX.TriggerEffect(oMatrix);
                }
                rBound.m_fTime -= m_fSandBindReduction;
                rBound.m_fStruggleTime = m_fSandStruggleInterval;
            }
            rBound.m_fTime -= a_fDeltaTime;
            if (rBound.m_fTime <= 0.0f || !rBound.m_pPlayer->IsTrapped()) {
                rBound.m_fTime = -1.0f;
                TMatrix44 oMatrix = rBound.m_pPlayer->GetTransform();
                oMatrix.Translate(0.0f, -0.5f, 0.0f);
                rBound.m_oFreeFX.TriggerEffect(oMatrix);
                rBound.m_oPileFX.StopInstant();
                Release(&rBound);
            }
        }
        rBound.m_oPileFX.Update(a_fDeltaTime);
        rBound.m_oStruggleFX.Update(a_fDeltaTime);
        rBound.m_oFreeFX.Update(a_fDeltaTime);
    }
}

void AGreatCarapace::Release(Bound *a_pBound)
{
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &m_oReleaseMessage);
    a_pBound->m_pPlayer->HandleEntityIO(this, oPacket);
}

AGreatCarapace::Bound *AGreatCarapace::GetFreeBound()
{
    for (TINT i = 0; i < MAX_BOUND; i++) {
        if (!m_aBound[i].m_pPlayer)
            return &m_aBound[i];
    }
    return TNULL;
}

TBOOL AGreatCarapace::IsBound(ABaseEntity *a_pEntity)
{
    for (TINT i = 0; i < MAX_BOUND; i++) {
        if (m_aBound[i].m_pPlayer == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

void AGreatCarapace::HitSandBlast()
{
    TUINT32 uiCount;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Query(GetPosition(), m_fSandBlastRange, &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iSandBlastNode, &oMatrix);
    TVector4 vDirection = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    vDirection.NormaliseXZ();
    TFLOAT fTop = GetPosition().y;
    TFLOAT fBottom = fTop - 10.0f;
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (this == pEntity || !(pEntity->GetFlags() & AEntityFlags::FLAG_Player))
            continue;
        TINT iNumMeshes;
        if (pEntity->GetCollisionObject()->m_pModelInstance)
            iNumMeshes = pEntity->GetCollisionObject()->m_pModelInstance->m_pMeshes->Size();
        else
            iNumMeshes = 1;
        for (TINT j = 0; j < iNumMeshes; j++) {
            TVector4 vCenter;
            TVector4 vHalfSize;
            if (pEntity->GetCollisionObject()->m_pModelInstance) {
                ACollisionModelInstance *pMeshes = pEntity->GetCollisionObject()->m_pModelInstance;
                vHalfSize = pMeshes->m_pMeshes->GetMeshes()[j]->GetWorldHalfSize(pMeshes);
                vCenter = pMeshes->m_pMeshes->GetMeshes()[j]->GetWorldCenter(pMeshes);
                vCenter.y += vHalfSize.y;
            } else {
                vCenter = pEntity->GetPosition();
                vHalfSize = pEntity->GetHalfSize();
            }
            TVector4 vToEntity = vCenter - GetPosition();
            TFLOAT fDistance = vToEntity.MagnitudeXZ() - vHalfSize.MagnitudeXZ();
            if (fDistance > m_fSandBlastRange)
                continue;
            if (fTop < vCenter.y - vHalfSize.y - vHalfSize.y)
                continue;
            if (fBottom > vCenter.y)
                continue;
            vToEntity.NormaliseXZ();
            if (vDirection.x * vToEntity.x + vDirection.z * vToEntity.z >= m_fSandBlastArc) {
                if (!IsBound(pEntity)) {
                    APlayerEntity *pPlayer = (APlayerEntity *)pEntity;
                    if (!pPlayer->IsJumpState(pPlayer->GetState()) && pPlayer->GetMotor()->IsOnGround(g_fOnGroundTime)) {
                        Bind(pPlayer);
                    } else {
                        TVector4 vPush = pEntity->GetPosition() - GetPosition();
                        vPush.y = 0.0f;
                        vPush.NormaliseXZ();
                        AAttackMessage oMessage(AAttackMessage::ATTACK_Other, GetPosition(), m_iDamage, m_iRecoil, vPush, 0);
                        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
                        pEntity->HandleEntityIO(this, oPacket);
                    }
                }
                break;
            }
        }
    }
}

void AGreatCarapace::Unk7F0ECC64() {}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AGreatCarapace_Stripped() { return -1.0f; }
