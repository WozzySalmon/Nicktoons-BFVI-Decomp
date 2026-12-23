// Unit 0x7F0A35B8-0x7F0A3A90: TParticleKeyframeTimeline, as in OpenToshi.
#include <new>
#include "game/ASysShader.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleMesh.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "toshi/Unk7F17BC10.h"

void TParticleKeyframeTimeline::InitState(TParticleKeyframeState &a_rState)
{
    a_rState.m_iCurKey = -1;
    a_rState.m_iLoops = 1;
    a_rState.m_pCurKey = TNULL;
    a_rState.m_pPrevKey = TNULL;
    a_rState.m_fTime = 0.0f;
}

void TParticleKeyframeTimeline::UpdateEvents(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TINT iEvent = a_pParticles->m_auiEventIndex[i];
        if (iEvent < m_iNumLoopKeyframes) {
            TFLOAT fLife = a_pParticles->m_afLife[i];
            TParticleKeyframe *pKey = m_aLoopKeyframes[iEvent];
            if (!(fLife <= pKey->m_pData->m_fTime)) {
                pKey->m_fnUpdateParticle(pKey, a_pParticles, 0.0f, i);
                a_pParticles->m_auiEventIndex[i] = iEvent + 1;
            }
        }
    }
}

TBOOL TParticleKeyframeTimeline::Update(TFLOAT a_fDeltaTime, TParticleKeyframeState &a_rState)
{
    if (a_rState.m_pCurKey == TNULL) {
        a_rState.m_pCurKey = GetNextKeyframe(a_rState);
        if (a_rState.m_pCurKey == TNULL)
            return TFALSE;
        a_rState.m_pCurKey->m_fnStart(a_rState.m_pCurKey, TNULL);
    }
    a_rState.m_fTime += a_fDeltaTime;
    TParticleKeyframe *pCurKey = a_rState.m_pCurKey;
    TFLOAT fTime = a_rState.m_fTime;
    TFLOAT fKeyTime = pCurKey->m_pData->m_fTime;
    if (a_rState.m_pPrevKey != TNULL) {
        TFLOAT fPrevTime = a_rState.m_pPrevKey->m_pData->m_fTime;
        fTime -= fPrevTime;
        fKeyTime -= fPrevTime;
    }
    TFLOAT fT = pCurKey->Ease(fTime / fKeyTime);
    pCurKey->m_fnUpdate(pCurKey, a_fDeltaTime, fT, &a_rState);
    if (!(a_rState.m_fTime <= pCurKey->m_pData->m_fTime)) {
        TParticleKeyframe *pNextKey = GetNextKeyframe(a_rState);
        if (pNextKey == TNULL)
            return TFALSE;
        a_rState.m_pPrevKey = a_rState.m_pCurKey;
        a_rState.m_pCurKey = pNextKey;
        pNextKey->m_fnStart(pNextKey, a_rState.m_pPrevKey);
    }
    return TTRUE;
}

TParticleKeyframe *TParticleKeyframeTimeline::GetNextKeyframe(TParticleKeyframeState &a_rState)
{
    if (m_iNumLoopKeyframes != 0) {
        if (a_rState.m_iLoops > 0 && a_rState.m_iCurKey >= 0 && m_aLoopKeyframes[a_rState.m_iCurKey]->m_pData->m_uiLoopType == TParticleKeyframe::LOOPTYPE_END) {
            // Back to the start of the loop.
            TINT16 iKey;
            for (iKey = 0; m_aLoopKeyframes[iKey]->m_pData->m_uiLoopType != TParticleKeyframe::LOOPTYPE_START; iKey++)
                ;
            a_rState.m_fTime -= m_aLoopKeyframes[a_rState.m_iCurKey]->m_pData->m_fTime;
            a_rState.m_fTime += m_aLoopKeyframes[iKey]->m_pData->m_fTime;
            a_rState.m_iCurKey = iKey;
            return m_aLoopKeyframes[iKey];
        }
        a_rState.m_iCurKey++;
        if (a_rState.m_iCurKey < m_iNumLoopKeyframes)
            return m_aLoopKeyframes[a_rState.m_iCurKey];
    }
    a_rState.m_iCurKey = -1;
    return TNULL;
}

void TParticleKeyframeTimeline::UpdateParticles(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fLife = a_pParticles->m_afLife[i];
        for (TINT j = 0; j < m_iNumLoopKeyframes; j++) {
            TParticleKeyframe *pKey = m_aLoopKeyframes[j];
            if (!(fLife >= pKey->m_pData->m_fTime)) {
                TFLOAT fKeyTime = pKey->m_pData->m_fTime;
                if (j > 0) {
                    TFLOAT fPrevTime = m_aLoopKeyframes[j - 1]->m_pData->m_fTime;
                    fLife -= fPrevTime;
                    fKeyTime -= fPrevTime;
                }
                TFLOAT fT = pKey->Ease(fLife / fKeyTime);
                m_aLoopKeyframes[j]->m_fnUpdateParticle(m_aLoopKeyframes[j], a_pParticles, fT, i);
                break;
            }
        }
    }
}

void TParticleKeyframeTimeline::Link()
{
    for (TINT i = 0; i < m_iNumLoopKeyframes; i++) {
        m_aLoopKeyframes[i]->Link();
        if (i > 0)
            m_aLoopKeyframes[i]->m_pPrev = m_aLoopKeyframes[i - 1];
    }
}
