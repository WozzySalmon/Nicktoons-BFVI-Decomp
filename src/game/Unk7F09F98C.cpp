// Unit 0x7F09F98C-0x7F0A012C: the affectors that rotate, and the particle
// effects, as in OpenToshi.

#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

TMatrix44 TParticleEffectInstance::s_mFinalTransform;

void TParticleAffectorRotateAroundEmitter::UpdateX(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pData->m_afValues[0] * a_fDeltaTime, fSin, fCos);
    TFLOAT fPivotY = a_pParticles->m_oTransform.m_f41;
    TFLOAT fPivotZ = a_pParticles->m_oTransform.m_f42;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avPosition[i];
        v.y -= fPivotY;
        v.z -= fPivotZ;
        TFLOAT fY = v.y;
        TFLOAT fZ = v.z;
        TFLOAT fNewY = fY * fCos - fZ * fSin;
        TFLOAT fNewZ = fZ * fCos + fY * fSin;
        v.y = fPivotY + fNewY;
        v.z = fPivotZ + fNewZ;
    }
}

void TParticleAffectorRotateAroundEmitter::UpdateY(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pData->m_afValues[0] * a_fDeltaTime, fSin, fCos);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avPosition[i];
        TFLOAT fX = v.x;
        TFLOAT fZ = v.z;
        TFLOAT fNewX = fX * fCos + fZ * fSin;
        TFLOAT fNewZ = fZ * fCos - fX * fSin;
        v.x = fNewX;
        v.z = fNewZ;
    }
}

void TParticleAffectorRotateAroundEmitter::UpdateZ(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pData->m_afValues[0] * a_fDeltaTime, fSin, fCos);
    TFLOAT fPivotX = a_pParticles->m_oTransform.m_f41;
    TFLOAT fPivotY = a_pParticles->m_oTransform.m_f42;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avPosition[i];
        v.x -= fPivotX;
        v.y -= fPivotY;
        TFLOAT fX = v.x;
        TFLOAT fY = v.y;
        TFLOAT fNewX = fX * fCos - fY * fSin;
        TFLOAT fNewY = fX * fSin + fY * fCos;
        v.x = fPivotX + fNewX;
        v.y = fPivotY + fNewY;
    }
}

void TParticleAffectorRotateAroundEmitter::UpdateCustom(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData) {}

void TParticleAffectorVelocityRotate::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avVelocity[i];
        v.RotateX(a_pData->m_afValues[0]);
        v.RotateY(a_pData->m_afValues[1]);
        v.RotateZ(a_pData->m_afValues[2]);
    }
}

void TParticleEffect::Create()
{
    for (TINT16 i = 0; i < m_iNumSystems; i++) {
        GetSystem(i).m_pKeys->Link();
        TParticleKeyframeTimeline *pKeys = GetSystem(i).m_pKeys;
        for (TINT j = 1; j < pKeys->m_iNumLoopKeyframes; j++)
            ((TParticleKeyframe::ParticleSystemData *)pKeys->m_aLoopKeyframes[j]->m_pData)->m_pPrevKey = pKeys->m_aLoopKeyframes[j - 1];
    }
}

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
