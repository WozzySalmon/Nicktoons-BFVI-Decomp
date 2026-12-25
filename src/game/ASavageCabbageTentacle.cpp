// Unit 0x7F0F8280-0x7F0FB9F4: ASavageCabbageTentacle, the tentacles of the
// savage cabbage (a boss).
// A copy of the table of AShadowGroundFunctor is here too.
#pragma implementation "AShadowGroundFunctor.h"

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TSkeleton.h"
#include "game/AAttackMessage.h"
#include "game/ACamera.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/ASavageCabbage.h"
#include "game/ASavageCabbageTentacle.h"
#include "game/AStaticCVars.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AShadowGroundFunctor.h"
#include "game/AEntityFlags.h"
#include "game/APlayer.h"
#include "game/ACameraManager.h"
#include "game/AEntityHash.h"
#include "toshi/TMathConstants.h"
#include "game/ACollisionMasks.h"

extern "C" TFLOAT tanf(TFLOAT a_fValue); // tan

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

TDEFINE_CLASS_NORUNTIME(ASavageCabbageTentacle, ABaseEntity, 0x10000, 1);

static inline const ASavageCabbage::TentacleSettings &GetSettings(ASavageCabbage *a_pCabbage) { return a_pCabbage->m_oTentacle; }

ASavageCabbageTentacle::ASavageCabbageTentacle(ASavageCabbage *a_pOwner)
    : m_pOwner(a_pOwner), m_pModel(TNULL), m_oFX(a_pOwner), m_pLargeTip(TNULL), m_pCollision(TNULL), m_bLargeTip(TFALSE), m_iHits(0),
      m_oLargeTipFX(a_pOwner), m_pSmallCollision(TNULL), m_pTarget(TNULL), m_vLastTarget(0.0f, 0.0f, 0.0f, 1.0f), m_fStepTime(0.0f)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    TVector4 vHalfSize(10.0f, 5.0f, 10.0f, 1.0f);
    SetBBox(vHalfSize);
    SetVisible(TTRUE);
    for (TINT i = 0; i < MAX_SMALL_TIPS; i++) {
        m_apSmallTips[i] = TNULL;
        m_abSmallTips[i] = TFALSE;
        m_apSmallTipFX[i] = new AModelFXBreakpointComponent(m_pOwner);
    }
    const ASavageCabbage::TentacleSettings &rcSettings = a_pOwner->m_oTentacle;
    AStaticCVars::cvCabbageTentaclePredictionLow.m_fValue = rcSettings.m_fPredictionLow;
    AStaticCVars::cvCabbageTentaclePredictionHigh.m_fValue = rcSettings.m_fPredictionHigh;
}

ASavageCabbageTentacle::~ASavageCabbageTentacle()
{
    delete m_pModel;
    delete m_pLargeTip;
    AModelFactory::ms_pSingleton->DestroyInstance(m_pLargeShadow);
    for (TINT i = 0; i < MAX_SMALL_TIPS; i++) {
        delete m_apSmallTipFX[i];
        delete m_apSmallTips[i];
        AModelFactory::ms_pSingleton->DestroyInstance(m_apSmallShadows[i]);
    }
    if (m_pCollision) {
        delete m_pCollision->m_pModelInstance;
        delete m_pCollision;
    }
    if (m_pSmallCollision) {
        delete m_pSmallCollision->m_pModelInstance;
        delete m_pSmallCollision;
    }
}

void ASavageCabbageTentacle::CreateTentacle(TINT a_iNumSmallTips)
{
    m_iNumSmallTips = a_iNumSmallTips;
    ABaseEntity::Create();

    m_pModel = new AEntityModelComponent(this, "Tentacle.trb");
    m_oFX.Initialize("Tentacle.trb", m_pModel);
    TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pAnimInterface;
    m_aiAnimations[STATE_Idle] = pAnim->GetAnimID("idle_t");
    m_aiAnimations[STATE_StartAttack] = pAnim->GetAnimID("attackstart_t");
    m_aiAnimations[STATE_Attack] = pAnim->GetAnimID("attackloop_t");
    m_aiAnimations[STATE_EndAttack] = pAnim->GetAnimID("attackend_t");
    m_aiAnimations[STATE_Dead] = pAnim->GetAnimID("death_t");
    m_aiAnimations[STATE_Recover] = pAnim->GetAnimID("attackend_t");

    m_pLargeTip = new AEntityModelComponent(this, "LargeTip.trb");
    m_oLargeTipFX.Initialize("LargeTip.trb", m_pLargeTip);
    TModelAnimInterface *pLargeAnim = m_pLargeTip->m_pModelInstance->m_pAnimInterface;
    m_aiLargeTipAnimations[TIP_StartAttack] = pLargeAnim->GetAnimID("attackstart_lgt");
    m_aiLargeTipAnimations[TIP_Attack] = pLargeAnim->GetAnimID("attackloop_lgt");
    m_aiLargeTipAnimations[TIP_EndAttack] = pLargeAnim->GetAnimID("attackend_lgt");
    m_aiLargeTipAnimations[TIP_Death] = pLargeAnim->GetAnimID("death_lgt");
    m_aiLargeTipAnimations[TIP_Recover] = pLargeAnim->GetAnimID("deathrecover_lgt");
    m_aiLargeTipAnimations[TIP_Flinch] = pLargeAnim->GetAnimID("flinch_lgt");
    m_pLargeTip->m_pModelInstance->SetVisible(TFALSE);
    m_oLargeTipFX.SetVisible(TFALSE);
    m_pLargeTip->SetTransform(TMatrix44::IDENTITY);

    for (TINT i = 0; i < m_iNumSmallTips; i++) {
        m_apSmallTips[i] = new AEntityModelComponent(this, "SmallTip.trb");
        m_apSmallTipFX[i]->Initialize("SmallTip.trb", m_apSmallTips[i]);
    }
    TModelAnimInterface *pSmallAnim = m_apSmallTips[0]->m_pModelInstance->m_pAnimInterface;
    m_aiSmallTipAnimations[TIP_StartAttack] = pSmallAnim->GetAnimID("attackstart_smt");
    m_aiSmallTipAnimations[TIP_Attack] = pSmallAnim->GetAnimID("attackloop_smt");
    m_aiSmallTipAnimations[TIP_EndAttack] = pSmallAnim->GetAnimID("attackend_smt");
    m_aiSmallTipAnimations[TIP_Death] = pSmallAnim->GetAnimID("death_smt");
    m_aiSmallTipAnimations[TIP_Recover] = pSmallAnim->GetAnimID("deathrecover_smt");
    for (TINT i = 0; i < m_iNumSmallTips; i++) {
        m_apSmallTips[i]->m_pModelInstance->SetVisible(TFALSE);
        m_apSmallTipFX[i]->SetVisible(TFALSE);
        m_apSmallTips[i]->SetTransform(TMatrix44::IDENTITY);
    }

    if (m_pCollision == TNULL) {
        m_pCollision = new ACollisionObject(this, 1, 0);
        m_pCollision->SetHalfSize(TVector4(0.75f, 3.0f, 0.75f, 1.0f));
        m_pCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
        m_pCollision->m_iGroups = 0;
    }
    if (m_pSmallCollision == TNULL) {
        m_pSmallCollision = new ACollisionObject(this, 1, 0);
        m_pSmallCollision->SetHalfSize(TVector4(0.45f, 1.5f, 0.45f, 1.0f));
        m_pSmallCollision->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
        m_pSmallCollision->m_iGroups = 0;
    }
    m_iCollisionMask = CollisionMask_Props;
    m_fAnimationOffset = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.75f, 1.75f);

    m_pLargeShadow = AModelFactory::ms_pSingleton->CreateInstance("data/common/Fx_Shadow.trb", TTRUE);
    SetScale(m_pLargeShadow, 5.0f);
    m_pLargeShadow->SetVisible(TFALSE);
    for (TINT i = 0; i < MAX_SMALL_TIPS; i++) {
        m_apSmallShadows[i] = AModelFactory::ms_pSingleton->CreateInstance("data/common/Fx_Shadow.trb", TTRUE);
        SetScale(m_apSmallShadows[i], 3.0f);
        m_apSmallShadows[i]->SetVisible(TFALSE);
    }
    SetState(STATE_Idle);
}

void ASavageCabbageTentacle::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack && m_iEntityState != STATE_Dead) {
        const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
        m_iHits += pMessage->m_iDamage;
        if (m_iHits >= m_pOwner->m_oTentacle.m_iHitPoints) {
            TModelAnimInterface *pAnim = m_pLargeTip->m_pModelInstance->m_pAnimInterface;
            TFLOAT fBlend = 0.25f;
            pAnim->StopAllAnims(fBlend);
            pAnim->AddAnim(m_aiLargeTipAnimations[TIP_Death], fBlend, 1.0f, 1.0f);
            m_iLargeTipState = TIP_Death;
            SetState(STATE_Dead);
            m_fStepTime = 0.0f;
            m_fShrinkTime = 0.75f;
            m_iStep = STEP_None;
            m_pCollision->m_iGroups = 0;
        } else {
            TModelAnimInterface *pAnim = m_pLargeTip->m_pModelInstance->m_pAnimInterface;
            TFLOAT fBlend = 0.25f;
            pAnim->StopAllAnims(fBlend);
            pAnim->AddAnim(m_aiLargeTipAnimations[TIP_Flinch], fBlend, 1.0f, 1.0f);
            m_iLargeTipState = TIP_Flinch;
        }
    }
}

void ASavageCabbageTentacle::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::SetMatrix(a_rcMatrix);
    if (m_pCollision) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        m_pCollision->SetMatrix(oMatrix);
    }
}

void ASavageCabbageTentacle::SetBBox(TVector4 a_vHalfSize)
{
    ABaseEntity::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
    if (m_pCollision)
        m_pCollision->SetHalfSize(a_vHalfSize);
}

void ASavageCabbageTentacle::SetPosition(const TVector4 &a_rcPosition)
{
    ABaseEntity::SetPosition(a_rcPosition);
    const TMatrix44 &rcMatrix = GetTransform();
    if (m_pCollision) {
        TVector4 vUp(rcMatrix.AsBasisVector3(BASISVECTOR_UP) * GetCollisionObject()->m_vHalfSize.y);
        TVector4 vCenter = a_rcPosition - vUp;
        m_pCollision->SetCenter(vCenter);
    }
}

TVector4 ASavageCabbageTentacle::GetBasePosition()
{
    if (m_pCollision)
        return m_pCollision->GetCenter();
    return ABaseEntity::GetBasePosition();
}

void ASavageCabbageTentacle::SetVisible(TBOOL a_bVisible)
{
    ABaseEntity::SetVisible(a_bVisible);
    if (m_pModel)
        m_pModel->m_pModelInstance->SetVisible(a_bVisible);
    m_oFX.SetVisible(a_bVisible);
}

void ASavageCabbageTentacle::PreRenderUpdate()
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High) {
        m_pModel->m_pModelInstance->SetVisible(TFALSE);
    } else {
        AModelInstance *pInstance = m_pModel->m_pModelInstance;
        pInstance->SetVisible(IsFlagged(AEntityFlags::FLAG_Visible));
    }
}

void ASavageCabbageTentacle::SetTransform(const TMatrix44 &a_rcMatrix)
{
    m_pModel->SetTransform(a_rcMatrix);
}

void ASavageCabbageTentacle::Tick(TFLOAT a_fDeltaTime)
{
    m_pModel->Tick(a_fDeltaTime);
    UpdateState(a_fDeltaTime);
    if (m_pTarget && m_pTarget->m_pPlayer)
        m_vLastTarget = m_pTarget->m_pPlayer->GetPosition();
    UpdateSmallTips(a_fDeltaTime);
    UpdateLargeTip(a_fDeltaTime);
    m_oFX.Tick(a_fDeltaTime);
    m_oLargeTipFX.Tick(a_fDeltaTime);
    for (TINT i = 0; i < MAX_SMALL_TIPS; i++)
        m_apSmallTipFX[i]->Tick(a_fDeltaTime);
    ABaseEntity::Tick(a_fDeltaTime);
}

void ASavageCabbageTentacle::Attack(APlayer *a_pTarget, TFLOAT a_fDelay)
{
    m_pTarget = a_pTarget;
    m_fStepTime = 0.0f;
    m_iNumSmallAttacks = 0;
    m_fAttackDelay = a_fDelay;
    SetState(STATE_StartAttack);
}

void ASavageCabbageTentacle::Recover()
{
    TModelAnimInterface *pAnim;
    if (m_iEntityState == STATE_Idle)
        return;
    SetState(STATE_Recover);
    m_iHits = 0;
    m_fShrinkTime = 0.75f;
    if (m_bLargeTip) {
        pAnim = m_pLargeTip->m_pModelInstance->m_pAnimInterface;
        TFLOAT fBlend = 0.15f;
        pAnim->StopAllAnims(fBlend);
        pAnim->AddAnim(m_aiLargeTipAnimations[TIP_Recover], fBlend, 1.0f, 1.0f);
        m_iLargeTipState = TIP_Recover;
        m_fLargeTipTime = 0.0f;
        m_pCollision->m_iGroups = 0;
    }
    for (TINT i = 0; i < m_iNumSmallTips; i++) {
        if (m_abSmallTips[i]) {
            pAnim = m_apSmallTips[i]->m_pModelInstance->m_pAnimInterface;
            TFLOAT fBlend = 0.15f;
            pAnim->StopAllAnims(fBlend);
            pAnim->AddAnim(m_aiSmallTipAnimations[TIP_Recover], fBlend, 1.0f, 1.0f);
            // The original stores the animation, not TIP_Recover.
            m_aiSmallTipStates[i] = m_aiSmallTipAnimations[TIP_Recover];
            m_afSmallTipTimes[i] = 0.0f;
        }
    }
}

void ASavageCabbageTentacle::OnEnterState(TINT a_iState)
{
    TModelAnimInterface *pAnim = m_pModel->m_pModelInstance->m_pAnimInterface;
    TFLOAT fBlend = 0.15f;
    pAnim->StopAllAnims(fBlend);
    TAnimation *pAnimation = pAnim->AddAnim(m_aiAnimations[a_iState], fBlend, 1.0f, 1.0f);
    if (a_iState == STATE_Idle) {
        pAnimation->UpdateTime(m_fAnimationOffset);
        m_fAnimationOffset = 0.0f;
    }
}

void ASavageCabbageTentacle::OnLeaveState(TINT a_iState) {}

void ASavageCabbageTentacle::UpdateState(TFLOAT a_fDeltaTime)
{
    switch (m_iEntityState) {
        case STATE_Idle:
            break;
        case STATE_StartAttack:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnimations[STATE_StartAttack])) {
                ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, m_pOwner->m_fShakePenetrate, 1.0f);
                SetState(STATE_Attack);
                m_iStep = STEP_Delay;
            }
            break;
        case STATE_Attack:
            m_fStepTime += a_fDeltaTime;
            switch (m_iStep) {
                case STEP_Delay:
                    if (m_fStepTime > m_pOwner->m_oTentacle.m_fDelay + m_fAttackDelay) {
                        m_iStep = STEP_Burst;
                        m_fStepTime = 0.0f;
                        m_vAttackPosition = PredictTarget(a_fDeltaTime);
                        m_iSmallTip = GetFreeSmallTip();
                        PlaceSmallShadow(m_iSmallTip, m_vAttackPosition);
                    }
                    break;
                case STEP_Burst:
                    if (m_fStepTime > m_pOwner->m_oTentacle.m_fBurstDelay) {
                        if (m_iNumSmallAttacks == m_iNumSmallTips) {
                            StartLargeTip();
                            m_iStep = STEP_LargeTip;
                            m_fStepTime = 0.0f;
                        } else {
                            StartSmallTip();
                            m_iStep = STEP_Interval;
                            m_fStepTime = 0.0f;
                        }
                    }
                    break;
                case STEP_Interval:
                    if (m_fStepTime > m_pOwner->m_oTentacle.m_fInterval) {
                        if (m_iNumSmallAttacks == m_iNumSmallTips) {
                            m_iStep = STEP_Burst;
                            m_fStepTime = 0.0f;
                            m_vAttackPosition = PredictTarget(a_fDeltaTime);
                            PlaceLargeShadow(m_vAttackPosition);
                        } else {
                            m_iStep = STEP_Burst;
                            m_fStepTime = 0.0f;
                            m_vAttackPosition = PredictTarget(a_fDeltaTime);
                            m_iSmallTip = GetFreeSmallTip();
                            PlaceSmallShadow(m_iSmallTip, m_vAttackPosition);
                        }
                    }
                    break;
                case STEP_LargeTip:
                    if (m_fStepTime > m_pOwner->m_oTentacle.m_fLargeAttackLength + 1.0f) {
                        SetState(STATE_EndAttack);
                        m_iStep = STEP_None;
                        m_fStepTime = 0.0f;
                    }
                    break;
            }
            break;
        case STATE_EndAttack:
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnimations[STATE_EndAttack]))
                SetState(STATE_Idle);
            break;
        case STATE_Recover: {
            m_fShrinkTime -= a_fDeltaTime;
            if (m_fShrinkTime < 0.0f)
                m_fShrinkTime = 0.0f;
            TFLOAT fScale = TMath::Lerp(1.0f, 0.5f, m_fShrinkTime / 0.75f);
            SetScale(m_pLargeTip->m_pModelInstance, fScale);
            if (GetTimeInState() >= m_pModel->m_pModelInstance->m_pAnimInterface->GetAnimationLength(m_aiAnimations[STATE_Recover]))
                SetState(STATE_Idle);
            break;
        }
        case STATE_Dead: {
            m_fShrinkTime -= a_fDeltaTime;
            if (m_fShrinkTime < 0.0f)
                m_fShrinkTime = 0.0f;
            TFLOAT fScale = TMath::Lerp(0.5f, 1.0f, m_fShrinkTime / 0.75f);
            SetScale(m_pLargeTip->m_pModelInstance, fScale);
            break;
        }
    }
}

TVector4 ASavageCabbageTentacle::PredictTarget(TFLOAT a_fDeltaTime)
{
    APlayerEntity *pPlayer = m_pTarget->m_pPlayer;
    if (!pPlayer)
        return m_vLastTarget;

    // The ground under the player.
    TVector4 vTarget = pPlayer->m_vRespawnPoint;
    TVector4 vPlayer = pPlayer->GetPosition();
    ACollisionRayHits oHits;
    TFLOAT fDistance = 20.0f;
    ACollisionObject *pGround = ACollisionManager2::GetSingleton()->CollideRay(vPlayer + TVector4::VEC_NEGY * 0.1f, TVector4::VEC_POSY, fDistance,
                                                                     &oHits, pPlayer->GetCollisionObject(), TNULL, 0, -0xB1, 0x27);
    if (pGround && pGround->m_iType == 0) {
        TVector4 vGround = vPlayer + TVector4::VEC_POSY * (fDistance - 0.1f);
        vGround.y -= 0.02f;
        vTarget = vGround;
    }

    TVector4 vVelocity = pPlayer->GetPosition() - m_vLastTarget;
    vVelocity.Multiply(1.0f / a_fDeltaTime);
    TFLOAT fLow = AStaticCVars::cvCabbageTentaclePredictionLow.GetFloat();
    TFLOAT fHigh = AStaticCVars::cvCabbageTentaclePredictionHigh.GetFloat();
    TFLOAT fRandom = (TFLOAT)ARandom::GetSingleton()->m_oRandom.GetInt(100) * 0.01f;
    vTarget.Add(vVelocity * ((fHigh - fLow) * fRandom + fLow));

    if (pPlayer->IsDead() || pPlayer->m_bInDeathZone || pPlayer->IsRecoilState(pPlayer->GetState()) || pPlayer->IsDead98State()) {
        // It can't be reached: anywhere near it.
        TVector4 vToTarget = vTarget - m_pOwner->GetPosition();
        TFLOAT fRange = vToTarget.Magnitude();
        vToTarget.NormaliseXZ();
        TVector4 vSide;
        vSide.CrossProduct(TVector4::VEC_NEGY, vToTarget);
        TFLOAT fSide = ARandom::GetSingleton()->m_oRandom.GetFloat();
        fSide = fSide * 2.0f - 1.0f;
        vSide.Multiply(fSide * 2.0f);
        TFLOAT fForward;
        if (fRange < 10.0f)
            fForward = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.0f, 2.0f);
        else if (fRange > 21.0f)
            fForward = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-2.0f, 0.0f);
        else
            fForward = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-2.0f, 2.0f);
        vTarget = vToTarget + vSide + vTarget;
    }
    const TVector4 &rcGround = pPlayer->m_vRespawnPoint;
    vTarget.y = rcGround.y;
    return vTarget;
}

void ASavageCabbageTentacle::StartSmallTip()
{
    m_abSmallTips[m_iSmallTip] = TTRUE;
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.RotateY2(g_fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.0f, 1.0f));
    oMatrix.SetTranslation(m_vAttackPosition);
    m_apSmallTips[m_iSmallTip]->SetTransform(oMatrix);
    m_apSmallTips[m_iSmallTip]->m_pModelInstance->SetVisible(TTRUE);
    m_apSmallTipFX[m_iSmallTip]->SetVisible(TTRUE);
    TVector4 vUp(oMatrix.AsBasisVector3(BASISVECTOR_UP) * m_pSmallCollision->m_vHalfSize.y);
    TVector4 vCenter = m_vAttackPosition - vUp;
    m_pSmallCollision->SetCenter(vCenter);
    TModelAnimInterface *pAnim = m_apSmallTips[m_iSmallTip]->m_pModelInstance->m_pAnimInterface;
    TFLOAT fBlend = 0.05f;
    pAnim->StopAllAnims(fBlend);
    pAnim->AddAnim(m_aiSmallTipAnimations[TIP_StartAttack], fBlend, 1.0f, 1.0f);
    m_aiSmallTipStates[m_iSmallTip] = TIP_StartAttack;
    m_afSmallTipTimes[m_iSmallTip] = 0.0f;
    m_iNumSmallAttacks++;
    ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, m_pOwner->m_fShakeSmall, 0.75f);
    CheckSmallTipHits(m_iSmallTip);
}

void ASavageCabbageTentacle::StartLargeTip()
{
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.RotateY2(g_fTwoPi * ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(0.0f, 1.0f));
    oMatrix.SetTranslation(m_vAttackPosition);
    SetMatrix(oMatrix);
    m_pLargeTip->SetTransform(oMatrix);
    m_pLargeTip->m_pModelInstance->SetVisible(TTRUE);
    m_oLargeTipFX.SetVisible(TTRUE);
    TVector4 vUp(oMatrix.AsBasisVector3(BASISVECTOR_UP) * m_pCollision->m_vHalfSize.y);
    TVector4 vCenter = m_vAttackPosition - vUp;
    m_pCollision->SetCenter(vCenter);
    TModelAnimInterface *pAnim = m_pLargeTip->m_pModelInstance->m_pAnimInterface;
    TFLOAT fBlend = 0.05f;
    pAnim->StopAllAnims(fBlend);
    pAnim->AddAnim(m_aiLargeTipAnimations[TIP_StartAttack], fBlend, 1.0f, 1.0f);
    m_bLargeTip = TTRUE;
    m_iLargeTipState = TIP_StartAttack;
    m_fLargeTipTime = 0.0f;
    ACameraManager::ms_pSingleton->GetCurrentCamera()->AddShake(2, m_pOwner->m_fShakeLarge, 1.0f);
    CheckLargeTipHits();
}

void ASavageCabbageTentacle::UpdateSmallTips(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < m_iNumSmallTips; i++) {
        m_apSmallTips[i]->Tick(a_fDeltaTime);
        if (!m_abSmallTips[i])
            continue;
        m_afSmallTipTimes[i] += a_fDeltaTime;
        TModelAnimInterface *pAnim = m_apSmallTips[i]->m_pModelInstance->m_pAnimInterface;
        switch (m_aiSmallTipStates[i]) {
            case TIP_StartAttack:
                CheckSmallTipHits(i);
                if (m_afSmallTipTimes[i] >= pAnim->GetAnimationLength(m_aiSmallTipAnimations[TIP_StartAttack])) {
                    m_afSmallTipTimes[i] = 0.0f;
                    TFLOAT fBlend = 0.25f;
                    pAnim->StopAllAnims(fBlend);
                    pAnim->AddAnim(m_aiSmallTipAnimations[TIP_Attack], fBlend, 1.0f, 1.0f);
                    m_aiSmallTipStates[i] = TIP_Attack;
                }
                break;
            case TIP_Attack: {
                const ASavageCabbage::TentacleSettings &rcSettings = m_pOwner->m_oTentacle;
                if (m_afSmallTipTimes[i] >= rcSettings.m_fSmallAttackLength - pAnim->GetAnimationLength(m_aiSmallTipAnimations[TIP_EndAttack])) {
                    m_afSmallTipTimes[i] = 0.0f;
                    TFLOAT fBlend = 0.25f;
                    pAnim->StopAllAnims(fBlend);
                    pAnim->AddAnim(m_aiSmallTipAnimations[TIP_EndAttack], fBlend, 1.0f, 1.0f);
                    m_aiSmallTipStates[i] = TIP_EndAttack;
                }
                break;
            }
            case TIP_EndAttack:
                if (m_afSmallTipTimes[i] >= pAnim->GetAnimationLength(m_aiSmallTipAnimations[TIP_EndAttack])) {
                    m_afSmallTipTimes[i] = 0.0f;
                    m_apSmallTips[i]->m_pModelInstance->SetVisible(TFALSE);
                    m_apSmallTipFX[i]->SetVisible(TFALSE);
                    m_apSmallShadows[i]->SetVisible(TFALSE);
                    m_abSmallTips[i] = TFALSE;
                }
                break;
            case TIP_Death:
                break;
            case TIP_Recover:
                if (m_afSmallTipTimes[i] >= pAnim->GetAnimationLength(m_aiSmallTipAnimations[TIP_Recover])) {
                    m_afSmallTipTimes[i] = 0.0f;
                    m_apSmallTips[i]->m_pModelInstance->SetVisible(TFALSE);
                    m_apSmallTipFX[i]->SetVisible(TFALSE);
                    m_apSmallShadows[i]->SetVisible(TFALSE);
                    m_abSmallTips[i] = TFALSE;
                }
                break;
        }
    }
}

void ASavageCabbageTentacle::UpdateLargeTip(TFLOAT a_fDeltaTime)
{
    m_pLargeTip->Tick(a_fDeltaTime);
    if (!m_bLargeTip)
        return;
    m_fLargeTipTime += a_fDeltaTime;
    TModelAnimInterface *pAnim = m_pLargeTip->m_pModelInstance->m_pAnimInterface;
    switch (m_iLargeTipState) {
        case TIP_StartAttack:
            CheckLargeTipHits();
            if (m_fLargeTipTime >= pAnim->GetAnimationLength(m_aiLargeTipAnimations[TIP_StartAttack])) {
                m_fLargeTipTime = 0.0f;
                TFLOAT fBlend = 0.25f;
                pAnim->StopAllAnims(fBlend);
                pAnim->AddAnim(m_aiLargeTipAnimations[TIP_Attack], fBlend, 1.0f, 1.0f);
                m_iLargeTipState = TIP_Attack;
                m_fLargeTipAttackTime = 0.0f;
                m_pCollision->m_iGroups = CollisionMask_Solid;
            }
            break;
        case TIP_Flinch:
            m_fLargeTipAttackTime += a_fDeltaTime;
            if (m_fLargeTipTime >= pAnim->GetAnimationLength(m_aiLargeTipAnimations[TIP_Flinch])) {
                m_fLargeTipTime = 0.0f;
                TFLOAT fBlend = 0.25f;
                pAnim->StopAllAnims(fBlend);
                pAnim->AddAnim(m_aiLargeTipAnimations[TIP_Attack], fBlend, 1.0f, 1.0f);
                m_iLargeTipState = TIP_Attack;
            }
            break;
        case TIP_Attack:
            m_fLargeTipAttackTime += a_fDeltaTime;
            if (IsLargeTipTouched() ||
                m_fLargeTipAttackTime >= GetSettings(m_pOwner).m_fLargeAttackLength - pAnim->GetAnimationLength(m_aiLargeTipAnimations[TIP_EndAttack])) {
                m_fLargeTipTime = 0.0f;
                m_fLargeTipAttackTime = 0.0f;
                TFLOAT fBlend = 0.25f;
                pAnim->StopAllAnims(fBlend);
                pAnim->AddAnim(m_aiLargeTipAnimations[TIP_EndAttack], fBlend, 1.0f, 1.0f);
                m_iLargeTipState = TIP_EndAttack;
                m_pCollision->m_iGroups = 0;
            }
            break;
        case TIP_EndAttack:
            if (m_fLargeTipTime >= pAnim->GetAnimationLength(m_aiLargeTipAnimations[TIP_EndAttack])) {
                m_fLargeTipTime = 0.0f;
                m_pLargeTip->m_pModelInstance->SetVisible(TFALSE);
                m_oLargeTipFX.SetVisible(TFALSE);
                m_pLargeShadow->SetVisible(TFALSE);
                m_bLargeTip = TFALSE;
            }
            break;
        case TIP_Death:
            if (m_fLargeTipTime >= pAnim->GetAnimationLength(m_aiLargeTipAnimations[TIP_Death])) {
                m_iLargeTipState = TIP_Recover;
                m_fLargeTipTime = 0.0f;
                m_pOwner->OpenLeaves();
            }
            break;
        case TIP_Recover:
            if (m_iEntityState == STATE_Dead)
                break;
            if (m_fLargeTipTime >= pAnim->GetAnimationLength(m_aiLargeTipAnimations[TIP_Recover])) {
                m_fLargeTipTime = 0.0f;
                m_pLargeTip->m_pModelInstance->SetVisible(TFALSE);
                m_oLargeTipFX.SetVisible(TFALSE);
                m_pLargeShadow->SetVisible(TFALSE);
                m_bLargeTip = TFALSE;
            }
            break;
    }
}

void ASavageCabbageTentacle::CheckSmallTipHits(TINT a_iTip)
{
    TMatrix44 oMatrix;
    m_apSmallTips[a_iTip]->m_pModelInstance->GetMatrix(oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    vPosition.y -= m_pSmallCollision->m_vHalfSize.y;
    m_pSmallCollision->m_iGroups = CollisionMask_Solid;
    TUINT32 uiCount = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vPosition, m_pSmallCollision->GetHalfSize().Magnitude(), &uiCount,
                                                                           TNULL, TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() && ((pEntity->GetFlags() & AEntityFlags::FLAG_Player) || pEntity->IsFlagged(AEntityFlags::FLAG_Enemy)) &&
            m_pSmallCollision->CollideAABB(pEntity->GetBasePosition(), pEntity->GetHalfSize(), pEntity->GetCollisionMask(), TNULL) == TTRUE) {
            TVector4 vDirection = pEntity->GetPosition() - vPosition;
            vDirection.y = 0.0f;
            vDirection.NormaliseXZ();
            const ASavageCabbage::TentacleSettings &rcSettings = m_pOwner->m_oTentacle;
            AAttackMessage oMessage(AAttackMessage::ATTACK_Other, pEntity->GetPosition(), rcSettings.m_iSmallDamage, rcSettings.m_iSmallKnockback, vDirection, 0);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
            pEntity->HandleEntityIO(this, oPacket);
        }
    }
    m_pSmallCollision->m_iGroups = 0;
}

void ASavageCabbageTentacle::CheckLargeTipHits()
{
    TMatrix44 oMatrix;
    m_pLargeTip->m_pModelInstance->GetMatrix(oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    vPosition.y -= m_pCollision->m_vHalfSize.y;
    m_pCollision->m_iGroups = CollisionMask_Solid;
    TUINT32 uiCount = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vPosition, m_pCollision->GetHalfSize().Magnitude(), &uiCount,
                                                                           TNULL, TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() && ((pEntity->GetFlags() & AEntityFlags::FLAG_Player) || pEntity->IsFlagged(AEntityFlags::FLAG_Enemy)) &&
            m_pCollision->CollideAABB(pEntity->GetBasePosition(), pEntity->GetHalfSize(), pEntity->GetCollisionMask(), TNULL) == TTRUE) {
            TVector4 vDirection = pEntity->GetPosition() - vPosition;
            vDirection.y = 0.0f;
            vDirection.NormaliseXZ();
            const ASavageCabbage::TentacleSettings &rcSettings = m_pOwner->m_oTentacle;
            AAttackMessage oMessage(AAttackMessage::ATTACK_Other, pEntity->GetPosition(), rcSettings.m_iLargeDamage, rcSettings.m_iLargeKnockback, vDirection, 0);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EnemyAttack, &oMessage);
            pEntity->HandleEntityIO(this, oPacket);
        }
    }
    m_pCollision->m_iGroups = 0;
}

TBOOL ASavageCabbageTentacle::IsLargeTipTouched()
{
    TMatrix44 oMatrix;
    m_pLargeTip->m_pModelInstance->GetMatrix(oMatrix);
    TVector4 vPosition = oMatrix.GetTranslation();
    const TVector4 &rcHalfSize = m_pCollision->GetHalfSize();
    vPosition.y -= rcHalfSize.y;
    TUINT32 uiCount = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(vPosition, rcHalfSize.Magnitude(), &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = GetHashResult(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() && ((pEntity->GetFlags() & AEntityFlags::FLAG_Player) || pEntity->IsFlagged(AEntityFlags::FLAG_Enemy)) &&
            m_pCollision->CollideAABB(pEntity->GetBasePosition(), pEntity->GetHalfSize() - TVector4(0.1f, 0.1f, 0.1f, 1.0f),
                                      pEntity->GetCollisionMask(), TNULL) == TTRUE)
            return TTRUE;
    }
    return TFALSE;
}

void ASavageCabbageTentacle::PlaceLargeShadow(const TVector4 &a_rcPosition)
{
    m_pLargeShadow->SetVisible(TTRUE);
    AShadowGroundFunctor oFunctor;
    ACollisionRayHits oHits;
    TFLOAT fDistance = 20.0f;
    ACollisionObject *pGround = ACollisionManager2::GetSingleton()->CollideRay(a_rcPosition + TVector4::VEC_NEGY * 0.1f, TVector4::VEC_POSY, fDistance,
                                                                     &oHits, m_pCollision, &oFunctor, 0, -0xB1, 4);
    if (pGround) {
        TVector4 vNormal = TVector4::VEC_NEGY;
        if (pGround->m_iType == 0)
            vNormal = TVector4::VEC_NEGY;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.SetTranslation(a_rcPosition);
        vNormal.ClampLengthXZ(vNormal.y * tanf(g_fHalfPi - DegToRad(50.0f)));
        vNormal.Normalise();
        oMatrix.LookAtDirection(vNormal, TVector4::VEC_NEGY);
        oMatrix.RotateX2(-g_fHalfPi);
        m_pLargeShadow->SetMatrix(oMatrix);
        TVector4 vPosition = a_rcPosition + TVector4::VEC_POSY * (fDistance - 0.1f);
        vPosition.y += -0.02f;
        m_pLargeShadow->SetPosition(vPosition);
    } else {
        m_pLargeShadow->SetVisible(TFALSE);
    }
}

void ASavageCabbageTentacle::PlaceSmallShadow(TINT a_iTip, const TVector4 &a_rcPosition)
{
    m_apSmallShadows[a_iTip]->SetVisible(TTRUE);
    AShadowGroundFunctor oFunctor;
    ACollisionRayHits oHits;
    TFLOAT fDistance = 20.0f;
    ACollisionObject *pGround = ACollisionManager2::GetSingleton()->CollideRay(a_rcPosition + TVector4::VEC_NEGY * 0.1f, TVector4::VEC_POSY, fDistance,
                                                                     &oHits, m_pCollision, &oFunctor, 0, -0xB1, 4);
    if (pGround) {
        TVector4 vNormal = TVector4::VEC_NEGY;
        if (pGround->m_iType == 0)
            vNormal = TVector4::VEC_NEGY;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.SetTranslation(a_rcPosition);
        vNormal.ClampLengthXZ(vNormal.y * tanf(g_fHalfPi - DegToRad(50.0f)));
        vNormal.Normalise();
        oMatrix.LookAtDirection(vNormal, TVector4::VEC_NEGY);
        oMatrix.RotateX2(-g_fHalfPi);
        m_apSmallShadows[a_iTip]->SetMatrix(oMatrix);
        TVector4 vPosition = a_rcPosition + TVector4::VEC_POSY * (fDistance - 0.1f);
        vPosition.y += -0.02f;
        m_apSmallShadows[a_iTip]->SetPosition(vPosition);
    } else {
        m_apSmallShadows[a_iTip]->SetVisible(TFALSE);
    }
}

TINT ASavageCabbageTentacle::GetFreeSmallTip() const
{
    TINT iIndex = -1;
    for (TINT i = 0; i < m_iNumSmallTips; i++) {
        if (!m_abSmallTips[i]) {
            iIndex = i;
            break;
        }
    }
    return iIndex;
}

TBOOL ASavageCabbageTentacle::IsAttacking() const
{
    TINT iState = m_iEntityState;
    return iState >= STATE_StartAttack && iState <= STATE_EndAttack;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ASavageCabbageTentacle_Stripped()
{
    return -1.0f;
}
