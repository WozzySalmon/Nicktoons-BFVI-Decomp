// Unit 0x7F119B44-0x7F11A78C: the bubbles that ATurretBob squirts.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/APlayerEntity.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionObject.h"
#include "game/TUnk7F119B44.h"
#include "game/AAttackMessage.h"
#include "game/TUnk8013558C.h"
#include "toshi/TMemory.h"

TUnk7F119B44::TUnk7F119B44(ABaseEntity *a_pOwner, TFLOAT a_fSpeed, TFLOAT a_fGravity, TINT a_iDamage, TINT a_iRecoil)
    : m_pOwner(a_pOwner), m_fSpeed(a_fSpeed), m_fGravity(a_fGravity), m_iDamage(a_iDamage), m_iRecoil(a_iRecoil), m_bAllEnded(TTRUE),
      m_iCurrent(NO_STREAM), m_iNumStreams(NUM_STREAMS)
{
    m_pStreams = new Stream[NUM_STREAMS];
    for (TINT i = 0; i < m_iNumStreams; i++) {
        m_pStreams[i].m_fFront = 0.0f;
        m_pStreams[i].m_fBack = 3.0f;
    }
}

TUnk7F119B44::~TUnk7F119B44()
{
    TFree(m_pStreams);
}

TINT TUnk7F119B44::GetFreeStream()
{
    for (TINT i = 0; i < m_iNumStreams; i++) {
        if (m_pStreams[i].m_fFront < m_pStreams[i].m_fBack)
            return i;
    }
    return -1;
}

void TUnk7F119B44::Squirt(const TVector4 &a_rcFrom, const TVector4 &a_rcDirection)
{
    if (m_iCurrent == NO_STREAM || TVector4::DotProduct3(m_pStreams[m_iCurrent].m_vDirection, a_rcDirection) < 0.99f)
        StartStream(a_rcFrom, a_rcDirection);
}

void TUnk7F119B44::StartStream(const TVector4 &a_rcFrom, const TVector4 &a_rcDirection)
{
    TINT iStream = GetFreeStream();
    if (iStream != -1) {
        m_iCurrent = iStream;
        m_bAllEnded = TFALSE;
        m_pStreams[iStream].m_vDirection = a_rcDirection;
        m_pStreams[iStream].m_vStart = a_rcFrom;
        m_pStreams[iStream].m_fFront = 0.0f;
        m_pStreams[iStream].m_fBack = 0.0f;
        FindHit(&m_pStreams[iStream]);
    }
}

void TUnk7F119B44::FindHit(Stream *a_pStream)
{
    a_pStream->m_fTimer = 0.25f;
    TVector4 vVelocity = a_pStream->m_vDirection * m_fSpeed;
    TVector4 vGravity = TVector4::VEC_POSY * m_fGravity;
    TFLOAT fTime = a_pStream->m_fBack;
    TVector4 vPosition = a_pStream->m_vStart + (vVelocity * fTime + vGravity * 0.5f * fTime * fTime);
    // FRAMEGAP: 32 bytes before the loop's vectors that nothing uses. With two
    // unused vectors here only r23 and r24 are swapped. They are right when the
    // function has 7 to 18 more instructions at the time of GCSE, which are gone
    // later (175 to 179 hash buckets, not 171): so probably a block of code that the
    // compiler finds out late is never reached, with the two vectors in it.
    for (fTime += 0.25f; fTime <= a_pStream->m_fFront + 0.25f; fTime += 0.25f) {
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
            a_pStream->m_fHitTime = fTime - (1.0f - fDistance / TVector4::Distance(vNext, vPosition)) * 0.25f;
            a_pStream->m_pHit = pHit->GetEntity();
            return;
        }
    }
    a_pStream->m_pHit = TNULL;
    a_pStream->m_fHitTime = 3.0f;
}

void TUnk7F119B44::EndStream() { m_iCurrent = NO_STREAM; }

void TUnk7F119B44::Update(TFLOAT a_fDeltaTime)
{
    if (m_bAllEnded == TTRUE)
        return;
    AAttackMessage oHit(5, TVector4::VEC_ZERO, m_iDamage, m_iRecoil, TVector4::VEC_POSZ, 0);
    AEntityIOPacket oPacket(5, &oHit);
    m_bAllEnded = TTRUE;
    Stream *pStream = m_pStreams;
    for (TINT i = 0; i < m_iNumStreams; i++, pStream++) {
        if (pStream->m_fFront >= pStream->m_fBack) {
            m_bAllEnded = TFALSE;
            pStream->m_fFront += a_fDeltaTime;
            pStream->m_fBack += a_fDeltaTime;
            if (i == m_iCurrent)
                pStream->m_fBack = 0.0f;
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
                    pStream->m_pHit->HandleEntityIO(lbl_8013558C->Unk7F10E378(0), oPacket);
                }
            }
            if (pStream->m_fFront > 3.0f)
                pStream->m_fFront = 3.0f;
            pStream->m_fTimer -= a_fDeltaTime;
            if (pStream->m_fTimer < 0.0f)
                FindHit(pStream);
        }
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F119B44_Stripped()
{
    return -1.0f;
}
