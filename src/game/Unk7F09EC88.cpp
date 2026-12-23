// Unit 0x7F09EC88-0x7F09EED8: TKeyframeParticles, as in OpenToshi.
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"

void TKeyframeParticles::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TKeyframeParticles::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TKeyframeParticles::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle) {}

void TKeyframeParticles::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState)
{
    TParticleKeyframe::ParticleSystemData *pData = (TParticleKeyframe::ParticleSystemData *)a_pKey->m_pData;
    TParticleEffectInstance::System *pSystem = (TParticleEffectInstance::System *)a_pState;
    TFLOAT fFrom = 0.0f;
    if (pSystem->m_pParticles == TNULL) {
        if (!(pData->m_fNumParticles <= 0.0f)) {
            TGenericParticles *pParticles = static_cast<TGenericParticles *>(TParticleSystem::GetSingleton()->CreateParticles(TParticleSystem::PARTICLES_GENERIC));
            if (pParticles) {
                TParticleEffectSystem *pEffectSystem = TParticleEffectInstance::s_pActiveEffectSys;
                pParticles->SetSettings(pData->m_pSettings);
                pParticles->m_uiFlags |= TGenericParticles::FLAGS_REEMIT | TGenericParticles::FLAGS_KEEPALIVE;
                if (pEffectSystem->HasFlag(TParticleEffectSystem::FLAGS_TRANSWITHXFORM))
                    pParticles->m_uiFlags |= TGenericParticles::FLAGS_TRANSWITHXFORM;
                else if (pEffectSystem->HasFlag(TParticleEffectSystem::FLAGS_TRANSROTWITHXFORM))
                    pParticles->m_uiFlags |= TGenericParticles::FLAGS_TRANSROTWITHXFORM;
                pParticles->SetTransform(TParticleEffectInstance::s_mFinalTransform);
                pParticles->m_fnFinished = (TGenericParticles::t_FinishedCallback)TParticleEffectInstance::GenericParticleFinished;
                pParticles->m_pFinishedUserData = TParticleEffectInstance::s_pActiveEffectInstance;
                pParticles->Initialise();
                pSystem->m_pParticles = pParticles;
            } else {
                TParticleSystem::GetSingleton()->m_pEffectManager->StopStealableEffectInstance();
            }
        }
        if (pSystem->m_pParticles == TNULL)
            return;
    }
    if (pData->m_pPrevKey != TNULL)
        fFrom = ((TParticleKeyframe::ParticleSystemData *)a_pKey->m_pPrev->m_pData)->m_fNumParticles;
    TMath::Clip(a_fT, 0.0f, 1.0f);
    TINT16 iNumParticles = TMath::Lerp(fFrom, pData->m_fNumParticles, a_fT) * pData->m_pSettings->m_iNumParticles;
    if (!(pData->m_fNumParticles <= 0.0f))
        iNumParticles = TMath::Max(iNumParticles, (TINT16)1);
    pSystem->m_pParticles->SetTransform(TParticleEffectInstance::s_mFinalTransform);
    pSystem->m_pParticles->SetNumParticles((TUINT16)iNumParticles);
}
