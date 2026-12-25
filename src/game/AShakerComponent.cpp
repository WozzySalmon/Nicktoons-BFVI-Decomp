// Unit 0x7F11C058-0x7F11C888: AShakerComponent (OpenToshi's).
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TVector4.h"
#include "game/AAttackMessage.h"
#include "game/ABaseEntity.h"
#include "game/AShakerComponent.h"

TTRB *AShakerComponent::sm_pTRB;
AShakerComponent::Data *AShakerComponent::sm_pData;

AShakerComponent::AShakerComponent(ABaseEntity *a_pEntity) : AEntityComponent(a_pEntity)
{
    m_iSwing = -1;
    m_fAngle = 0.0f;
    m_bSwingBack = TFALSE;
    m_fBounce = 0.0f;
    m_fBounceSize = 0.1f;
    m_fBounceBaseY = 0.0f;
    m_iBounce = -1;
    m_bBounceDown = TFALSE;
}

AShakerComponent::~AShakerComponent() {}

void AShakerComponent::LoadData()
{
    TString8 strPath("data/entities/GlobalData/AShakerComponentData.trb");
    sm_pTRB = new TTRB();
    if (sm_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK) {
        delete sm_pTRB;
        sm_pTRB = TNULL;
        return;
    }
    sm_pData = (Data *)sm_pTRB->GetSymbolAddress("Main");
}

void AShakerComponent::UnloadData()
{
    delete sm_pTRB;
    sm_pTRB = TNULL;
    sm_pData = TNULL;
}

void AShakerComponent::Stop()
{
    m_iSwing = -1;
    m_iBounce = -1;
}

inline TBOOL AShakerComponent::IsShaking() const
{
    return (m_iSwing >= 0 && m_iSwing < NUM_SWINGS) || (m_iBounce >= 0 && m_iBounce < NUM_BOUNCES);
}

void AShakerComponent::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (IsShaking())
        return;
    TVector4 vDirection;
    if (a_pCaller) {
        vDirection = a_pCaller->GetPosition() - m_pOwner->GetPosition();
    } else {
        const AAttackMessage *pMessage = (const AAttackMessage *)a_rcPacket.m_pData;
        TVector4 vFrom = pMessage ? pMessage->m_vPosition : TVector4::VEC_ZERO;
        vDirection = vFrom - m_pOwner->GetPosition();
    }

    vDirection.Normalise();
    TFLOAT fAngle = sm_pData->m_fSwingAngle * 0.017453294f;
    TINT iDirection = GetDirection(vDirection);
    if (iDirection % 2 == 1)
        fAngle = -fAngle;
    for (TINT i = 0; i < NUM_SWINGS; i++) {
        m_aSwings[i].m_iDirection = iDirection;
        m_aSwings[i].m_fAngle = fAngle;
        fAngle *= -sm_pData->m_fSwingDamp;
    }
    m_iSwing = 0;
    m_fAngle = 0.0f;
    m_bSwingBack = TFALSE;
    m_fBounceSize = sm_pData->m_fBounceSize;
    m_fBounce = 0.0f;
    m_iBounce = 0;
    m_bBounceDown = TFALSE;
    m_fBounceBaseY = m_pOwner->GetPosition().y;
}

TINT AShakerComponent::GetDirection(TVector4 a_vDirection)
{
    TINT iDirection = 0;
    TFLOAT fBest = TVector4::DotProduct4(a_vDirection, TVector4::VEC_POSX);
    TFLOAT fDot = TVector4::DotProduct4(a_vDirection, TVector4::VEC_NEGX);
    if (fDot > fBest) {
        fBest = fDot;
        iDirection = 1;
    }
    fDot = TVector4::DotProduct4(a_vDirection, TVector4::VEC_NEGZ);
    if (fDot > fBest) {
        fBest = fDot;
        iDirection = 2;
    }
    fDot = TVector4::DotProduct4(a_vDirection, TVector4::VEC_POSZ);
    if (fDot > fBest)
        iDirection = 3;
    return iDirection;
}

void AShakerComponent::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iSwing >= 0 && m_iSwing < NUM_SWINGS) {
        TMatrix44 oMatrix = m_pOwner->GetTransform();
        TFLOAT fTarget = m_aSwings[m_iSwing].m_fAngle;
        TFLOAT fStep = sm_pData->m_fSwingSpeed * a_fDeltaTime;
        if (m_bSwingBack == TTRUE)
            fTarget = -fTarget;
        if (fTarget >= 0.0f && fStep + m_fAngle > fTarget)
            fStep = fTarget - m_fAngle;
        else if (fTarget < 0.0f && m_fAngle - fStep < fTarget)
            fStep = m_fAngle - fTarget;
        TFLOAT fAngle = fStep;
        if (fTarget < 0.0f)
            fAngle = -fAngle;
        if (m_aSwings[m_iSwing].m_iDirection == 0 || m_aSwings[m_iSwing].m_iDirection == 1)
            oMatrix.RotateZ2(fAngle);
        else
            oMatrix.RotateX2(fAngle);
        m_pOwner->SetMatrix(oMatrix);
        m_fAngle += fAngle;
        if ((fAngle < 0.0f && m_fAngle <= fTarget) || (fAngle >= 0.0f && m_fAngle >= fTarget)) {
            if (!m_bSwingBack) {
                m_bSwingBack = TTRUE;
                m_fAngle = 0.0f;
            } else {
                m_bSwingBack = TFALSE;
                m_iSwing++;
                m_fAngle = 0.0f;
            }
        }
    }
    if (m_iBounce >= 0 && m_iBounce < NUM_BOUNCES) {
        TVector4 vPosition = m_pOwner->GetPosition();
        TFLOAT fOffset = TMath::Lerp(0.0f, m_fBounceSize, m_fBounce);
        vPosition.y = m_fBounceBaseY;
        vPosition.y = m_bSwingBack ? vPosition.y + fOffset : vPosition.y - fOffset;
        m_pOwner->SetPosition(vPosition);
        if (!m_bBounceDown) {
            if (m_fBounce >= 1.0f)
                m_bBounceDown = TTRUE;
        } else if (m_fBounce <= 0.0f) {
            m_bBounceDown = TFALSE;
            m_iBounce++;
        }
        TFLOAT fSpeed = sm_pData->m_fBounceSpeed;
        if (m_bBounceDown)
            fSpeed = -fSpeed;
        m_fBounce += fSpeed * a_fDeltaTime;
        TMath::Clip(m_fBounce, 0.0f, 1.0f);
    }
}
