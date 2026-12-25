// Unit 0x7F123C34-0x7F1266BC: APropPlatform, a platform that moves, sinks and
// breaks.
// A copy of the table of APropExplosionFilter is here too.
#pragma implementation "APropExplosionFilter.h"
#pragma implementation "AWaypointData.h"

#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACharEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AEntityTouch.h"
#include "game/AProjectileDebris.h"
#include "game/AProjectileManager.h"
#include "game/APropPlatform.h"
#include "game/APropExplosionFilter.h"
#include "game/AEntityParams.h"
#include "game/AAttackMessage.h"
#include "game/ABounceMatComponent.h"
#include "game/AEntityHash.h"
#include "game/AWaypointData.h"
#include "game/APlatformManager.h"
#include "toshi/TSkeleton.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"

APlatformManager *g_pPlatformManager = TNULL;

TVector4 RandomVelocity(TINT a_iMinDivisor, TFLOAT a_fSpeed, TFLOAT a_fLift, TINT a_iMaxDivisor) __asm__("RandomVelocity__Fiffi");
TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf"); // the sine

extern const TFLOAT g_fGroundCos;
extern const TFLOAT g_fTwoPi;
extern const TFLOAT g_fEpsilon;

APlatformManager::APlatformManager()
{
    g_pPlatformManager = this;
}

APlatformManager::~APlatformManager()
{
    T2SList<Group>::Iterator it = m_oGroups.Begin();
    T2SList<Group>::Iterator itEnd = m_oGroups.End();
    for (; it != itEnd; it++)
        it->m_oPlatforms.DeleteAll();
    m_oGroups.DeleteAll();
    g_pPlatformManager = TNULL;
}

void APlatformManager::AddPlatform(APropPlatform *a_pPlatform, AWaypointDataPath *a_pPath)
{
    T2SList<Group>::Iterator it = m_oGroups.Begin();
    T2SList<Group>::Iterator itEnd = m_oGroups.End();
    for (; it != itEnd; it++) {
        if (it->m_pPath == a_pPath) {
            Entry *pEntry = new Entry(a_pPlatform);
            it->m_oPlatforms.PushBack(pEntry);
            return;
        }
    }
    Group *pGroup = new Group(a_pPath);
    pGroup->m_oPlatforms.PushBack(new Entry(a_pPlatform));
    m_oGroups.PushBack(pGroup);
}

void APlatformManager::Update()
{
    T2SList<Group>::Iterator it = m_oGroups.Begin();
    T2SList<Group>::Iterator itEnd = m_oGroups.End();
    for (; it != itEnd; it++) {
        TBOOL bNear = TFALSE;
        T2SList<Entry>::Iterator itEntry = it->m_oPlatforms.Begin();
        T2SList<Entry>::Iterator itEntryEnd = it->m_oPlatforms.End();
        for (; itEntry != itEntryEnd; itEntry++) {
            if (!itEntry->m_pPlatform->IsFlagged(AEntityFlags::LOD_Low)) {
                bNear = TTRUE;
                break;
            }
        }
        for (itEntry = it->m_oPlatforms.Begin(); itEntry != itEntryEnd; itEntry++) {
            APropPlatform *pPlatform = itEntry->m_pPlatform;
            if (bNear)
                pPlatform->m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
            else
                pPlatform->m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
        }
    }
}

TDEFINE_CLASS(APropPlatform, AProp, 0x0, 16);

APropPlatform::APropPlatform()
    : m_uiPlatformFlags(PLATFORMFLAG_Mat | PLATFORMFLAG_Oscillate | PLATFORMFLAG_Reverse), m_iAnimIdle(-1), m_pAnimation(TNULL), m_fSpeed(0.3f),
      m_fProgress(0.0f), m_pPath(TNULL), m_iStartPoint(-1), m_fWaitTime(0.0f), m_fLongest(0.0f), m_fSpeedScale(0.0f), m_iPoint(-1),
      m_ePlatformState(PLATFORMSTATE_Moving), m_vVelocity(TVector4::VEC_ZERO), m_iAnimTouch(-1), m_fTouchTimer(0.0f), m_fDistance(0.0f),
      m_fAccelDown(20.0f), m_fAccelUp(1.0f), m_fDampening(0.2f), m_iHitPoints(-1), m_fDamageRadius(0.0f), m_iDamage(0), m_iRecoil(0),
      m_fAngularSpeed(0.0f)
{
    m_pMat = new ABounceMatComponent(this);
    for (TINT i = 0; i < 2; i++)
        m_aiNext[i] = -1;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Platform;
}

APropPlatform::~APropPlatform()
{
    delete m_pMat;
}

void APropPlatform::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    TBOOL bValue;
    m_pMat->FindAnimations();
    a_pProperties->GetValue(&m_fSpeed, "Speed");
    a_pProperties->GetValue(&m_fDistance, "Distance");
    a_pProperties->GetValue(&m_fAccelDown, "AccelDown");
    a_pProperties->GetValue(&m_fAccelUp, "AccelUp");
    a_pProperties->GetBoolValue(&bValue, "Linear");
    SetPlatformFlag(PLATFORMFLAG_Linear, bValue);
    a_pProperties->GetBoolValue(&bValue, "Continuous");
    SetPlatformFlag(PLATFORMFLAG_Continuous, bValue);
    a_pProperties->GetBoolValue(&bValue, "Reset");
    SetPlatformFlag(PLATFORMFLAG_Reset, bValue);
    a_pProperties->GetBoolValue(&bValue, "Reverse");
    SetPlatformFlag(PLATFORMFLAG_Reverse, bValue);
    a_pProperties->GetBoolValue(&bValue, "RotateYOnly");
    SetPlatformFlag(PLATFORMFLAG_RotateYOnly, bValue);
    a_pProperties->GetBoolValue(&bValue, "LockAllAxis");
    SetPlatformFlag(PLATFORMFLAG_LockAllAxis, bValue);
    bValue = TTRUE;
    a_pProperties->GetBoolValue(&bValue, "LinearSpeed");
    SetPlatformFlag(PLATFORMFLAG_LinearSpeed, bValue);
    a_pProperties->GetBoolValue(&bValue, "DamageOnTouch");
    SetPlatformFlag(PLATFORMFLAG_DamageOnTouch, bValue);
    a_pProperties->GetBoolValue(&bValue, "UnbalancePlayers");
    SetPlatformFlag(PLATFORMFLAG_UnbalancePlayers, bValue);
    a_pProperties->GetValue(&m_iHitPoints, "HitPoints");
    if (m_iHitPoints == -1)
        m_uiPlatformFlags |= PLATFORMFLAG_Unbreakable;
    a_pProperties->GetValue(&m_fDamageRadius, "DamageRadius");
    a_pProperties->GetValue(&m_iDamage, "Damage");
    a_pProperties->GetValue(&m_iRecoil, "Recoil");
    a_pProperties->GetBoolValue(&bValue, "PlayTouchAnimation");
    if (bValue)
        m_iAnimTouch = CreateManualAnimation("anim_touch");
    a_pProperties->GetBoolValue(&bValue, "Oscillation");
    if (bValue == TTRUE) {
        m_oOscillator.Start(m_fAccelDown, m_fAccelUp, m_fDistance, 0.0f);
        m_oOscillator.SetFlag(APlatformOscillator::FLAG_Bob);
    }
    a_pProperties->GetBoolValue(&bValue, "BobOnEnd");
    if (bValue == TTRUE) {
        m_oOscillator.SetFlag(APlatformOscillator::FLAG_BobOnEnd);
        a_pProperties->GetValue(&m_fDampening, "DampeningSpeed");
    }
    m_iAnimIdle = CreateManualAnimation("anim_idle");
    if (a_pProperties->m_iPairCount > 0) {
        m_pPath = &g_pWaypointData->GetPath(a_pProperties->m_pPairs[0].m_iPath);
        m_iStartPoint = m_iPoint = a_pProperties->m_pPairs[0].m_iPoint;
        PlanForward(m_iPoint, m_iPoint, m_oCurve, m_aiNext);
        SetPlatformFlag(PLATFORMFLAG_Branch, m_pPath->GetPoint(m_iPoint).IsMarked());
        m_fLongest = GetLongestDistance();
        UpdateSpeedScale(m_iPoint, m_aiNext[0]);
        m_fSpeed /= m_fLongest;
        WaitAtPoint(m_iPoint);
        g_pPlatformManager->AddPlatform(this, m_pPath);
    }
}

void APropPlatform::PostCreate()
{
    AProp::PostCreate();
    m_vStart = GetPosition();
    if (m_pPath) {
        TVector4 vUp = TVector4::VEC_NEGY;
        FaceAlong(m_oCurve.m_vStart, m_oCurve.m_vStart + m_oCurve.m_vStartTangent, 0.0f, vUp);
        SetPosition(m_oCurve.m_vStart);
    }
}

void APropPlatform::UpdateSpeedScale(TINT a_iPoint1, TINT a_iPoint2)
{
    if (HasPlatformFlag(PLATFORMFLAG_LinearSpeed))
        m_fSpeedScale = m_fLongest / TVector4::Distance(m_pPath->GetPoint(a_iPoint1).m_pNode->m_vPosition, m_pPath->GetPoint(a_iPoint2).m_pNode->m_vPosition);
    else
        m_fSpeedScale = 1.0f;
}

void APropPlatform::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack && !HasPlatformFlag(PLATFORMFLAG_Unbreakable)) {
        m_iHitPoints -= ((AAttackMessage *)a_rcPacket.m_pData)->m_iDamage;
        if (m_iHitPoints <= 0) {
            if (m_fDamageRadius > 0.0f)
                DamageAround();
            Shatter();
            SetVisible(TFALSE);
            SetHash(0);
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched) {
        if (a_pCaller->GetFlags() & AEntityFlags::FLAG_Player) {
            AEntityTouch *pTouch = (AEntityTouch *)a_rcPacket.m_pData;
            // y points down: it stands on the platform.
            if (-pTouch->m_vNormal.y > g_fGroundCos) {
                if ((m_uiPlatformFlags & PLATFORMFLAG_Mat) && TStringManager::String8CompareNoCase(pTouch->m_szGroup, "mat") == 0)
                    m_pMat->AddEntity(a_pCaller);
                if (m_iAnimTouch >= 0 && !GetPlayingManualAnimation() && m_fTouchTimer <= 0.0f)
                    m_pAnimation = AddManualAnimation(m_iAnimTouch, 0.0f, 0.15f, 1.0f, 1.0f);
                if (HasPlatformFlag(PLATFORMFLAG_UnbalancePlayers))
                    a_pCaller->HandleEntityIO(this, AEntityIOPacket(AEntityIOPacket::MESSAGE_Unbalance, TNULL));
                if (m_fDistance > g_fEpsilon)
                    m_oOscillator.Start(m_fAccelDown, m_fAccelUp, m_fDistance, m_fDampening);
                m_fTouchTimer = 0.05f;
            }
            if (HasPlatformFlag(PLATFORMFLAG_DamageOnTouch))
                Damage(a_pCaller);
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        if (m_ePlatformState == PLATFORMSTATE_Waiting && HasPlatformFlag(PLATFORMFLAG_Stopped)) {
            m_ePlatformState = PLATFORMSTATE_Moving;
            SetPlatformFlag(PLATFORMFLAG_Stopped, TFALSE);
        }
    }
}

void APropPlatform::Damage(ABaseEntity *a_pEntity)
{
    TVector4 vDirection = a_pEntity->GetPosition() - GetPosition();
    vDirection.NormaliseXZ();
    AAttackMessage oHit(AAttackMessage::ATTACK_Other, GetPosition(), m_iDamage, m_iRecoil, vDirection, 0);
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oHit);
    a_pEntity->HandleEntityIO(this, oPacket);
}

void APropPlatform::DamageAround()
{
    APropExplosionFilter oFilter(this);
    TUINT32 uiCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), m_fDamageRadius, &uiCount, &oFilter, TTRUE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++)
        Damage(pResults[i].m_pEntity);
}

void APropPlatform::Shatter()
{
    const TFLOAT fGravity = 9.8f;
    TVector4 vVelocity = TVector4::VEC_ZERO;
    for (TINT i = 0; i < 10; i++) {
        vVelocity = RandomVelocity(2, GetHalfSize().x + 5.0f, GetHalfSize().y + 7.0f, 4);
        AProjectileDebris *pDebris = (AProjectileDebris *)AProjectileManager::GetSingleton()->CreateProjectile(7);
        if (pDebris) {
            pDebris->Activate(this);
            pDebris->SetPosition(GetBasePosition());
            pDebris->SetVelocity(vVelocity);
            pDebris->SetAcceleration(TVector4(0.0f, fGravity, 0.0f, 1.0f));
            pDebris->m_uiProjectileFlags |= 3;
            pDebris->Unk7F157AA0(1);
        }
    }
}

void APropPlatform::WaitAtPoint(TINT a_iPoint)
{
    m_fWaitTime = m_pPath->GetPoint(a_iPoint).m_fWaitTime;
    if (m_fWaitTime < 0.0f) {
        // Until it gets a packet.
        m_ePlatformState = PLATFORMSTATE_Waiting;
        m_uiPlatformFlags |= PLATFORMFLAG_Stopped;
    } else if (m_fWaitTime > g_fEpsilon) {
        m_ePlatformState = PLATFORMSTATE_Waiting;
    }
}

void APropPlatform::Tick(TFLOAT a_fDeltaTime)
{
    m_fAngularSpeed = 0.0f;
    m_vVelocity.Set(0.0f, 0.0f, 0.0f, 1.0f);
    AProp::Tick(a_fDeltaTime);
    if (m_fTouchTimer > 0.0f)
        m_fTouchTimer -= a_fDeltaTime;
    TUINT uiLOD = GetFlags() & AEntityFlags::LOD_Mask;
    TBOOL bNear = uiLOD == 0x800;
    if (bNear) {
        if (!m_pAnimation && m_iAnimIdle >= 0)
            m_pAnimation = AddManualAnimation(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
        else if (m_iAnimTouch >= 0 && m_iAnimIdle >= 0 && m_pAnimation && m_pAnimation->m_iSeqID == m_iAnimTouch &&
                 m_pAnimation->m_fTotalTime >= m_pAnimation->GetSequencePtr()->GetDuration())
            m_pAnimation = AddManualAnimation(m_iAnimIdle, 0.0f, 0.15f, 1.0f, 1.0f);
    }
    switch (m_ePlatformState) {
    case PLATFORMSTATE_Waiting:
        if (!HasPlatformFlag(PLATFORMFLAG_Stopped)) {
            m_fWaitTime -= a_fDeltaTime;
            if (m_fWaitTime <= 0.0f)
                m_ePlatformState = PLATFORMSTATE_Moving;
        }
        break;
    case PLATFORMSTATE_Moving: {
        TVector4 vOld = GetPosition();
        TVector4 vNew = vOld;
        TBOOL bReversing = TFALSE;
        if (m_pPath) {
            TFLOAT fStep = a_fDeltaTime * m_fSpeed * m_fSpeedScale;
            bReversing = HasPlatformFlag(PLATFORMFLAG_Reversing);
            if (bReversing)
                m_fProgress -= TMath::Min(m_fProgress, fStep);
            else
                m_fProgress += TMath::Min(1.0f - m_fProgress, fStep);
            if (bNear && !HasPlatformFlag(PLATFORMFLAG_Linear))
                TMath::HermitePosition(vNew, m_oCurve.m_vStart, m_oCurve.m_vStartTangent, m_oCurve.m_vEnd, m_oCurve.m_vEndTangent, m_fProgress);
            else {
                vNew = m_oCurve.m_vStart;
                vNew.Lerp4(vNew, m_oCurve.m_vEnd, m_fProgress);
            }
        } else {
            vNew = m_vStart;
        }
        if (m_uiPlatformFlags & PLATFORMFLAG_Oscillate)
            vNew.y += m_oOscillator.Update(a_fDeltaTime);
        SetPosition(vNew);
        if (m_pPath) {
            if (!bReversing ? m_fProgress >= 1.0f : m_fProgress <= 0.0f) {
                TINT iNext;
                if (GetNextPoint(m_iPoint, bReversing, HasPlatformFlag(PLATFORMFLAG_Branch), &iNext) && ((!bReversing && !IsPathEnd(iNext, TFALSE)) || (bReversing && !IsPathEnd(m_iPoint, bReversing)))) {
                    TINT iOld = m_iPoint;
                    m_iPoint = iNext;
                    m_fProgress = bReversing ? 1.0f : 0.0f;
                    if (bReversing) {
                        PlanReverse(iOld, m_iPoint, m_oCurve, m_aiNext);
                        UpdateSpeedScale(m_iPoint, m_aiNext[0]);
                        WaitAtPoint(m_aiNext[0]);
                        m_aiNext[1] = m_aiNext[0];
                        m_aiNext[0] = m_iPoint;
                    } else {
                        PlanForward(iOld, m_iPoint, m_oCurve, m_aiNext);
                        UpdateSpeedScale(m_iPoint, m_aiNext[0]);
                        WaitAtPoint(m_iPoint);
                    }
                    SetPlatformFlag(PLATFORMFLAG_Branch, m_pPath->GetPoint(m_iPoint).IsMarked());
                } else if (HasPlatformFlag(PLATFORMFLAG_Continuous)) {
                    if (!bReversing && HasPlatformFlag(PLATFORMFLAG_Reverse)) {
                        WaitAtPoint(m_aiNext[0]);
                        m_uiPlatformFlags |= PLATFORMFLAG_Reversing;
                        m_fProgress = 1.0f;
                        UpdateSpeedScale(m_iPoint, m_aiNext[0]);
                        m_aiNext[1] = m_aiNext[0];
                        m_aiNext[0] = m_iPoint;
                    } else {
                        // From the start again.
                        m_uiPlatformFlags &= ~PLATFORMFLAG_Reversing;
                        TINT iOld = m_iPoint;
                        m_iPoint = m_pPath->FindStart();
                        m_fProgress = 0.0f;
                        PlanForward(iOld, m_iPoint, m_oCurve, m_aiNext);
                        SetPlatformFlag(PLATFORMFLAG_Branch, m_pPath->GetPoint(m_iPoint).IsMarked());
                        UpdateSpeedScale(m_iPoint, m_aiNext[0]);
                        WaitAtPoint(m_iPoint);
                    }
                }
            }
        }
        if (bNear) {
            m_vVelocity = vNew - vOld;
            m_vVelocity.Divide(a_fDeltaTime);
            if (m_pPath) {
                TVector4 vUp = TVector4::VEC_NEGY;
                FaceAlong(vOld, vNew, a_fDeltaTime, vUp);
            }
        }
        break;
    }
    }
    m_pMat->Tick(a_fDeltaTime);
    Unk7F12573C();
}

// How it moves something that stands on it; it also turns it.
TVector4 APropPlatform::GetReactionForce(void *a_pUnused, ABaseEntity *a_pEntity)
{
    TVector4 vVelocity = m_vVelocity;
    if (TMath::Abs(m_fAngularSpeed) > g_fEpsilon) {
        TVector4 vOffset = a_pEntity->GetPosition() - GetPosition();
        TVector4 vRotated = vOffset;
        vRotated.RotateY(-m_fAngularSpeed * TKernelInterface::GetSingleton()->GetSystemTimer()->GetDelta());
        a_pEntity->SetPosition(GetPosition() + vRotated);
    }
    return m_vVelocity;
}

void APropPlatform::Unk7F12573C() {}

void APropPlatform::PlanForward(TINT a_iFrom, TINT a_iTo, Curve &a_rCurve, TINT *a_piNext)
{
    TVector4 vFrom = m_pPath->GetPoint(a_iFrom).m_pNode->m_vPosition;
    TINT iNext;
    AWaypointDataPoint &rTo = m_pPath->GetPoint(a_iTo);
    a_rCurve.m_vStart = rTo.m_pNode->m_vPosition;
    AWaypointDataPoint *pNext = GetNextPoint(a_iTo, TFALSE, rTo.IsMarked(), &iNext);
    a_rCurve.m_vEnd = pNext->m_pNode->m_vPosition;
    a_piNext[0] = iNext;
    a_rCurve.m_vStartTangent = a_rCurve.m_vEnd - vFrom;
    a_rCurve.m_vStartTangent.Multiply(0.5f);
    TINT iAfter;
    AWaypointDataPoint *pAfter = GetNextPoint(iNext, TFALSE, pNext->IsMarked(), &iAfter);
    if (pAfter) {
        a_rCurve.m_vEndTangent = pAfter->m_pNode->m_vPosition - a_rCurve.m_vStart;
        a_piNext[1] = iAfter;
    } else {
        a_rCurve.m_vEndTangent = a_rCurve.m_vEnd - a_rCurve.m_vStart;
        a_piNext[1] = -1;
    }
    a_rCurve.m_vEndTangent.Multiply(0.5f);
}

void APropPlatform::PlanReverse(TINT a_iFrom, TINT a_iTo, Curve &a_rCurve, TINT *a_piNext)
{
    TVector4 vFrom = m_pPath->GetPoint(a_iFrom).m_pNode->m_vPosition;
    a_rCurve.m_vStart = m_pPath->GetPoint(a_iTo).m_pNode->m_vPosition;
    a_rCurve.m_vEnd = m_pPath->GetPoint(a_piNext[0]).m_pNode->m_vPosition;
    a_rCurve.m_vStartTangent = a_rCurve.m_vEnd - vFrom;
    a_rCurve.m_vStartTangent.Multiply(0.5f);
    if (m_aiNext[1] >= 0)
        a_rCurve.m_vEndTangent = m_pPath->GetPoint(a_piNext[1]).m_pNode->m_vPosition - a_rCurve.m_vStart;
    else
        a_rCurve.m_vEndTangent = a_rCurve.m_vEnd - a_rCurve.m_vStart;
    a_rCurve.m_vEndTangent.Multiply(0.5f);
}

AWaypointDataPoint *APropPlatform::GetNextPoint(TINT a_iPoint, TBOOL a_bReverse, TBOOL a_bBranch, TINT *a_piNext)
{
    AWaypointDataPoint &rPoint = m_pPath->GetPoint(a_iPoint);
    AWaypointDataPoint *pFirst = TNULL;
    AWaypointDataPoint *pSecond = TNULL;
    TINT iFirst = -1;
    TINT iSecond = -1;
    for (TINT i = 0; i < rPoint.m_iNumNext; i++) {
        if ((rPoint.m_pNext[i].m_iFlags & 1) ? !a_bReverse : a_bReverse) {
            if (!pFirst) {
                iFirst = rPoint.m_pNext[i].m_iPoint;
                pFirst = m_pPath->GetPointPointer(iFirst);
            } else if (!pSecond) {
                iSecond = rPoint.m_pNext[i].m_iPoint;
                pSecond = m_pPath->GetPointPointer(iSecond);
            }
        }
    }
    if (a_bBranch && pSecond) {
        *a_piNext = iSecond;
        return pSecond;
    }
    *a_piNext = iFirst;
    return pFirst;
}

TBOOL APropPlatform::IsPathEnd(TINT a_iPoint, TBOOL a_bReverse)
{
    AWaypointDataPoint &rPoint = m_pPath->GetPoint(a_iPoint);
    TINT iNumNext = 0;
    for (TINT i = 0; i < rPoint.m_iNumNext; i++) {
        if ((rPoint.m_pNext[i].m_iFlags & 1) ? !a_bReverse : a_bReverse)
            iNumNext++;
    }
    return iNumNext == 0;
}

void APropPlatform::FaceAlong(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TFLOAT a_fDeltaTime, TVector4 &a_rvUp)
{
    if (HasPlatformFlag(PLATFORMFLAG_LockAllAxis))
        return;
    TVector4 vDirection;
    if (HasPlatformFlag(PLATFORMFLAG_Reversing))
        vDirection = a_rcTo - a_rcFrom;
    else
        vDirection = a_rcTo - a_rcFrom;
    if (vDirection.MagnitudeSq() > g_fEpsilon) {
        if (HasPlatformFlag(PLATFORMFLAG_RotateYOnly)) {
            vDirection.y = 0.0f;
            a_rvUp = TVector4::VEC_NEGY;
        }
        vDirection.Normalise();
        TMatrix44 oMatrix = GetTransform();
        oMatrix.LookAtDirection(vDirection, a_rvUp);
        TVector4 vOld = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
        TVector4 vNew = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        vOld.NormaliseXZ();
        vNew.NormaliseXZ();
        TFLOAT fAngle = TMath::AngleBetweenXZ(vNew, vOld);
        if (a_fDeltaTime > g_fEpsilon)
            m_fAngularSpeed = fAngle / a_fDeltaTime;
        else
            m_fAngularSpeed = 0.0f;
        SetMatrix(oMatrix);
    }
}

TFLOAT APropPlatform::GetLongestDistance()
{
    TFLOAT fLongest = 0.0f;
    for (TINT i = 0;; i++) {
        if (i >= m_pPath->m_iCount)
            break;
        AWaypointDataPoint &rPoint = m_pPath->GetPoint(i);
        const TVector4 &rcPosition = rPoint.m_pNode->m_vPosition;
        for (TINT j = 0; j < rPoint.m_iNumNext; j++) {
            if (rPoint.m_pNext[j].m_iFlags & 1) {
                TFLOAT fDistance = TVector4::Distance(rcPosition, m_pPath->GetPointPointer(rPoint.m_pNext[j].m_iPoint)->m_pNode->m_vPosition);
                fLongest = TMath::Max(fDistance, fLongest);
            }
        }
    }
    return fLongest;
}

APlatformOscillator::APlatformOscillator()
    : m_fAccelDown(0.0f), m_fAccelUp(0.0f), m_fDistance(0.0f), m_fAmplitude(1.0f), m_fDampening(0.0f), m_fSpeed(0.0f), m_fOffset(0.0f), m_fPhase(0.0f),
      m_uiFlags(FLAG_Rest)
{
}

void APlatformOscillator::Start(TFLOAT a_fAccelDown, TFLOAT a_fAccelUp, TFLOAT a_fDistance, TFLOAT a_fDampening)
{
    m_fAccelDown = a_fAccelDown;
    m_fAccelUp = a_fAccelUp;
    m_fDistance = a_fDistance;
    m_fDampening = a_fDampening;
    if (IsFlagged(FLAG_Up)) {
        m_uiFlags &= ~FLAG_Up;
    } else if (IsFlagged(FLAG_Rest)) {
        m_fSpeed = 0.0f;
        m_fOffset = 0.0f;
    }
    SetFlag(FLAG_Start | FLAG_BobPending);
    m_uiFlags &= ~(FLAG_Rest | FLAG_BobAtEnd);
}

TFLOAT APlatformOscillator::Update(TFLOAT a_fDeltaTime)
{
    const TFLOAT fMin = 0.01f;
    if (IsFlagged(FLAG_Bob) || IsFlagged(FLAG_BobAtEnd)) {
        if (IsFlagged(FLAG_BobAtEnd))
            m_fAmplitude -= m_fDampening * a_fDeltaTime;
        m_fPhase += m_fAccelDown * a_fDeltaTime;
        TFLOAT fSin = sinf(m_fPhase * g_fTwoPi);
        if (m_fAmplitude <= 0.0f) {
            m_fAmplitude = 0.0f;
            m_uiFlags &= ~(FLAG_BobPending | FLAG_BobAtEnd);
        }
        if (IsFlagged(FLAG_BobAtEnd)) {
            TFLOAT fDistance = fSin * m_fDistance;
            TFLOAT fAmplitude = m_fAmplitude * 0.3f;
            m_fOffset = fDistance * fAmplitude;
        } else
            m_fOffset = fSin * m_fDistance * m_fAmplitude;
        return m_fOffset;
    }
    if (IsFlagged(FLAG_Rest))
        return 0.0f;
    if (m_fDistance > fMin) {
        if (!IsFlagged(FLAG_Start) && !IsFlagged(FLAG_Up)) {
            SetFlag(FLAG_Up);
            m_fSpeed = 0.0f;
        } else {
            m_uiFlags &= ~FLAG_Start;
        }
        if (IsFlagged(FLAG_Up)) {
            if (m_fSpeed < 4.0f)
                m_fSpeed += TMath::Min(4.0f - m_fSpeed, m_fAccelUp * a_fDeltaTime);
            else
                m_fSpeed = 4.0f;
            m_fOffset -= m_fSpeed * a_fDeltaTime;
            if (m_fOffset < 0.0f) {
                m_fOffset = 0.0f;
                m_uiFlags &= ~FLAG_Up;
                m_fSpeed = 0.0f;
                if (IsFlagged(FLAG_BobPending) && IsFlagged(FLAG_BobOnEnd)) {
                    SetFlag(FLAG_BobAtEnd);
                    m_fAmplitude = 1.0f;
                    m_fPhase = 0.0f;
                }
            }
        } else {
            if (m_fSpeed < 9.8f)
                m_fSpeed += TMath::Min(9.8f - m_fSpeed, m_fAccelDown * a_fDeltaTime);
            else
                m_fSpeed = 9.8f;
            m_fOffset += m_fSpeed * a_fDeltaTime;
            if (m_fOffset > m_fDistance) {
                SetFlag(FLAG_Up);
                m_fOffset = m_fDistance;
                m_fSpeed = 0.0f;
            }
        }
        return m_fOffset;
    }
    SetFlag(FLAG_Rest);
    m_uiFlags &= ~FLAG_Up;
    return 0.0f;
}

inline AWaypointDataPoint *AWaypointDataPath::GetPointPointer(TINT a_iIndex)
{
    return &m_pPoints[a_iIndex];
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropPlatform_Stripped()
{
    return -1.0f;
}
