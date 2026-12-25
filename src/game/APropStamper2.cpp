// Unit 0x7F131AFC-0x7F133234: APropStamper2.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TCollision.h"
#include "toshi/TVector4.h"
#include "game/AAttackMessage.h"
#include "game/AEntityParams.h"
#include "game/APropStamper2.h"
#include "game/SoundFunctions.h"
#include "game/ACollisionObject.h"
#include "game/AEntityFlags.h"
#include "game/AEntityHash.h"
#include "game/ACollisionMasks.h"

TMatrix44 g_mStamper2TurnX(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mStamper2TurnY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mStamper2TurnXBack(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mStamper2TurnXY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TDEFINE_CLASS(APropStamper2, AProp, 0x10000, 16);

APropStamper2::APropStamper2()
    : m_iState(STATE_Wait), m_bVertical(TTRUE), m_fTimer(0.0f), m_fInitDelay(0.0f), m_fGapDelay(0.0f), m_iDamage(0), m_iRecoil(0),
      m_bStampOnce(TFALSE), m_bHasStamped(TFALSE), m_fUnused164(0.0f), m_fStampTime(1.0f), m_fReturnTime(1.0f), m_fHoldDelay(0.0f),
      m_fDistance(2.0f), m_vMove(TVector3::VEC_ZERO), m_bCauseDamage(TTRUE), m_bSoundEnabled(TFALSE), m_bStampDown(TTRUE),
      m_bUseCollision(TTRUE), m_bTwoWayKnock(TFALSE), m_iSound(-1), m_iSoundIn(-1), m_iSoundOut(-1)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
}

APropStamper2::~APropStamper2() {}

void APropStamper2::ProcessParams(AEntityParams *a_pParams)
{
    AProp::ProcessParams(a_pParams);
    a_pParams->GetValue(&m_fInitDelay, "InitDelay");
    a_pParams->GetValue(&m_fGapDelay, "GapDelay");
    a_pParams->GetValue(&m_iDamage, "Damage");
    a_pParams->GetValue(&m_iRecoil, "Recoil");
    a_pParams->GetBoolValue(&m_bStampOnce, "StampOnce");
    if (m_fInitDelay == -1.0f)
        m_iState = STATE_Stopped;
    m_fTimer = m_fInitDelay;

    TFLOAT fStampSpeed = 1.0f;
    TFLOAT fReturnSpeed = 1.0f;
    TBOOL bAltReturnSpeed = TFALSE;
    a_pParams->GetValue(&fStampSpeed, "StampSpeed");
    a_pParams->GetValue(&m_fHoldDelay, "HoldDelay");
    a_pParams->GetValue(&m_fDistance, "Distance");
    m_fStampTime = m_fDistance / fStampSpeed;
    a_pParams->GetBoolValue(&bAltReturnSpeed, "AltReturnSpeed");
    a_pParams->GetValue(&fReturnSpeed, "ReturnSpeed");
    a_pParams->GetBoolValue(&m_bCauseDamage, "CauseDamage");
    a_pParams->GetBoolValue(&m_bStampDown, "StampDown");
    a_pParams->GetBoolValue(&m_bTwoWayKnock, "TwoWayKnock");
    a_pParams->GetBoolValue(&m_bUseCollision, "UseCollision");
    if (bAltReturnSpeed)
        m_fReturnTime = m_fDistance / fReturnSpeed;
    else
        m_fReturnTime = m_fStampTime;

    const TCHAR *szSoundIn;
    a_pParams->GetString(&szSoundIn, "SoundIDIn");
    m_iSoundIn = FindSound(szSoundIn);
    const TCHAR *szSoundOut;
    a_pParams->GetString(&szSoundOut, "SoundIDOut");
    m_iSoundOut = FindSound(szSoundOut);
}

void APropStamper2::PostCreate()
{
    AProp::PostCreate();
    m_vStart = GetPosition();
    m_vEnd = m_vStart;
    m_vEnd.Add(m_oMatrix.AsBasisVector3(BASISVECTOR_UP) * m_fDistance);
    TFLOAT fUp = TVector4::DotProduct3(TVector4::VEC_POSY, m_oMatrix.AsBasisVector4(BASISVECTOR_UP));
    m_bVertical = fUp >= 0.9f || fUp <= -0.9f;
    m_iCollisionMask = CollisionMask_Props;
    if (m_bUseCollision)
        GetCollisionObject()->m_iGroups = CollisionMask_Allies | CollisionMask_Enemies | CollisionMask_Players;
    else
        GetCollisionObject()->m_iGroups = 0;
    GetCollisionObject()->m_uiFlags80 |= ACollisionObject::FLAG_ORIENTED;
    TMatrix44 oMatrix = GetTransform();
    oMatrix.SetTranslation3(0.0f, 0.0f, 0.0f);
    GetCollisionObject()->SetMatrix(oMatrix);
}

void APropStamper2::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    m_vMove.Set(0.0f, 0.0f, 0.0f, 1.0f);
    TVector4 vOldPosition = GetPosition();
    switch (m_iState) {
        case STATE_Wait:
            m_fTimer -= a_fDeltaTime;
            if (m_fTimer <= 0.0f) {
                m_iState = STATE_Stamp;
                m_fTimer = m_fStampTime;
            }
            break;
        case STATE_Stamp:
            m_fTimer -= a_fDeltaTime;
            if (m_fTimer <= 0.0f) {
                SetPosition(m_vEnd);
                if (m_fHoldDelay > 0.0f) {
                    m_iState = STATE_Hold;
                    m_fTimer = m_fHoldDelay;
                } else {
                    m_iState = STATE_Return;
                    m_fTimer = m_fReturnTime;
                }
            } else {
                TVector4 vPosition = m_vEnd;
                TVector4::Lerp3(vPosition, vPosition, m_vStart, m_fTimer / m_fStampTime);
                SetPosition(vPosition);
            }
            if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
                m_vMove = GetPosition() - vOldPosition;
                HitEntities();
            }
            break;
        case STATE_Hold:
            m_fTimer -= a_fDeltaTime;
            if (m_fTimer <= 0.0f) {
                m_iState = STATE_Return;
                m_fTimer = m_fReturnTime;
            }
            if ((GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High)
                HitEntities();
            break;
        case STATE_Return:
            m_fTimer -= a_fDeltaTime;
            if (m_fTimer <= 0.0f) {
                SetPosition(m_vStart);
                m_iState = STATE_Wait;
                m_fTimer = m_fGapDelay;
                if (m_bUseCollision)
                    GetCollisionObject()->m_iGroups = CollisionMask_Allies | CollisionMask_Enemies | CollisionMask_Players;
            } else {
                TVector4 vPosition = m_vStart;
                TVector4::Lerp3(vPosition, vPosition, m_vEnd, m_fTimer / m_fReturnTime);
                SetPosition(vPosition);
                if (m_bTwoWayKnock && (GetFlags() & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High) {
                    m_vMove = vPosition - vOldPosition;
                    HitEntities();
                }
            }
            break;
    }
    m_vMove = GetPosition() - vOldPosition;
    Unk7F133000();
    if (m_bSoundEnabled == TTRUE)
        UpdateSound();
}

void APropStamper2::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage != AEntityIOPacket::MESSAGE_Trigger)
        return;
    switch (m_iState) {
        case STATE_Stopped:
            if (!m_bStampOnce || !m_bHasStamped)
                m_iState = STATE_Wait;
            break;
        case STATE_Stamp:
        case STATE_Hold:
        case STATE_Return:
        case STATE_Wait:
            m_iState = STATE_Stopped;
            break;
    }
}

void APropStamper2::HitEntities()
{
    if (!m_bCauseDamage)
        return;
    TFLOAT fRadius = GetHalfSize().Magnitude();
    TUINT32 uiCount = 0;
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Query(GetBasePosition(), fRadius, &uiCount, TNULL, TFALSE, 500, 0, TTRUE);
    for (TUINT32 i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = pResults[i].m_pEntity;
        if (!pEntity->GetCollisionObject())
            continue;
        TVector4 vDistance = pEntity->GetBasePosition() - GetBasePosition();
        TFLOAT fEntityRadius = pEntity->GetHalfSize().Magnitude();
        if (vDistance.MagnitudeSq() - fEntityRadius > fRadius * fRadius)
            continue;
        if (!(pEntity->m_pFlags->m_uFlags & AEntityFlags::FLAG_Player) && !pEntity->IsFlagged(AEntityFlags::FLAG_Enemy))
            continue;
        TMatrix44 oMatrix = GetCollisionObject()->m_oMatrix;
        TVector4 vHalfSize = GetHalfSize();
        if (!m_bVertical) {
            vHalfSize.x *= 1.1f;
            vHalfSize.z *= 1.1f;
        }
        if (TCollision::AABBvsOBB(pEntity->GetBasePosition(), pEntity->GetHalfSize(), GetBasePosition(), oMatrix, vHalfSize)) {
            TVector4 vDirection;
            if (m_bVertical || m_vMove.MagnitudeSq() < 0.001f) {
                if (m_bStampDown) {
                    if (m_vMove.y > 0.0f) {
                        vDirection = m_vMove;
                        vDirection.Normalise();
                    } else {
                        vDirection = pEntity->GetPosition() - GetPosition();
                        vDirection.y = 0.0f;
                        vDirection.NormaliseXZ();
                    }
                } else {
                    vDirection = pEntity->GetPosition() - GetPosition();
                    vDirection.y = 0.0f;
                    vDirection.NormaliseXZ();
                }
            } else {
                vDirection = m_vMove;
                vDirection.NormaliseXZ();
            }
            AAttackMessage oMessage(AAttackMessage::ATTACK_Other, pEntity->GetPosition(), m_iDamage, m_iRecoil, vDirection, 0);
            AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PropAttack, &oMessage);
            pEntity->HandleEntityIO(this, oPacket);

            // Pushes it out of the way.
            if (m_bUseCollision) {
                if (m_bVertical) {
                    if (m_bStampDown) {
                        if (m_vMove.y > 0.0f) {
                            TVector4 vPosition = pEntity->GetPosition();
                            vPosition += m_vMove * 1.5f;
                            pEntity->SetPosition(vPosition);
                        } else {
                            // The original doesn't use it.
                            TVector4 vPush = pEntity->GetPosition() - GetPosition();
                            vPush.y = 0.0f;
                            vPush.NormaliseXZ();
                            vPush.Multiply(0.05f);
                            vPush += pEntity->GetPosition();
                        }
                    } else {
                        TVector4 vPush = pEntity->GetPosition() - GetPosition();
                        vPush.y = 0.0f;
                        vPush.NormaliseXZ();
                        vPush.Multiply(0.05f);
                        vPush += pEntity->GetPosition();
                    }
                } else {
                    TVector4 vPosition = pEntity->GetPosition();
                    m_vMove.y = 0.0f;
                    vPosition += m_vMove * 1.5f;
                    pEntity->SetPosition(vPosition);
                }
            }
        }
    }
}

void APropStamper2::OnLODChanging(TINT a_iLOD)
{
    if (a_iLOD == AEntityFlags::LOD_Low)
        SetSoundEnabled(TFALSE);
    else
        SetSoundEnabled(TTRUE);
    AProp::OnLODChanging(a_iLOD);
}

void APropStamper2::UpdateSound()
{
    switch (m_iState) {
        case STATE_Stamp:
            PlaySound(m_iSoundOut);
            break;
        case STATE_Return:
            PlaySound(m_iSoundIn);
            break;
        default:
            StopSound();
            break;
    }
}

void APropStamper2::PlaySound(TINT a_iSound)
{
    TVector4 vPosition = GetPosition();
    if (m_iSound == -1)
        m_iSound = PlaySoundAtPosition(a_iSound, vPosition, -1, -1.0f);
    else
        SetSoundPosition(m_iSound, vPosition, 0.0f);
}

void APropStamper2::SetSoundEnabled(TBOOL a_bEnabled)
{
    if (m_iSoundIn != -1 && m_iSoundOut != -1) {
        m_bSoundEnabled = a_bEnabled;
        if (!a_bEnabled)
            StopSound();
    }
}

void APropStamper2::StopSound()
{
    if (m_iSound != -1) {
        ::StopSound(m_iSound, 0.0f);
        m_iSound = -1;
    }
}

void APropStamper2::Unk7F133000() {}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropStamper2_Stripped() { return -1.0f; }
