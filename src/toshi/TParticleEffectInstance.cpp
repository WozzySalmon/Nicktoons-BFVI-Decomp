// Unit 0x7F09FD08-0x7F0A012C: TParticleEffectInstance, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

TParticleEffectSystem *TParticleEffectInstance::s_pActiveEffectSys = TNULL;
TParticleEffectInstance *TParticleEffectInstance::s_pActiveEffectInstance = TNULL;

TMatrix44 TParticleEffectInstance::s_mFinalTransform;

TParticleEffectInstance::TParticleEffectInstance()
{
    m_pEffect = TNULL;
    m_oTransform.Identity();
}

void TParticleEffectInstance::Init(TParticleEffect *a_pEffect)
{
    m_fnFinished = TNULL;
    m_oTransform.Identity();
    m_pEffect = a_pEffect;
    for (TINT i = 0; i < m_pEffect->GetNumSystems(); i++) {
        System &rSystem = m_aSystems[i];
        rSystem.m_pParticles = TNULL;
        rSystem.m_uiFlags = 0;
        TParticleKeyframeTimeline::InitState(rSystem.m_oState);
    }
}

TBOOL TParticleEffectInstance::Update(TFLOAT a_fDeltaTime)
{
    TBOOL bAlive = TFALSE;
    s_pActiveEffectInstance = this;
    for (TINT i = 0; i < m_pEffect->GetNumSystems(); i++) {
        System &rSystem = m_aSystems[i];
        if (rSystem.m_uiFlags & SYSTEMFLAGS_FINISHED)
            continue;
        if (rSystem.m_uiFlags & SYSTEMFLAGS_PAUSED) {
            bAlive = TTRUE;
            continue;
        }
        TParticleEffectSystem *pEffectSystem = &m_pEffect->GetSystem(i);
        s_pActiveEffectSys = pEffectSystem;
        s_mFinalTransform.Multiply(m_oTransform, *pEffectSystem->m_pTransform);
        if (pEffectSystem->m_pKeys->Update(a_fDeltaTime, rSystem.m_oState) == TTRUE) {
            bAlive = TTRUE;
            continue;
        }
        if (rSystem.m_pParticles != TNULL) {
            // The particles are left to die.
            rSystem.m_pParticles->m_uiFlags &= ~(TGenericParticles::FLAGS_REEMIT | TGenericParticles::FLAGS_KEEPALIVE);
            TGenericParticles *pParticles = rSystem.m_pParticles;
            rSystem.m_pParticles = TNULL;
            if (pParticles->m_iNumRenderingParticles == 0)
                TParticleSystem::GetSingleton()->StopParticles(pParticles);
        }
        rSystem.m_uiFlags |= SYSTEMFLAGS_FINISHED;
    }
    s_pActiveEffectInstance = TNULL;
    if (bAlive == TFALSE) {
        if (m_fnFinished != TNULL)
            m_fnFinished(this, m_pFinishedUserData);
    }
    return bAlive;
}

void TParticleEffectInstance::StopLooping()
{
    for (TINT i = 0; i < m_pEffect->GetNumSystems(); i++)
        m_aSystems[i].m_oState.m_iLoops = 0;
}

void TParticleEffectInstance::Stop()
{
    for (TINT i = 0; i < m_pEffect->GetNumSystems(); i++) {
        System &rSystem = m_aSystems[i];
        if (rSystem.m_pParticles != TNULL) {
            rSystem.m_pParticles->m_uiFlags &= ~(TGenericParticles::FLAGS_REEMIT | TGenericParticles::FLAGS_KEEPALIVE);
            if (rSystem.m_pParticles->m_iNumRenderingParticles == 0) {
                TGenericParticles *pParticles = rSystem.m_pParticles;
                rSystem.m_pParticles = TNULL;
                TParticleSystem::GetSingleton()->StopParticles(pParticles);
                rSystem.m_uiFlags |= SYSTEMFLAGS_FINISHED;
            }
            rSystem.m_uiFlags |= SYSTEMFLAGS_PAUSED;
        } else {
            rSystem.m_uiFlags |= SYSTEMFLAGS_FINISHED;
        }
    }
}

void TParticleEffectInstance::StopInstant()
{
    TParticleSystem *pSystem = TParticleSystem::GetSingleton();
    for (TINT i = 0; i < m_pEffect->GetNumSystems(); i++) {
        System &rSystem = m_aSystems[i];
        if (rSystem.m_pParticles != TNULL) {
            TGenericParticles *pParticles = rSystem.m_pParticles;
            rSystem.m_pParticles = TNULL;
            pSystem->StopParticles(pParticles);
        }
        rSystem.m_uiFlags |= SYSTEMFLAGS_FINISHED;
    }
    if (m_fnFinished != TNULL)
        m_fnFinished(this, m_pFinishedUserData);
    TParticleSystem::GetSingleton()->m_pEffectManager->RemoveInstanceFromUsed(this);
}

void TParticleEffectInstance::GenericParticleFinished(TGenericParticles *a_pParticles, TParticleEffectInstance *a_pInstance)
{
    for (TINT i = 0; i < a_pInstance->m_pEffect->GetNumSystems(); i++) {
        System &rSystem = a_pInstance->m_aSystems[i];
        if (a_pParticles == rSystem.m_pParticles) {
            rSystem.m_pParticles = TNULL;
            rSystem.m_uiFlags = (rSystem.m_uiFlags & ~SYSTEMFLAGS_PAUSED) | SYSTEMFLAGS_FINISHED;
        }
    }
}
