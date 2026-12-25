// Unit 0x7F119B44-0x7F11A78C: the bubbles that ATurretBob squirts.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/APlayerEntity.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/ABubbleStreams.h"
#include "game/AAttackMessage.h"
#include "game/APlayerManager.h"
#include "toshi/TMemory.h"

ABubbleStreams::ABubbleStreams(ABaseEntity *a_pOwner, TFLOAT a_fSpeed, TFLOAT a_fGravity, TINT a_iDamage, TINT a_iRecoil)
    : m_pOwner(a_pOwner), m_fSpeed(a_fSpeed), m_fGravity(a_fGravity), m_iDamage(a_iDamage), m_iRecoil(a_iRecoil), m_bAllEnded(TTRUE),
      m_iCurrent(NO_STREAM), m_iNumStreams(NUM_STREAMS)
{
    m_pStreams = new Stream[NUM_STREAMS];
    for (TINT i = 0; i < m_iNumStreams; i++) {
        ClearStream(i);
    }
}

ABubbleStreams::~ABubbleStreams()
{
    TFree(m_pStreams);
}

TINT ABubbleStreams::GetFreeStream()
{
    for (TINT i = 0; i < m_iNumStreams; i++) {
        if (m_pStreams[i].m_fFront < m_pStreams[i].m_fBack)
            return i;
    }
    return -1;
}

void ABubbleStreams::Squirt(const TVector4 &a_rcFrom, const TVector4 &a_rcDirection)
{
    if (m_iCurrent == NO_STREAM || m_pStreams[m_iCurrent].HasTurned(a_rcDirection))
        StartStream(a_rcFrom, a_rcDirection);
}

void ABubbleStreams::StartStream(const TVector4 &a_rcFrom, const TVector4 &a_rcDirection)
{
    TINT iStream = GetFreeStream();
    if (iStream != -1) {
        m_iCurrent = iStream;
        m_bAllEnded = TFALSE;
        m_pStreams[iStream].m_vDirection = a_rcDirection;
        m_pStreams[iStream].m_vStart = a_rcFrom;
        m_pStreams[iStream].m_fFront = 0.0f;
        StartHitTests(iStream);
    }
}

void ABubbleStreams::FindHit(Stream *a_pStream)
{
    TFLOAT fStepTime = GetStepTime();
    a_pStream->m_fTimer = fStepTime;
    TVector4 vVelocity = a_pStream->m_vDirection * m_fSpeed;
    TVector4 vGravity = TVector4::VEC_POSY * m_fGravity;
    TFLOAT fTime = a_pStream->m_fBack;
    TVector4 vPosition = a_pStream->m_vStart + (vVelocity * fTime + vGravity * 0.5f * fTime * fTime);
    // DEADLOCAL: two 16-byte slots of the original's frame, before vNext, that no
    // instruction touches. The types and names are guesses.
    TVector4 vUnused1;
    TVector4 vUnused2;
    for (fTime += fStepTime; fTime <= a_pStream->m_fFront + fStepTime; fTime += fStepTime) {
        TVector4 vNext = a_pStream->m_vStart + (vVelocity * fTime + vGravity * 0.5f * fTime * fTime);
        TVector4 vDirection = vNext - vPosition;
        TFLOAT fDistance = vDirection.NormaliseMag();
        TVector4 vNormal;
        TFLOAT fStep;
        ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideSweptSphere(vPosition, 0.1f, vDirection, fDistance, &vNormal, 0.0f, &fStep, TNULL,
                                                                      m_pOwner->GetCollisionObject(), 0x140, 0, 39);
        if (!pHit) {
            vPosition = vNext;
        } else {
            a_pStream->m_fHitTime = GetHitTime(fTime, fStepTime, fDistance, TVector4::Distance(vNext, vPosition));
            a_pStream->m_pHit = pHit->GetEntity();
            return;
        }
    }
    a_pStream->m_pHit = TNULL;
    a_pStream->m_fHitTime = 3.0f;
}

void ABubbleStreams::EndStream() { m_iCurrent = NO_STREAM; }

void ABubbleStreams::Update(TFLOAT a_fDeltaTime)
{
    if (m_bAllEnded == TTRUE)
        return;
    AAttackMessage oHit(AAttackMessage::ATTACK_BobBubbleStream, TVector4::VEC_ZERO, m_iDamage, m_iRecoil, TVector4::VEC_POSZ, 0);
    AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_PlayerAttack, &oHit);
    m_bAllEnded = TTRUE;
    Stream *pStream = m_pStreams;
    for (TINT i = 0; i < m_iNumStreams; i++, pStream++) {
        if (pStream->m_fFront >= pStream->m_fBack) {
            m_bAllEnded = TFALSE;
            pStream->m_fFront += a_fDeltaTime;
            pStream->m_fBack += a_fDeltaTime;
            if (i == m_iCurrent)
                pStream->KeepBackAtNozzle();
            if (pStream->m_fFront >= pStream->m_fHitTime) {
                pStream->m_fFront = pStream->m_fHitTime;
                if (pStream->m_pHit) {
                    TVector4 vVelocity = pStream->m_vDirection * m_fSpeed;
                    TVector4 vGravity = TVector4::VEC_POSY * m_fGravity;
                    TFLOAT fTime = pStream->m_fHitTime;
                    TVector4 vPosition = pStream->m_vStart + (vVelocity * fTime + vGravity * 0.5f * fTime * fTime);
                    TVector4 vDirection = vVelocity + vGravity * fTime;
                    vDirection.NormaliseXZ();
                    oHit.m_vPosition = vPosition;
                    oHit.m_vDirection = vDirection;
                    pStream->m_pHit->HandleEntityIO(APlayerManager::ms_pSingleton->FindCharacter(0), oPacket);
                }
            }
            pStream->LimitFront();
            if (pStream->UpdateTimer(a_fDeltaTime))
                FindHit(pStream);
        }
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ABubbleStreams_Stripped()
{
    return -1.0f;
}
