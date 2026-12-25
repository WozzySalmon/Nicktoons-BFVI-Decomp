// Unit 0x7F0F23F4-0x7F0F758C: ASavageCabbage, a boss.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "game/AAttackMessage.h"
#include "game/AEntityComponents.h"
#include "game/AEntityModelComponent.h"
#include "game/AEntityParams.h"
#include "game/AFlythroughState.h"
#include "game/AGenericProjectile.h"
#include "game/AModel.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/AProjectileManager.h"
#include "game/AProjectileSavageCabbage.h"
#include "game/ARandom.h"
#include "game/ASavageCabbage.h"
#include "game/ASavageCabbageLeaves.h"
#include "game/ASavageCabbageTentacle.h"
#include "game/PoolBlocks.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AGameEventManager.h"
#include "game/AGndMotorComponent.h"
#include "game/AEntityFactory.h"
#include "game/AEntityFlags.h"
#include "game/AEntityHash.h"
#include "game/APlayerManager.h"
#include "game/AGameStateController.h"
#include "game/AMoveConstants.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"


TDEFINE_CLASS(ASavageCabbage, ABaseEntity, 0x10000, 16);

static TVector4 s_avHeadSizes[ASavageCabbage::NUM_HEADS] = {
    TVector4(5.0f, 5.0f, 5.0f),
    TVector4(5.0f, 5.0f, 5.0f),
    TVector4(5.0f, 5.0f, 5.0f),
};

// Where the swallowed players wait, and where they come out.
static TVector4 s_avSwallowedPositions[ASavageCabbage::MAX_PLAYERS] = {
    TVector4(-5.3f, -0.2f, -19.0f),
    TVector4(-12.0f, -0.2f, -16.5f),
    TVector4(12.0f, -0.2f, -16.5f),
    TVector4(4.45f, -0.2f, -19.0f),
};

static TVector4 s_vSpitOutPosition(0.0f, -4.6f, -2.6f);

ASavageCabbage::ASavageCabbage()
    : m_bConstructed(TFALSE), m_iStage(0), m_iHead(0), m_bAllDead(TFALSE), m_fWaitTime(0.0f), m_pCaught(TNULL), m_pRoots(TNULL),
      m_oHeadFX1(this), m_oHeadFX2(this), m_oHeadFX3(this), m_pCollision(TNULL), m_iHits(0), m_fTurnSpeed(0.0f), m_pState(TNULL),
      m_fNoTentacleTime(0.0f), m_iNumSpits(0), m_iNumSpitUps(0), m_bInvulnerable(TFALSE), m_fNoHitTime(0.0f),
      m_cvSpitVelocity("cabbage_spit_vel", 9.5f), m_cvSpitDrop("cabbage_spit_drop", 5.0f), m_cvSpitMass("cabbage_spit_mass", 1.0f),
      m_cvSpitAir("cabbage_spit_air", 0.25f), m_cvSpitUpVelocity("cabbage_spitup_vel", 9.5f),
      m_cvSpitUpDrop("cabbage_spitup_drop", 5.0f), m_cvSpitUpMass("cabbage_spitup_mass", 3.0f),
      m_cvSpitUpAir("cabbage_spitup_air", 0.75f), m_cvShowSpit("cabbage_show_spit", false),
      m_cvVomitShow("cabbage_vomit_show", false), m_cvVomitArc("vomit_arc", 0.9f), m_cvVomitRadius("vomit_radius", 4.0f),
      m_cvVomitHeight("vomit_height", 2.0f), m_cvVomitDamage("vomit_damage", 2), m_cvVomitKnockback("vomit_knockback", 2),
      m_cvChewTime("chew_time", 1.0f), m_cvChewXZSpeed("chew_xzspeed", 15.0f), m_cvChewYSpeed("chew_yspeed", 10.0f),
      m_cvChewDecel("chew_decel", 7.5f), m_cvVomitRange("vomit_range", g_fHalfPi * 0.5f), m_bVomitTwoPlayers(TFALSE)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_bConstructed = TTRUE;
    m_apSwallowed[0] = TNULL;
    m_apSwallowed[1] = TNULL;
    m_apSwallowed[2] = TNULL;
    m_apSwallowed[3] = TNULL;
}

ASavageCabbage::~ASavageCabbage()
{
    delete m_pRoots;
    delete m_pState;
    for (TINT i = 0; i < NUM_HEADS; i++) {
        delete m_apHeads[i];
        delete m_apMeshes[i];
    }
    delete m_pCollision;
}

void ASavageCabbage::ProcessParams(AEntityParams *a_pParams)
{
    ABaseEntity::ProcessParams(a_pParams);
    a_pParams->GetValue(&m_aiHitPoints[0], "Head1HitPoints");
    a_pParams->GetValue(&m_aiHitPoints[1], "Head2HitPoints");
    a_pParams->GetValue(&m_aiHitPoints[2], "Head3HitPoints");
    a_pParams->GetValue(&m_fResetTime, "ResetTimer");
    a_pParams->GetValue(&m_oTentacle.m_fDelay, "TentacleDelay");
    a_pParams->GetValue(&m_oTentacle.m_fInterval, "TentacleInterval");
    a_pParams->GetValue(&m_oTentacle.m_iSmallCount, "SmallTentacleCount");
    a_pParams->GetValue(&m_oTentacle.m_fSmallAttackLength, "SmallTentacleAttackLength");
    a_pParams->GetValue(&m_oTentacle.m_fLargeAttackLength, "LargeTentacleAttackLength");
    a_pParams->GetValue(&m_oTentacle.m_iHitPoints, "TentacleHitPoints");
    a_pParams->GetValue(&m_oTentacle.m_iSmallDamage, "SmallTentacleDamage");
    a_pParams->GetValue(&m_oTentacle.m_iSmallKnockback, "SmallTentacleKnockback");
    a_pParams->GetValue(&m_oTentacle.m_iLargeDamage, "LargeTentacleDamage");
    a_pParams->GetValue(&m_oTentacle.m_iLargeKnockback, "LargeTentacleKnockback");
    a_pParams->GetValue(&m_oTentacle.m_fBurstDelay, "TentacleBurstDelay");
    a_pParams->GetValue(&m_oTentacle.m_fPredictionLow, "TentaclePredictionLow");
    a_pParams->GetValue(&m_oTentacle.m_fPredictionHigh, "TentaclePredictionHigh");
    a_pParams->GetValue(&m_fShakePenetrate, "ShakePenetrate");
    a_pParams->GetValue(&m_fShakeSmall, "ShakeSmall");
    a_pParams->GetValue(&m_fShakeLarge, "ShakeLarge");
    a_pParams->GetValue(&m_fSpitRadius, "SpitRadius");
    a_pParams->GetValue(&m_oSpit.m_iDamage, "SpitDamage");
    a_pParams->GetValue(&m_oSpit.m_iRecoil, "SpitKnockback");
    a_pParams->GetValue(&m_oSpit.m_fBindTime, "BindTime");
    a_pParams->GetValue(&m_iSpitForwardCount, "SpitForwardCount");
    a_pParams->GetValue(&m_iSpitUpCount, "SpitUpCount");
    a_pParams->GetValue(&m_fVomitArc, "VomitArc");
    a_pParams->GetValue(&m_fVomitRange, "VomitRange");
    a_pParams->GetValue(&m_fVomitHeight, "VomitHeight");
    a_pParams->GetValue(&m_iVomitDamage, "VomitDamage");
    a_pParams->GetValue(&m_iVomitKnockback, "VomitKnockback");
    a_pParams->GetValue(&m_fChewSpitTime, "Chew_SpitTime");
    a_pParams->GetValue(&m_fChewSpitXZSpeed, "Chew_SpitXZSpeed");
    a_pParams->GetValue(&m_fChewSpitYSpeed, "Chew_SpitYSpeed");
    a_pParams->GetValue(&m_fChewSpitDecel, "Chew_SpitDecel");
    m_cvVomitArc.m_fValue = m_fVomitArc;
    m_cvVomitRadius.m_fValue = m_fVomitRange;
    m_cvVomitHeight.m_fValue = m_fVomitHeight;
    m_cvVomitDamage.m_iValue = m_iVomitDamage;
    m_cvVomitKnockback.m_iValue = m_iVomitKnockback;
    m_cvChewTime.m_fValue = m_fChewSpitTime;
    m_cvChewXZSpeed.m_fValue = m_fChewSpitXZSpeed;
    m_cvChewYSpeed.m_fValue = m_fChewSpitYSpeed;
    m_cvChewDecel.m_fValue = m_fChewSpitDecel;
    a_pParams->GetValue(&m_fVomitTurnSpeed, "VomitTurnSpeed");
}

void ASavageCabbage::Create()
{
    ABaseEntity::Create();
    m_pRoots = new AEntityModelComponent(this, "Roots.trb");
    m_apHeads[0] = new AEntityModelComponent(this, "CabbageHead1.trb");
    m_apHeads[1] = new AEntityModelComponent(this, "CabbageHead2.trb");
    m_apHeads[2] = new AEntityModelComponent(this, "CabbageHead3.trb");

    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.RotateY2(g_fPi);
    m_apHeads[0]->SetTransform(oMatrix);
    m_apHeads[1]->SetTransform(oMatrix);
    m_apHeads[2]->SetTransform(oMatrix);
    m_iSpitNode = m_apHeads[1]->m_pModelInstance->GetNode("ch_locator_spit");
    m_iVomitNode = m_apHeads[2]->m_pModelInstance->GetNode("ch_locator_vomit");

    TModelAnimInterface *pAnim = m_apHeads[0]->m_pModelInstance->m_pAnimInterface;
    m_aAnimations[0].m_aiIDs[ANIMATION_Idle] = pAnim->GetAnimID("idle_h1");
    m_aAnimations[0].m_aiIDs[ANIMATION_AmusingIdle] = pAnim->GetAnimID("amusingidle_h1");
    m_aAnimations[0].m_aiIDs[ANIMATION_Angry] = pAnim->GetAnimID("angry_h1");
    m_aAnimations[0].m_aiIDs[ANIMATION_Flinch] = pAnim->GetAnimID("flinch_h1");
    m_aAnimations[0].m_aiIDs[ANIMATION_Death] = pAnim->GetAnimID("death_h1");
    TModelAnimInterface *pAnim2 = m_apHeads[1]->m_pModelInstance->m_pAnimInterface;
    m_aAnimations[1].m_aiIDs[ANIMATION_Idle] = pAnim2->GetAnimID("idle_h2");
    m_aAnimations[1].m_aiIDs[ANIMATION_AmusingIdle] = pAnim2->GetAnimID("amusingidle_h2");
    m_aAnimations[1].m_aiIDs[ANIMATION_Angry] = pAnim2->GetAnimID("angry_h2");
    m_aAnimations[1].m_aiIDs[ANIMATION_Flinch] = pAnim2->GetAnimID("flinch_h2");
    m_aAnimations[1].m_aiIDs[ANIMATION_Death] = pAnim2->GetAnimID("death_h2");
    m_aAnimations[1].m_aiIDs[ANIMATION_Spit] = pAnim2->GetAnimID("spit_h2");
    m_aAnimations[1].m_aiIDs[ANIMATION_SpitUp] = pAnim2->GetAnimID("spitup_h2");
    TModelAnimInterface *pAnim3 = m_apHeads[2]->m_pModelInstance->m_pAnimInterface;
    m_aAnimations[2].m_aiIDs[ANIMATION_Idle] = pAnim3->GetAnimID("idle_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_AmusingIdle] = pAnim3->GetAnimID("amusingidle_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_Angry] = pAnim3->GetAnimID("angry_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_Flinch] = pAnim3->GetAnimID("flinch_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_Death] = pAnim3->GetAnimID("death_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_VomitStart] = pAnim3->GetAnimID("vomitstart_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_VomitLoop] = pAnim3->GetAnimID("vomitloop_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_VomitEnd] = pAnim3->GetAnimID("vomitend_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_VomitFlinch] = pAnim3->GetAnimID("vomitflinch_h3");
    m_aAnimations[2].m_aiIDs[ANIMATION_Spit] = pAnim3->GetAnimID("vomitstart_h3");

    for (TINT i = 0; i < NUM_LEAVES; i++) {
        m_apLeaves[i] = new ASavageCabbageLeaves(this);
        m_apLeaves[i]->CreateRing(i);
        m_apLeaves[i]->PostCreate();
        TMatrix44 oLeavesMatrix = m_oMatrix;
        oLeavesMatrix.RotateY2(g_fPi);
        m_apLeaves[i]->SetMatrix(oLeavesMatrix);
        AEntityFactory::ms_pSingleton->AddEntity(m_apLeaves[i]);
    }

    m_pState = new AEntityStateComponent(this);

    if (!m_pCollision) {
        ACollisionModelSet *pMeshes = m_apHeads[0]->m_pModelInstance->m_pModel->m_pCollision;
        m_apMeshes[0] = new ACollisionModelInstance();
        m_apMeshes[0]->Create(pMeshes, m_apHeads[0]->m_pModelInstance->m_pSceneObject);
        pMeshes = m_apHeads[1]->m_pModelInstance->m_pModel->m_pCollision;
        m_apMeshes[1] = new ACollisionModelInstance();
        m_apMeshes[1]->Create(pMeshes, m_apHeads[1]->m_pModelInstance->m_pSceneObject);
        pMeshes = m_apHeads[2]->m_pModelInstance->m_pModel->m_pCollision;
        m_apMeshes[2] = new ACollisionModelInstance();
        m_apMeshes[2]->Create(pMeshes, m_apHeads[2]->m_pModelInstance->m_pSceneObject);
        m_pCollision = new ACollisionObject(this, 1, 0);
        m_pCollision->SetHalfSize(s_avHeadSizes[0]);
        m_pCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
        m_pCollision->m_iGroups = CollisionMask_Solid;
        m_pCollision->m_pModelInstance = m_apMeshes[0];
    }
    m_iCollisionMask = CollisionMask_Props;

    // The original hides the first head's effects each time.
    m_oHeadFX1.Initialize("CabbageHead1.trb", m_apHeads[0]);
    m_oHeadFX1.SetVisible(TFALSE);
    m_oHeadFX2.Initialize("CabbageHead2.trb", m_apHeads[1]);
    m_oHeadFX1.SetVisible(TFALSE);
    m_oHeadFX3.Initialize("CabbageHead3.trb", m_apHeads[2]);
    m_oHeadFX1.SetVisible(TFALSE);
    m_oVomitFX.Initialize("Chr_SCabbage_OozeVomit");
    SelectHead(0);
    TVector4 vHalfSize(5.0f, 5.0f, 5.0f, 1.0f);
    SetBBox(vHalfSize);
    SetState(STATE_Idle);
}

void ASavageCabbage::PostCreate()
{
    m_aiTentacleNodes[0] = m_pRoots->m_pModelInstance->GetNode("ch_locatorl");
    m_aiTentacleNodes[1] = m_pRoots->m_pModelInstance->GetNode("ch_locatorm");
    m_aiTentacleNodes[2] = m_pRoots->m_pModelInstance->GetNode("ch_locatorr");
    for (TINT i = 0; i < NUM_TENTACLES; i++) {
        m_apTentacles[i] = new ASavageCabbageTentacle(this);
        m_apTentacles[i]->CreateTentacle(m_oTentacle.m_iSmallCount);
        m_apTentacles[i]->PostCreate();
        AEntityFactory::ms_pSingleton->AddEntity(m_apTentacles[i]);
    }
    AProjectileManager::GetSingleton()->InitPool(PROJECTILETYPE_SavageCabbage, 5);
    AProjectileManager::GetSingleton()->InitPool(PROJECTILETYPE_SavageCabbageOoze, 5);
}

void ASavageCabbage::UpdateTentacles()
{
    for (TINT i = 0; i < NUM_TENTACLES; i++) {
        TMatrix44 oMatrix;
        m_pRoots->m_pModelInstance->GetBoneMatrix(m_aiTentacleNodes[i], &oMatrix);
        oMatrix.RotateY2(g_fPi);
        m_apTentacles[i]->SetTransform(oMatrix);
    }
}

TINT ASavageCabbage::GetNumDeadTentacles()
{
    TINT iCount = 0;
    for (TINT i = 0; i < NUM_TENTACLES; i++) {
        if (m_apTentacles[i]->m_iEntityState == ASavageCabbageTentacle::STATE_Dead)
            iCount++;
    }
    return iCount;
}

TINT ASavageCabbage::GetRandomTentacle(TINT a_iExcept)
{
    TINT iCount = 0;
    for (TINT i = 0; i < NUM_TENTACLES; i++) {
        if (m_apTentacles[i]->m_iEntityState == ASavageCabbageTentacle::STATE_Dead)
            iCount++;
    }
    TINT iAlive = NUM_TENTACLES - iCount;
    if (a_iExcept != -1)
        iAlive--;
    TINT iRandom = ARandom::GetSingleton()->m_oRandom.GetInt(iAlive);
    TINT iIndex;
    TINT i;
    for (i = 0, iIndex = 0; i < NUM_TENTACLES; i++) {
        if (i != a_iExcept && m_apTentacles[i]->m_iEntityState != ASavageCabbageTentacle::STATE_Dead) {
            if (iIndex == iRandom)
                return i;
            iIndex++;
        }
    }
    return -1;
}

void ASavageCabbage::OpenLeaves()
{
    SetState(STATE_Angry);
    for (TINT i = 0; i < NUM_LEAVES; i++)
        m_apLeaves[i]->OpenMore();
}

TBOOL ASavageCabbage::CanGrab()
{
    if (m_apTentacles[0]->IsAttacking() || m_apTentacles[1]->IsAttacking() || m_apTentacles[2]->IsAttacking())
        return TFALSE;
    APlayer *pEntry1 = APlayerManager::ms_pSingleton->GetPlayerAt(0);
    APlayer *pEntry2 = APlayerManager::ms_pSingleton->GetPlayerAt(1);
    if (!pEntry1 && !pEntry2)
        return TFALSE;
    APlayerEntity *pPlayer1 = pEntry1->m_pPlayer;
    APlayerEntity *pPlayer2 = TNULL;
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2)
        pPlayer2 = pEntry2->m_pPlayer;
    if (!pPlayer1->IsDead() && !pPlayer1->m_bInDeathZone)
        return TTRUE;
    if (pPlayer2 && !pPlayer2->IsDead() && !pPlayer2->m_bInDeathZone)
        return TTRUE;
    return TFALSE;
}

void ASavageCabbage::SelectHead(TINT a_iHead)
{
    for (TINT i = 0; i < NUM_HEADS; i++) {
        AModelInstance *pInstance = m_apHeads[i]->m_pModelInstance;
        if (i == a_iHead)
            pInstance->SetVisible(TTRUE);
        else
            pInstance->SetVisible(TFALSE);
    }
    m_iHead = a_iHead;
    switch (a_iHead) {
        case 0:
            m_oHeadFX1.SetVisible(TTRUE);
            m_oHeadFX2.SetVisible(TFALSE);
            m_oHeadFX3.SetVisible(TFALSE);
            break;
        case 1:
            m_oHeadFX1.SetVisible(TFALSE);
            m_oHeadFX2.SetVisible(TTRUE);
            m_oHeadFX3.SetVisible(TFALSE);
            break;
        case 2:
            m_oHeadFX1.SetVisible(TFALSE);
            m_oHeadFX2.SetVisible(TFALSE);
            m_oHeadFX3.SetVisible(TTRUE);
            m_apLeaves[0]->StopShaking();
            m_apLeaves[1]->StopShaking();
            m_apLeaves[2]->StopShaking();
            break;
    }
    m_pCollision->SetHalfSize(s_avHeadSizes[m_iHead]);
    m_pCollision->m_pModelInstance = m_apMeshes[m_iHead];
}

void ASavageCabbage::TurnToPlayer(TFLOAT a_fDeltaTime)
{
    APlayer *pEntry = APlayerManager::ms_pSingleton->GetPlayerAt(0);
    if (!pEntry)
        return;
    APlayerEntity *pPlayer = pEntry->m_pPlayer;
    if (pPlayer->IsDead() || pPlayer->m_bInDeathZone)
        return;

    TVector4 vToPlayer = pPlayer->GetPosition() - GetPosition();
    vToPlayer.y = 0.0f;
    vToPlayer.NormaliseXZ();
    TMatrix44 oMatrix;
    m_apHeads[m_iHead]->m_pModelInstance->GetMatrix(oMatrix);
    TFLOAT fDeadZone = 0.05f;
    TFLOAT fMaxSpeed = g_fHalfPi * 0.5f;
    TFLOAT fMinSpeed = 0.1f;
    TFLOAT fAcceleration = 3.0f;
    TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.Multiply(-1.0f);
    TFLOAT fAngle = TMath::AngleBetweenXZ(vForward, vToPlayer);
    if (TMath::Abs(fAngle) > 0.08f && m_fTurnSpeed < fMaxSpeed)
        m_fTurnSpeed += fAcceleration * a_fDeltaTime;
    else if (TMath::Abs(fAngle) <= 0.3f && m_fTurnSpeed > fMinSpeed)
        m_fTurnSpeed -= fAcceleration * a_fDeltaTime;
    if (m_fTurnSpeed < fMinSpeed)
        m_fTurnSpeed = fMinSpeed;
    if (m_fTurnSpeed > fMaxSpeed)
        m_fTurnSpeed = fMaxSpeed;
    if (fAngle > fDeadZone) {
        TFLOAT fTurn = g_fHalfPi * m_fTurnSpeed * a_fDeltaTime;
        if (fTurn > fAngle)
            fTurn = fAngle;
        oMatrix.RotateY(fTurn);
        m_apHeads[m_iHead]->m_pModelInstance->SetMatrix(oMatrix);
    } else if (fAngle < -fDeadZone) {
        TFLOAT fTurn = -g_fHalfPi * m_fTurnSpeed * a_fDeltaTime;
        if (fTurn < fAngle)
            fTurn = fAngle;
        oMatrix.RotateY(fTurn);
        m_apHeads[m_iHead]->m_pModelInstance->SetMatrix(oMatrix);
    } else {
        m_fTurnSpeed = 0.0f;
    }
}

void ASavageCabbage::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pState)
        m_pState->Tick(a_fDeltaTime);
    if (m_fNoHitTime > 0.0f)
        m_fNoHitTime -= a_fDeltaTime;
    m_oHeadFX1.Tick(a_fDeltaTime);
    m_oHeadFX2.Tick(a_fDeltaTime);
    m_oHeadFX3.Tick(a_fDeltaTime);
    ABaseEntity::Tick(a_fDeltaTime);
    if (!m_bConstructed)
        return;

    m_pRoots->Tick(a_fDeltaTime);
    m_apHeads[m_iHead]->Tick(a_fDeltaTime);
    if (GetState() != STATE_StartVomit && GetState() != STATE_Vomit && GetState() != STATE_EndVomit)
        TurnToPlayer(a_fDeltaTime);
    if (GetNumDeadTentacles() == NUM_TENTACLES)
        m_fNoTentacleTime += a_fDeltaTime;

    TBOOL bAllDead = APlayerManager::ms_pSingleton->m_bAllDead;
    if (!bAllDead && m_bAllDead == TTRUE) {
        // The players are back: from the start.
        SelectHead(0);
        m_iHits = 0;
        m_iStage = 0;
        SetState(STATE_Close);
        m_fWaitTime = 10.0f;
    } else {
        switch (m_iStage) {
            case 0:
                UpdateHead1(a_fDeltaTime);
                break;
            case 1:
                UpdateHead2(a_fDeltaTime);
                break;
            case 2:
                UpdateHead3(a_fDeltaTime);
                break;
        }
    }
    m_bAllDead = bAllDead;
    m_oVomitFX.Update(a_fDeltaTime);
    UpdateTentacles();
    Unk7F0F7388();
}

// Not a member: a member's own copy would leave its 1.0f in .rodata.
static inline void PlayAnimation(ASavageCabbage *a_pCabbage, TINT a_iAnimation, TFLOAT a_fBlend)
{
    TModelAnimInterface *pAnim = a_pCabbage->m_apHeads[a_pCabbage->m_iHead]->m_pModelInstance->m_pAnimInterface;
    pAnim->StopAllAnims(a_fBlend);
    const ASavageCabbage::HeadAnimations *pHeads = a_pCabbage->m_aAnimations;
    pAnim->AddAnim(pHeads[a_pCabbage->m_iHead].m_aiIDs[a_iAnimation], a_fBlend, 1.0f, 1.0f);
}

void ASavageCabbage::OnEnterState(TINT a_iState)
{
    switch (a_iState) {
        case STATE_AmusingIdle:
            PlayAnimation(this, ANIMATION_AmusingIdle, 0.1f);
            break;
        case STATE_Shake:
            m_apLeaves[0]->Shake();
            m_apLeaves[1]->Shake();
            m_apLeaves[2]->Shake();
            PlayAnimation(this, ANIMATION_AmusingIdle, 0.15f);
            break;
        case STATE_Close: {
            m_iNumSpitUps = 0;
            if (m_iStage != 2) {
                m_fNoTentacleTime = 0.0f;
                m_apLeaves[0]->Close();
                m_apLeaves[1]->Close();
                m_apLeaves[2]->Close();
                for (TINT i = 0; i < NUM_TENTACLES; i++)
                    m_apTentacles[i]->Recover();
                APlayerEntity *apPlayers[MAX_PLAYERS];
                APlayerManager::ms_pSingleton->GetCharacters(apPlayers);
                for (TINT i = 0; i < MAX_PLAYERS; i++) {
                    TVector4 vToPlayer = apPlayers[i]->GetPosition() - GetPosition();
                    TFLOAT fDistance = vToPlayer.MagnitudeXZ();
                    if (fDistance >= 6.5f && fDistance < 8.5f) {
                        AAttackMessage oMessage(AAttackMessage::ATTACK_Other, GetPosition(), 0, 5, TVector4::VEC_ZERO, 0);
                        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
                        apPlayers[i]->HandleEntityIO(this, oPacket);
                    } else if (fDistance < 6.5f) {
                        if (!m_apSwallowed[0]) {
                            m_apSwallowed[0] = apPlayers[i];
                            apPlayers[i]->SetPosition(s_avSwallowedPositions[0]);
                            apPlayers[i]->SetVisible(TFALSE);
                        } else if (!m_apSwallowed[1]) {
                            m_apSwallowed[1] = apPlayers[i];
                            apPlayers[i]->SetPosition(s_avSwallowedPositions[1]);
                            apPlayers[i]->SetVisible(TFALSE);
                        } else if (!m_apSwallowed[2]) {
                            m_apSwallowed[2] = apPlayers[i];
                            apPlayers[i]->SetPosition(s_avSwallowedPositions[2]);
                            apPlayers[i]->SetVisible(TFALSE);
                        } else if (!m_apSwallowed[3]) {
                            m_apSwallowed[3] = apPlayers[i];
                            apPlayers[i]->SetPosition(s_avSwallowedPositions[3]);
                            apPlayers[i]->SetVisible(TFALSE);
                        }
                    }
                }
                AFlythroughState *pState = new (g_apPoolBlocks[0]) AFlythroughState("GBCS-00");
                AGameStateController::ms_pSingleton->PushState(pState);
                m_bInvulnerable = TFALSE;
                m_fWaitTime = 10.0f;
            }
            if (!m_oVomitFX.IsFinished())
                m_oVomitFX.StopInstant();
            m_pCollision->m_iGroups = 0;
            break;
        }
        case STATE_Angry:
            PlayAnimation(this, ANIMATION_Angry, 0.1f);
            break;
        case STATE_StartGrab:
            m_iNumSpitUps = 0;
            if (m_pCaught) {
                m_apTentacles[GetRandomTentacle(-1)]->Attack(m_pCaught->m_pEntry, 0.0f);
                if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2) {
                    APlayerEntity *pPlayer1 = APlayerManager::ms_pSingleton->GetPlayerAt(0)->m_pPlayer;
                    APlayerEntity *pPlayer2 = APlayerManager::ms_pSingleton->GetPlayerAt(1)->m_pPlayer;
                    if (pPlayer2 != m_pCaught)
                        m_apTentacles[GetRandomTentacle(-1)]->Attack(pPlayer2->m_pEntry, 0.0f);
                    else if (pPlayer1 != pPlayer2)
                        m_apTentacles[GetRandomTentacle(-1)]->Attack(pPlayer1->m_pEntry, 0.0f);
                }
                m_pCaught = TNULL;
            } else {
                APlayer *pEntry1 = APlayerManager::ms_pSingleton->GetPlayerAt(0);
                if (!pEntry1) {
                    SetState(STATE_Angry);
                    break;
                }
                APlayer *pEntry2 = APlayerManager::ms_pSingleton->GetPlayerAt(1);
                APlayerEntity *pPlayer1 = pEntry1->m_pPlayer;
                APlayerEntity *pPlayer2 = TNULL;
                if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2)
                    pPlayer2 = pEntry2->m_pPlayer;
                if (pPlayer2 && !pPlayer2->IsDead() && !pPlayer2->m_bInDeathZone) {
                    if (pPlayer1->IsDead() == TTRUE || pPlayer1->m_bInDeathZone == 1) {
                        m_apTentacles[GetRandomTentacle(-1)]->Attack(pEntry2, 0.0f);
                    } else if (GetNumDeadTentacles() <= 1) {
                        TINT iTentacle = GetRandomTentacle(-1);
                        m_apTentacles[iTentacle]->Attack(pEntry1, 0.0f);
                        m_apTentacles[GetRandomTentacle(iTentacle)]->Attack(pEntry2, 0.75f);
                    } else {
                        TINT iTentacle = GetRandomTentacle(-1);
                        if (ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0)
                            m_apTentacles[iTentacle]->Attack(pEntry1, 0.0f);
                        else
                            m_apTentacles[iTentacle]->Attack(pEntry2, 0.0f);
                    }
                } else {
                    m_apTentacles[GetRandomTentacle(-1)]->Attack(pEntry1, 0.0f);
                }
            }
            // fall through
        case STATE_Idle:
            PlayAnimation(this, ANIMATION_Idle, 0.1f);
            break;
        case STATE_StartSpit:
            PlayAnimation(this, ANIMATION_Spit, 0.1f);
            break;
        case STATE_Spit: {
            APlayer *pEntry = APlayerManager::ms_pSingleton->GetPlayerAt(0);
            if (!pEntry) {
                SetState(STATE_Angry);
                break;
            }
            APlayerEntity *pPlayer;
            if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2 && ARandom::GetSingleton()->m_oRandom.GetInt(2) != 0)
                pPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(1)->m_pPlayer;
            else
                pPlayer = pEntry->m_pPlayer;
            TMatrix44 oMatrix;
            m_apHeads[1]->m_pModelInstance->GetBoneMatrix(m_iSpitNode, &oMatrix);
            TVector4 vFrom = oMatrix.GetTranslation();
            TVector4 vVelocity = pPlayer->GetMotor()->m_vVelocity;
            vVelocity.Multiply(0.05f);
            TVector4 vTarget = vVelocity + pPlayer->GetPosition();
            TFLOAT fTime = TVector4::DistanceXZ(vFrom, vTarget) / m_cvSpitDrop.GetFloat();
            TFLOAT fGravity = m_cvSpitMass.GetFloat() * 9.8f;
            TFLOAT fFall = fTime * 9.8f;
            TFLOAT fDrop = m_cvSpitAir.GetFloat() * fFall * fTime;
            vVelocity = vTarget - vFrom;
            vVelocity.NormaliseXZ();
            vVelocity.Multiply(m_cvSpitVelocity.GetFloat());
            vVelocity.y = (vTarget.y - vFrom.y - fDrop) / fTime;
            AGenericProjectile *pProjectile = (AGenericProjectile *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_SavageCabbageOoze);
            if (pProjectile) {
                pProjectile->SetPosition(vFrom);
                pProjectile->SetVelocity(vVelocity);
                pProjectile->SetAcceleration(TVector4(0.0f, fGravity, 0.0f, 1.0f));
                ((AProjectileSavageCabbage *)pProjectile)->m_fBlastRadius = m_fSpitRadius;
                pProjectile->Activate(this);
                pProjectile->m_uiProjectileFlags |= 3;
            }
            break;
        }
        case STATE_StartSpitUp:
            PlayAnimation(this, ANIMATION_SpitUp, 0.1f);
            break;
        case STATE_SpitUp: {
            APlayer *pEntry = APlayerManager::ms_pSingleton->GetPlayerAt(0);
            if (!pEntry) {
                SetState(STATE_Angry);
                break;
            }
            APlayerEntity *pPlayer;
            if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2 && ARandom::GetSingleton()->m_oRandom.GetInt(2) != 0)
                pPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(1)->m_pPlayer;
            else
                pPlayer = pEntry->m_pPlayer;
            TMatrix44 oMatrix;
            m_apHeads[1]->m_pModelInstance->GetBoneMatrix(m_iSpitNode, &oMatrix);
            TVector4 vFrom = oMatrix.GetTranslation();
            TVector4 vVelocity = pPlayer->GetMotor()->m_vVelocity;
            vVelocity.Multiply(0.05f);
            TVector4 vTarget = vVelocity + pPlayer->GetPosition();
            TFLOAT fTime = TVector4::DistanceXZ(vFrom, vTarget) / m_cvSpitUpDrop.GetFloat();
            TFLOAT fGravity = m_cvSpitUpMass.GetFloat() * 9.8f;
            TFLOAT fFall = fTime * 9.8f;
            TFLOAT fDrop = m_cvSpitUpAir.GetFloat() * fFall * fTime;
            vVelocity = vTarget - vFrom;
            vVelocity.NormaliseXZ();
            vVelocity.Multiply(m_cvSpitUpVelocity.GetFloat());
            vVelocity.y = (vTarget.y - vFrom.y - fDrop) / fTime;
            AGenericProjectile *pProjectile = (AGenericProjectile *)AProjectileManager::GetSingleton()->CreateProjectile(PROJECTILETYPE_SavageCabbage);
            if (pProjectile) {
                pProjectile->SetPosition(vFrom);
                pProjectile->SetVelocity(vVelocity);
                pProjectile->SetAcceleration(TVector4(0.0f, fGravity, 0.0f, 1.0f));
                ((AProjectileSavageCabbage *)pProjectile)->m_fBlastRadius = m_fSpitRadius;
                pProjectile->Activate(this);
                pProjectile->m_uiProjectileFlags |= 3;
            }
            break;
        }
        case STATE_StartVomit:
            PlayAnimation(this, ANIMATION_VomitStart, 0.1f);
            break;
        case STATE_Vomit: {
            TMatrix44 oMatrix;
            m_apHeads[2]->m_pModelInstance->GetBoneMatrix(m_iVomitNode, &oMatrix);
            TVector4 vRight;
            m_oVomitFX.TriggerEffect(oMatrix);
            PlayAnimation(this, ANIMATION_VomitLoop, 0.1f);
            m_apHeads[m_iHead]->m_pModelInstance->GetMatrix(oMatrix);
            m_vVomitStart = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
            m_vVomitStart.Multiply(-1.0f);
            if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2) {
                // From one player to the other.
                APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(1)->m_pPlayer;
                m_vVomitTarget = pPlayer->GetPosition() - GetPosition();
                m_vVomitTarget.NormaliseXZ();
                m_bVomitTwoPlayers = TTRUE;
                if (TMath::AngleBetweenXZ(m_vVomitStart, m_vVomitTarget) < g_fPi)
                    m_bVomitRight = TTRUE;
                else
                    m_bVomitRight = TFALSE;
            } else {
                vRight = m_oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
                m_bVomitTwoPlayers = TFALSE;
                TFLOAT fAngle = TMath::AngleBetweenXZ(m_vVomitStart, vRight);
                if (fAngle < g_fHalfPi) {
                    m_vVomitTarget = m_vVomitStart;
                    m_vVomitTarget.RotateY(TMath::Min(fAngle, m_cvVomitRange.GetFloat()));
                    m_bVomitRight = TTRUE;
                } else {
                    m_vVomitTarget = m_vVomitStart;
                    m_vVomitTarget.RotateY(-TMath::Min(fAngle - g_fHalfPi, m_cvVomitRange.GetFloat()));
                    m_bVomitRight = TFALSE;
                }
            }
            m_iVomitStep = 0;
            break;
        }
        case STATE_EndVomit:
            PlayAnimation(this, ANIMATION_VomitEnd, 0.1f);
            m_oVomitFX.Stop();
            break;
        case STATE_Flinch:
            PlayAnimation(this, ANIMATION_Flinch, 0.1f);
            break;
        case STATE_Munch:
            PlayAnimation(this, ANIMATION_Idle, 0.1f);
            m_apLeaves[0]->Munch();
            m_apLeaves[1]->Munch();
            m_apLeaves[2]->Munch();
            break;
        case STATE_SpitOut1:
            if (m_apSwallowed[0]) {
                m_apSwallowed[0]->SetVisible(TTRUE);
                m_apSwallowed[0]->SetPosition(s_vSpitOutPosition);
                TVector4 vVelocity(0.0f, 0.0f, -1.0f, 1.0f);
                vVelocity.Multiply(m_cvChewXZSpeed.GetFloat());
                vVelocity.y = -m_cvChewYSpeed.GetFloat();
                if (vVelocity.MagnitudeSq() > 0.0f)
                    m_apSwallowed[0]->GetMotor()->Launch(vVelocity, m_cvChewTime.GetFloat(), m_cvChewDecel.GetFloat(), TFALSE);
            }
            m_apSwallowed[0] = TNULL;
            break;
        case STATE_SpitOut2:
            if (m_apSwallowed[1]) {
                m_apSwallowed[1]->SetVisible(TTRUE);
                m_apSwallowed[1]->SetPosition(s_vSpitOutPosition);
                TVector4 vVelocity(0.0f, 0.0f, -1.0f, 1.0f);
                vVelocity.Multiply(m_cvChewXZSpeed.GetFloat());
                vVelocity.y = -m_cvChewYSpeed.GetFloat();
                if (vVelocity.MagnitudeSq() > 0.0f)
                    m_apSwallowed[1]->GetMotor()->Launch(vVelocity, m_cvChewTime.GetFloat(), m_cvChewDecel.GetFloat(), TFALSE);
            }
            m_apSwallowed[1] = TNULL;
            break;
        case STATE_SpitOut3:
            if (m_apSwallowed[2]) {
                m_apSwallowed[2]->SetVisible(TTRUE);
                m_apSwallowed[2]->SetPosition(s_vSpitOutPosition);
                TVector4 vVelocity(0.0f, 0.0f, -1.0f, 1.0f);
                vVelocity.Multiply(m_cvChewXZSpeed.GetFloat());
                vVelocity.y = -m_cvChewYSpeed.GetFloat();
                if (vVelocity.MagnitudeSq() > 0.0f)
                    m_apSwallowed[2]->GetMotor()->Launch(vVelocity, m_cvChewTime.GetFloat(), m_cvChewDecel.GetFloat(), TFALSE);
            }
            m_apSwallowed[2] = TNULL;
            break;
        case STATE_SpitOut4:
            if (m_apSwallowed[3]) {
                m_apSwallowed[3]->SetVisible(TTRUE);
                m_apSwallowed[3]->SetPosition(s_vSpitOutPosition);
                TVector4 vVelocity(0.0f, 0.0f, -1.0f, 1.0f);
                vVelocity.Multiply(m_cvChewXZSpeed.GetFloat());
                vVelocity.y = -m_cvChewYSpeed.GetFloat();
                if (vVelocity.MagnitudeSq() > 0.0f)
                    m_apSwallowed[3]->GetMotor()->Launch(vVelocity, m_cvChewTime.GetFloat(), m_cvChewDecel.GetFloat(), TFALSE);
            }
            m_apSwallowed[3] = TNULL;
            break;
        case STATE_Grab:
        case STATE_EndGrab:
        case STATE_EndSpit:
        case STATE_EndSpitUp:
        case STATE_NextHead:
            break;
    }
}

void ASavageCabbage::OnLeaveState(TINT a_iState)
{
    switch (a_iState) {
        case STATE_Idle:
            break;
        case STATE_Close:
            m_pCollision->m_iGroups = CollisionMask_Solid;
            break;
    }
}

void ASavageCabbage::UpdateHead1(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
        case STATE_Idle:
            if (m_fWaitTime > 0.0f) {
                m_fWaitTime -= a_fDeltaTime;
            } else if (GetNumDeadTentacles() == NUM_TENTACLES) {
                if (m_fNoTentacleTime > m_fResetTime)
                    SetState(STATE_Shake);
                else if (HasStateTimedOut())
                    SetState(STATE_AmusingIdle);
            } else if (HasStateTimedOut()) {
                if (CanGrab())
                    SetState(STATE_StartGrab);
                else
                    SetState(STATE_AmusingIdle);
            }
            break;
        case STATE_AmusingIdle:
            if (HasStateTimedOut()) {
                if (GetNumDeadTentacles() != NUM_TENTACLES && CanGrab())
                    SetState(STATE_StartGrab);
                else
                    SetState(STATE_Idle);
            }
            break;
        case STATE_Shake:
            if (HasStateTimedOut())
                SetState(STATE_Close);
            break;
        case STATE_Close:
            if (HasStateTimedOut()) {
                if (m_apSwallowed[0])
                    SetState(STATE_Munch);
                else
                    SetState(STATE_Idle);
            }
            break;
        case STATE_Angry:
            if (HasStateTimedOut())
                SetState(STATE_Idle);
            break;
        case STATE_StartGrab:
            if (HasStateTimedOut())
                SetState(STATE_Grab);
            break;
        case STATE_Grab:
            if (m_fStateTime > m_oTentacle.m_fDelay + m_oTentacle.m_iSmallCount * m_oTentacle.m_fInterval + m_oTentacle.m_fLargeAttackLength + 1.0f)
                SetState(STATE_EndGrab);
            break;
        case STATE_EndGrab:
            if (HasStateTimedOut())
                SetState(STATE_Idle);
            break;
        case STATE_Flinch:
            if (m_fNoTentacleTime > m_fResetTime)
                SetState(STATE_Shake);
            else if (HasStateTimedOut())
                SetState(STATE_Angry);
            break;
        case STATE_Munch:
        case STATE_SpitOut1:
        case STATE_SpitOut2:
        case STATE_SpitOut3:
            if (HasStateTimedOut())
                SetState(m_iEntityState + 1);
            break;
        case STATE_SpitOut4:
            if (HasStateTimedOut()) {
                m_apLeaves[0]->StopMunching();
                m_apLeaves[1]->StopMunching();
                m_apLeaves[2]->StopMunching();
                SetState(STATE_Idle);
            }
            break;
        case STATE_NextHead:
            if (HasStateTimedOut()) {
                AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L4-006"), 0);
                m_iStage++;
                SetState(STATE_Shake);
            }
            break;
    }
}

inline void ASavageCabbage::HitAllAround(TFLOAT a_fRadius)
{
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), a_fRadius, &uiCount, TNULL, TTRUE, 500, 0, TTRUE);
    AAttackMessage oMessage(AAttackMessage::ATTACK_Other, GetPosition(), 0, 5, TVector4::VEC_ZERO, 0);
    AEntityIOPacket oPacket;
    oPacket.m_iMessage = AEntityIOPacket::MESSAGE_EnemyAttack;
    oPacket.m_pData = &oMessage;
    for (TUINT32 i = 0; i < uiCount; i++)
        pResults[i].m_pEntity->HandleEntityIO(this, oPacket);
}

void ASavageCabbage::UpdateHead2(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
        case STATE_Idle:
            if (m_fWaitTime > 0.0f) {
                m_fWaitTime -= a_fDeltaTime;
            } else if (GetNumDeadTentacles() == NUM_TENTACLES) {
                if (m_fNoTentacleTime > m_fResetTime) {
                    SetState(STATE_Shake);
                } else if (HasStateTimedOut()) {
                    APlayer *pEntry = APlayerManager::ms_pSingleton->GetPlayerAt(0);
                    if (pEntry) {
                        APlayerEntity *pPlayer = pEntry->m_pPlayer;
                        if (pPlayer->IsDead() || pPlayer->m_bInDeathZone)
                            SetState(STATE_AmusingIdle);
                        else
                            SetState(STATE_StartSpit);
                    } else {
                        SetState(STATE_AmusingIdle);
                    }
                }
            } else if (HasStateTimedOut()) {
                SetState(STATE_AmusingIdle);
            }
            break;
        case STATE_AmusingIdle:
            if (HasStateTimedOut()) {
                if (GetNumDeadTentacles() == NUM_TENTACLES) {
                    SetState(STATE_Idle);
                } else if (m_iNumSpitUps > 0) {
                    if (CanGrabAfterSpitUp())
                        SetState(STATE_StartGrab);
                    else
                        SetState(STATE_Idle);
                } else {
                    APlayer *pEntry = APlayerManager::ms_pSingleton->GetPlayerAt(0);
                    if (pEntry) {
                        APlayerEntity *pPlayer = pEntry->m_pPlayer;
                        if (pPlayer->IsDead() || pPlayer->m_bInDeathZone)
                            SetState(STATE_Idle);
                        else
                            SetState(STATE_StartSpitUp);
                    } else {
                        SetState(STATE_Idle);
                    }
                }
            }
            break;
        case STATE_Shake:
            if (HasStateTimedOut())
                SetState(STATE_Close);
            break;
        case STATE_Close:
            if (HasStateTimedOut()) {
                if (m_apSwallowed[0])
                    SetState(STATE_Munch);
                else
                    SetState(STATE_Idle);
            }
            break;
        case STATE_Flinch:
            if (HasStateTimedOut())
                SetState(STATE_Angry);
            break;
        case STATE_Angry:
            if (HasStateTimedOut())
                SetState(STATE_Idle);
            break;
        case STATE_StartGrab:
            if (HasStateTimedOut())
                SetState(STATE_Grab);
            break;
        case STATE_Grab:
            if (m_fStateTime > m_oTentacle.m_fDelay + m_oTentacle.m_iSmallCount * m_oTentacle.m_fInterval + m_oTentacle.m_fLargeAttackLength + 1.0f)
                SetState(STATE_EndGrab);
            break;
        case STATE_EndGrab:
            if (HasStateTimedOut())
                SetState(STATE_Idle);
            break;
        case STATE_StartSpit:
            if (HasStateTimedOut())
                SetState(STATE_Spit);
            break;
        case STATE_Spit:
            if (HasStateTimedOut())
                SetState(STATE_EndSpit);
            break;
        case STATE_EndSpit:
            if (HasStateTimedOut()) {
                m_iNumSpits++;
                if (m_iNumSpits >= m_iSpitForwardCount) {
                    m_iNumSpits = 0;
                    SetState(STATE_Idle);
                } else {
                    SetState(STATE_StartSpit);
                }
            }
            break;
        case STATE_StartSpitUp:
            if (HasStateTimedOut())
                SetState(STATE_SpitUp);
            break;
        case STATE_SpitUp:
            if (HasStateTimedOut())
                SetState(STATE_EndSpitUp);
            break;
        case STATE_EndSpitUp:
            if (HasStateTimedOut()) {
                m_iNumSpits++;
                if (m_iNumSpits >= m_iSpitUpCount) {
                    m_iNumSpits = 0;
                    m_iNumSpitUps++;
                    SetState(STATE_Idle);
                } else {
                    SetState(STATE_StartSpitUp);
                }
            }
            break;
        case STATE_Munch:
        case STATE_SpitOut1:
        case STATE_SpitOut2:
        case STATE_SpitOut3:
            if (HasStateTimedOut())
                SetState(m_iEntityState + 1);
            break;
        case STATE_SpitOut4:
            if (HasStateTimedOut()) {
                m_apLeaves[0]->StopMunching();
                m_apLeaves[1]->StopMunching();
                m_apLeaves[2]->StopMunching();
                SetState(STATE_Idle);
            }
            break;
        case STATE_NextHead:
            if (HasStateTimedOut()) {
                AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L4-007"), 0);
                m_iStage++;
                HitAllAround(4.0f);
                m_bInvulnerable = TFALSE;
                SetState(STATE_Idle);
            }
            break;
    }
}

void ASavageCabbage::UpdateHead3(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_apHeads[2]->m_pModelInstance->GetBoneMatrix(m_iVomitNode, &oMatrix);
    m_oVomitFX.SetTransform(oMatrix);
    switch (m_iEntityState) {
        case STATE_Idle:
            if (HasStateTimedOut())
                SetState(STATE_AmusingIdle);
            break;
        case STATE_AmusingIdle:
            if (HasStateTimedOut()) {
                TVector4 vToPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(0)->m_pPlayer->GetPosition();
                vToPlayer.Substract(GetPosition());
                if (vToPlayer.MagnitudeXZ() < 10.0f)
                    SetState(STATE_StartVomit);
                else
                    SetState(STATE_StartSpit);
            }
            break;
        case STATE_StartVomit:
            if (HasStateTimedOut())
                SetState(STATE_Vomit);
            break;
        case STATE_Vomit:
            CheckVomitHits();
            if (UpdateVomit(a_fDeltaTime) == TTRUE)
                SetState(STATE_EndVomit);
            break;
        case STATE_EndVomit:
            if (HasStateTimedOut())
                SetState(STATE_Idle);
            break;
        case STATE_StartSpit:
            if (HasStateTimedOut())
                SetState(STATE_Spit);
            break;
        case STATE_Spit:
            if (HasStateTimedOut())
                SetState(STATE_EndSpit);
            break;
        case STATE_EndSpit:
            if (HasStateTimedOut()) {
                m_iNumSpits++;
                if (m_iNumSpits > 2) {
                    m_iNumSpits = 0;
                    SetState(STATE_Idle);
                } else {
                    SetState(STATE_StartSpit);
                }
            }
            break;
    }
}

void ASavageCabbage::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage != AEntityIOPacket::MESSAGE_PlayerAttack || m_iEntityState == STATE_NextHead)
        return;
    TBOOL bCanBeHit = GetNumDeadTentacles() == NUM_TENTACLES;
    if (bCanBeHit != TTRUE || m_fNoHitTime > 0.0f)
        return;
    m_fNoHitTime = 0.25f;
    const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
    if (!m_bInvulnerable)
        m_iHits += pMessage->m_iDamage;
    if (m_iHits >= m_aiHitPoints[m_iHead]) {
        if (m_iHead == 2) {
            AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L4-003"), 0);
        } else {
            SelectHead(m_iHead + 1);
            if (m_iHead != 2)
                m_bInvulnerable = TTRUE;
            if (m_iHead == 2) {
                AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L4-007"), 0);
                m_iStage++;
                HitAllAround(4.0f);
                SetState(STATE_Idle);
            } else {
                AGameEventManager::ms_pSingleton->DoEvent(TString8("A2L4-006"), 0);
                m_iStage++;
                SetState(STATE_Shake);
            }
            m_iHits = 0;
        }
    } else if (m_iHead == 2) {
        PlayAnimation(this, ANIMATION_VomitFlinch, 0.1f);
    } else if (m_iEntityState == STATE_Shake) {
        PlayAnimation(this, ANIMATION_Flinch, 0.1f);
    } else {
        SetState(STATE_Flinch);
    }
}

void ASavageCabbage::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    if (m_pCollision && m_pCollision->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        m_pCollision->SetMatrix(oMatrix);
    }
}

void ASavageCabbage::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
}

void ASavageCabbage::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    const TMatrix44 &rcMatrix = GetTransform();
    m_apHeads[m_iHead]->m_pModelInstance->SetPosition(a_rcPosition + TVector4::VEC_POSY);
    TVector4 vUp;
    vUp = rcMatrix.AsBasisVector3(BASISVECTOR_UP) * m_pCollision->m_vHalfSize.y;
    TVector4 vCenter = a_rcPosition - vUp;
    m_pCollision->SetCenter(vCenter);
}

TVector4 ASavageCabbage::GetBasePosition()
{
    if (m_pCollision)
        return m_pCollision->GetCenter();
    return ABaseEntity::GetBasePosition();
}

void ASavageCabbage::PreRenderUpdate()
{
    if (IsFlagged(AEntityFlags::FLAG_Moved))
        m_pRoots->SetTransform(m_oMatrix);
    if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
        m_pRoots->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pInstance = m_pRoots->m_pModelInstance;
        pInstance->SetVisible(IsFlagged(AEntityFlags::FLAG_Visible));
    }
}

TBOOL ASavageCabbage::UpdateVomit(TFLOAT a_fDeltaTime)
{
    TMatrix44 oMatrix;
    m_apHeads[m_iHead]->m_pModelInstance->GetMatrix(oMatrix);
    TFLOAT fDeadZone = 0.05f;
    TFLOAT fMaxSpeed = m_fVomitTurnSpeed * g_fHalfPi;
    TFLOAT fMinSpeed = 0.1f;
    TFLOAT fAcceleration = 3.0f;
    TVector4 vForward = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vForward.Multiply(-1.0f);
    TFLOAT fAngle = TMath::AngleBetweenXZ(vForward, m_vVomitTarget);
    if (TMath::Abs(fAngle) > 0.08f && m_fTurnSpeed < fMaxSpeed)
        m_fTurnSpeed += fAcceleration * a_fDeltaTime;
    else if (TMath::Abs(fAngle) <= 0.3f && m_fTurnSpeed > fMinSpeed)
        m_fTurnSpeed -= fAcceleration * a_fDeltaTime;
    if (m_fTurnSpeed < fMinSpeed)
        m_fTurnSpeed = fMinSpeed;
    if (m_fTurnSpeed > fMaxSpeed)
        m_fTurnSpeed = fMaxSpeed;
    if (fAngle > fDeadZone) {
        TFLOAT fTurn = g_fHalfPi * m_fTurnSpeed * a_fDeltaTime;
        if (fTurn > fAngle)
            fTurn = fAngle;
        oMatrix.RotateY(fTurn);
        m_apHeads[m_iHead]->m_pModelInstance->SetMatrix(oMatrix);
    } else if (fAngle < -fDeadZone) {
        TFLOAT fTurn = -g_fHalfPi * m_fTurnSpeed * a_fDeltaTime;
        if (fTurn < fAngle)
            fTurn = fAngle;
        oMatrix.RotateY(fTurn);
        m_apHeads[m_iHead]->m_pModelInstance->SetMatrix(oMatrix);
    } else {
        m_fTurnSpeed = 0.0f;
        switch (m_iVomitStep) {
            case 0:
                if (m_bVomitTwoPlayers) {
                    if (TMath::AngleBetweenXZ(m_vVomitTarget, m_vVomitStart) < g_fPi) {
                        m_vVomitTarget2 = m_vVomitTarget;
                        m_vVomitTarget = m_vVomitStart;
                        m_bVomitRight = TTRUE;
                    } else {
                        m_vVomitTarget2 = m_vVomitTarget;
                        m_vVomitTarget = m_vVomitStart;
                        m_bVomitRight = TFALSE;
                    }
                } else if (!m_bVomitRight) {
                    m_bVomitRight = TTRUE;
                    m_vVomitTarget = m_vVomitStart;
                    m_vVomitTarget.RotateY(m_cvVomitRange.GetFloat());
                } else {
                    m_bVomitRight = TFALSE;
                    m_vVomitTarget = m_vVomitStart;
                    m_vVomitTarget.RotateY(-m_cvVomitRange.GetFloat());
                }
                m_iVomitStep = 1;
                break;
            case 1:
                if (m_bVomitTwoPlayers) {
                    if (TMath::AngleBetweenXZ(m_vVomitStart, m_vVomitTarget2) < g_fPi) {
                        m_vVomitTarget = m_vVomitTarget2;
                        m_bVomitRight = TTRUE;
                    } else {
                        m_vVomitTarget = m_vVomitTarget2;
                        m_bVomitRight = TFALSE;
                    }
                } else {
                    if (!m_bVomitRight)
                        m_bVomitRight = TTRUE;
                    else
                        m_bVomitRight = TFALSE;
                    m_vVomitTarget = m_vVomitStart;
                }
                m_iVomitStep = 2;
                break;
            case 2:
                return TTRUE;
        }
    }
    return TFALSE;
}

void ASavageCabbage::CheckVomitHits()
{
    TMatrix44 oMatrix;
    m_apHeads[2]->m_pModelInstance->GetBoneMatrix(m_iVomitNode, &oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    vPosition.x = GetPosition().x;
    vPosition.z = GetPosition().z;
    vPosition.y += 1.0f;
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vPosition, m_cvVomitRadius.GetFloat(), &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    TVector4 vDirection = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    TFLOAT fTop = vPosition.y;
    TFLOAT fBottom = fTop - m_cvVomitHeight.GetFloat();
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (this == pEntity || !pEntity->GetCollisionObject() || !pEntity->GetCollisionObject()->IsInGroup(GetCollisionObject()->m_iGroups) ||
            !(pEntity->GetFlags() & AEntityFlags::FLAG_Player))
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
            TVector4 vToEntity = vCenter - vPosition;
            TFLOAT fDistance = vToEntity.MagnitudeXZ() - vHalfSize.MagnitudeXZ();
            if (fDistance > m_cvVomitRadius.GetFloat())
                continue;
            if (fTop < vCenter.y - vHalfSize.y - vHalfSize.y)
                continue;
            if (fBottom > vCenter.y)
                continue;
            vToEntity.NormaliseXZ();
            if (vDirection.x * vToEntity.x + vDirection.z * vToEntity.z >= m_cvVomitArc.GetFloat()) {
                AAttackMessage oMessage(AAttackMessage::ATTACK_Other, vPosition + vToEntity * fDistance, m_cvVomitDamage.GetInt(), m_cvVomitKnockback.GetInt(), vToEntity, 0);
                AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
                pEntity->HandleEntityIO(this, oPacket);
                break;
            }
        }
    }
}

TBOOL ASavageCabbage::CanGrabAfterSpitUp()
{
    if (GetNumDeadTentacles() == NUM_TENTACLES)
        return TFALSE;
    APlayer *pEntry = APlayerManager::ms_pSingleton->GetPlayerAt(0);
    if (!pEntry)
        return TFALSE;
    APlayerEntity *pPlayer1 = pEntry->m_pPlayer;
    APlayerEntity *pPlayer2 = TNULL;
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2)
        pPlayer2 = APlayerManager::ms_pSingleton->GetPlayerAt(1)->m_pPlayer;
    if (pPlayer2 && !pPlayer2->IsDead() && !pPlayer2->m_bInDeathZone) {
        if (pPlayer1->IsDead() != TTRUE && pPlayer1->m_bInDeathZone != 1 && pPlayer1->GetMotor()->IsOnGround(g_fOnGroundTime) &&
            pPlayer1->GetMotor()->m_iState == 1)
            return TTRUE;
        if (pPlayer2->GetMotor()->IsOnGround(g_fOnGroundTime) && pPlayer2->GetMotor()->m_iState == 1)
            return TTRUE;
    } else {
        if (!pPlayer1->IsDead() && !pPlayer1->m_bInDeathZone && pPlayer1->GetMotor()->IsOnGround(g_fOnGroundTime) &&
            pPlayer1->GetMotor()->m_iState == 1)
            return TTRUE;
    }
    return TFALSE;
}

void ASavageCabbage::Catch(APlayerEntity *a_pPlayer)
{
    if (m_pCaught || m_iEntityState == STATE_StartGrab || m_iEntityState == STATE_Grab || m_iEntityState == STATE_EndGrab)
        return;
    if (a_pPlayer->IsDead() == TTRUE || a_pPlayer->m_bInDeathZone == 1)
        return;
    if (!a_pPlayer->GetMotor()->IsOnGround(g_fOnGroundTime) || a_pPlayer->GetMotor()->m_iState != 1)
        return;
    if (GetNumDeadTentacles() == NUM_TENTACLES)
        return;
    m_iNumSpits = 0;
    m_pCaught = a_pPlayer;
    SetState(STATE_StartGrab);
}

void ASavageCabbage::Unk7F0F7388() {}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASavageCabbage_Stripped()
{
    return -1.0f;
}
