// Unit 0x7F0A29F4-0x7F0A2C98: TParticleKeyframe (include/toshi/TParticleKeyframe.h).

#include <new>
#include "toshi/TMath.h"
#include "toshi/TParticleKeyframe.h"
#include "toshi/TRandom.h"

TBOOL TParticleKeyframe::IsType(TUINT32 a_eType) const
{
    return m_pData->m_eType == a_eType;
}

void TParticleKeyframe::Link()
{
    m_fnStart = DefaultStart;
    m_fnUpdate = DefaultUpdate;
    m_fnUpdateParticle = DefaultUpdateParticle;
    m_pPrev = TNULL;
    switch (m_pData->m_eType) {
    case KEYFRAMETYPE_COL:
        TParticleKeyframeColour::Link(this);
        break;
    case KEYFRAMETYPE_UV:
        TParticleKeyframeUV::Link(this);
        break;
    case KEYFRAMETYPE_MASS:
        TParticleKeyframeMass::Link(this);
        break;
    case KEYFRAMETYPE_SIZE:
    case KEYFRAMETYPE_SIZEMULT:
        TParticleKeyframeSize::Link(this);
        break;
    case KEYFRAMETYPE_PARTICLESYSTEM:
        TKeyframeParticles::Link(this);
        break;
    case KEYFRAMETYPE_REVERSEVELDIRS:
        TParticleKeyframeEventReverseVelDirs::Link(this);
        break;
    case KEYFRAMETYPE_RANDOMISEVELDIRS:
        TParticleKeyframeEventRandomiseVelDirs::Link(this);
        break;
    }
}

TFLOAT TParticleKeyframe::Ease(TFLOAT a_fT) const
{
    switch (m_pData->m_uiEasing) {
    case 0:
        return (TFLOAT)(TINT)a_fT;
    case 1:
        return a_fT;
    case 2:
        return a_fT * a_fT;
    case 3:
        a_fT = 1.0f - a_fT;
        return 1.0f - a_fT * a_fT;
    case 4:
        return a_fT * a_fT * a_fT;
    case 5:
        a_fT = 1.0f - a_fT;
        return 1.0f - a_fT * a_fT * a_fT;
    case 6:
        return TMath::Gain075(a_fT);
    case 7:
        return TMath::Gain(0.25f, a_fT);
    }
    return 0.0f;
}

void TParticleKeyframe::DefaultStart(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey)
{
}

void TParticleKeyframe::DefaultUpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
}

void TParticleKeyframe::DefaultUpdate(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState)
{
}

TRandom g_oKeyframeRandom;
