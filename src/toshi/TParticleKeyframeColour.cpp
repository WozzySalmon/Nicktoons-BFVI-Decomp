// Unit 0x7F0A2C98-0x7F0A2F8C: TParticleKeyframeColour
// (include/toshi/TParticleKeyframe.h).

#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TRandom.h"

void TParticleKeyframeColour::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
    TParticleKeyframe::ColourData *pData = (TParticleKeyframe::ColourData *)a_pKey->m_pData;
    pData->m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(pData->m_uiColour);
}

void TParticleKeyframeColour::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState)
{
}

void TParticleKeyframeColour::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey)
{
    a_pKey->m_pPrev = a_pPrevKey;
}

void TParticleKeyframeColour::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    TParticleKeyframe *pCurKey = (TParticleKeyframe *)a_pParticles->m_apCurColourKey.At(a_iParticle);

    if (pCurKey == a_pKey)
        return;

    if (pCurKey != TNULL && pCurKey->m_pData != TNULL)
    {
        TParticleKeyframe::ColourData *pData = (TParticleKeyframe::ColourData *)pCurKey->m_pData;
        a_pParticles->m_auiColour.At(a_iParticle) = pData->m_uiColour;
    }

    a_pParticles->m_apCurColourKey.At(a_iParticle) = (TUINT32)a_pKey;
}

TUINT32 TParticleKeyframe::GetColour(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    TFLOAT fT = a_pParticles->m_afLife.At(a_iParticle);
    TParticleKeyframe::TRBHeader *pData = m_pData;

    if (m_pPrev != TNULL) {
        TFLOAT fPrevTime = ((TParticleKeyframe::TRBHeader *)m_pPrev->m_pData)->m_fTime;
        fT = fT - fPrevTime;
        fT = fT / (pData->m_fTime - fPrevTime);
    } else {
        fT = fT / pData->m_fTime;
    }

    TMath::Clip(fT, 0.0f, 1.0f);
    fT = Ease(fT);

    TINT iT = (TINT)(fT * 255.0f);
    TUINT32 uiColour = a_pParticles->m_auiColour.At(a_iParticle);
    TUINT32 uiTo = ((TParticleKeyframe::ColourData *)m_pData)->m_uiColour;

    TINT iR = (uiColour >> 16) & 0xFF;
    TINT iG = (uiColour >> 8) & 0xFF;
    TINT iB = uiColour & 0xFF;
    TINT iA = uiColour >> 24;
    TINT iToR = (uiTo >> 16) & 0xFF;
    TINT iToG = (uiTo >> 8) & 0xFF;
    TINT iToB = uiTo & 0xFF;
    TINT iToA = uiTo >> 24;

    iR += (iToR - iR) * iT >> 8;
    iG += (iToG - iG) * iT >> 8;
    iB += (iToB - iB) * iT >> 8;
    iA += (iToA - iA) * iT >> 8;
    return (iB & 0xFF) | ((iG & 0xFF) << 8) | ((iR & 0xFF) << 16) | (iA << 24);
}

TRandom g_oKeyframeColourRandom;
