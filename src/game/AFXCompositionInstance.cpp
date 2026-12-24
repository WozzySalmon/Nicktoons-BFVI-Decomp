// Unit 0x7F0933C8-0x7F0940CC: AFXCompositionInstance, as in OpenToshi (de Blob).
#include <new>
#include "game/AFXCompositionInstance.h"
#include "game/AFXCompositionManager.h"
#include "game/AModelInstance.h"
#include "game/AStaticCVars.h"
#include "game/AModelFactory.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TTRB.h"
#include "toshi/TModelSceneObject.h"


AFXCompositionInstance::AFXCompositionInstance()
{
    m_uiFlags = FLAGS_FINISHED;
    m_pFXData = TNULL;
    m_iNextCommand = 0;
    m_fTime = 0.0f;
    m_oTransform = TMatrix44::IDENTITY;
    for (TINT i = 0; i < MAX_RUNNING_COMMANDS; i++)
        m_apRunningCommands[i] = TNULL;
    for (TINT i = 0; i < MAX_MODELS; i++)
        m_apModels[i] = TNULL;
    for (TINT i = 0; i < MAX_PARTICLEEFFECTS; i++) {
        m_aParticleEffects[i].m_pEffect = TNULL;
        m_aParticleEffects[i].m_iEffect = -1;
    }
}

AFXCompositionInstance::~AFXCompositionInstance()
{
    Destroy();
}

TBOOL AFXCompositionInstance::Initialize(const TCHAR *a_szName)
{
    m_uiFlags = 0;
    TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->m_pEffectManager;
    m_pFXData = (AFXCompositionData *)AFXCompositionManager::GetSingleton()->GetTRB()->GetSymbolAddress(a_szName);
    if (m_pFXData == TNULL) {
        m_aParticleEffects[0].m_iEffect = pManager->FindEffect(a_szName);
        m_uiFlags |= FLAGS_FINISHED | FLAGS_PARTICLE_ONLY;
        return m_aParticleEffects[0].m_iEffect >= 0;
    }
    if (m_pFXData->m_pModels->m_iNumModels > 0) {
        for (TINT i = 0; i < m_pFXData->m_pModels->m_iNumModels; i++) {
            m_apModels[i] = AModelFactory::ms_pSingleton->CreateInstance(m_pFXData->m_pModels->m_aszNames[i], 1);
            m_apModels[i]->m_uiFlags &= ~AModelInstance::FLAG_Visible;
        }
    }
    if (m_pFXData->m_pParticleSystems->m_iNumParticles > 0) {
        for (TINT i = 0; i < m_pFXData->m_pParticleSystems->m_iNumParticles; i++) {
            m_aParticleEffects[i].m_pEffect = TNULL;
            m_aParticleEffects[i].m_iEffect = pManager->FindEffect(m_pFXData->m_pParticleSystems->m_aszNames[i]);
        }
    }
    m_uiFlags |= FLAGS_FINISHED;
    return TTRUE;
}

void AFXCompositionInstance::TriggerEffect(const TMatrix44 &a_rcTransform)
{
    m_oTransform = a_rcTransform;
    if (m_uiFlags & FLAGS_PARTICLE_ONLY) {
        StopInstant();
        if (m_aParticleEffects[0].m_iEffect >= 0 && AStaticCVars::cvEnableParticles.GetBool() == TTRUE) {
            TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->m_pEffectManager;
            TParticleEffectInstance *pEffect = pManager->StartEffect(pManager->GetEffect(m_aParticleEffects[0].m_iEffect));
            if (pEffect) {
                pEffect->m_oTransform = m_oTransform;
                pEffect->SetFinishedCallback(TParticleEffectCommandEndCallback, this);
                m_aParticleEffects[0].m_pEffect = pEffect;
                m_uiFlags &= ~FLAGS_FINISHED;
            }
        }
    } else if (AStaticCVars::cvEnableFXComposition.GetBool()) {
        m_iNextCommand = 0;
        m_uiFlags &= ~(FLAGS_FINISHED | FLAGS_STOPPING);
        m_fTime = 0.0f;
        for (TINT i = 0; i < MAX_RUNNING_COMMANDS; i++)
            m_apRunningCommands[i] = TNULL;
        for (TINT i = 0; i < m_pFXData->m_pModels->m_iNumModels; i++) {
            m_apModels[i]->SetMatrix(m_oTransform);
            m_apModels[i]->m_uiFlags &= ~AModelInstance::FLAG_Visible;
            m_apModels[i]->m_vScale = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
            m_apModels[i]->m_pSceneObject->m_eFlags &= ~TModelSceneObject::FLAGS_OPACITY;
        }
    }
}

void AFXCompositionInstance::SetTransform(const TMatrix44 &a_rcTransform)
{
    m_oTransform = a_rcTransform;
    if ((m_uiFlags & FLAGS_PARTICLE_ONLY) && m_aParticleEffects[0].m_pEffect)
        m_aParticleEffects[0].m_pEffect->m_oTransform = m_oTransform;
}

void AFXCompositionInstance::Stop()
{
    if (m_uiFlags & FLAGS_PARTICLE_ONLY) {
        if (m_aParticleEffects[0].m_pEffect) {
            m_aParticleEffects[0].m_pEffect->StopLooping();
            m_aParticleEffects[0].m_pEffect->Stop();
            m_aParticleEffects[0].m_pEffect = TNULL;
        }
        m_uiFlags |= FLAGS_FINISHED;
    } else {
        m_uiFlags |= FLAGS_STOPPING;
    }
}

void AFXCompositionInstance::StopInterrupt()
{
    Stop();
    SetFinished();
}

void AFXCompositionInstance::StopInstant()
{
    if (m_uiFlags & FLAGS_PARTICLE_ONLY) {
        if (m_aParticleEffects[0].m_pEffect) {
            m_aParticleEffects[0].m_pEffect->StopLooping();
            m_aParticleEffects[0].m_pEffect->StopInstant();
            m_aParticleEffects[0].m_pEffect = TNULL;
        }
    } else {
        for (TINT i = 0; i < m_pFXData->m_pParticleSystems->m_iNumParticles; i++) {
            if (m_aParticleEffects[i].m_pEffect) {
                m_aParticleEffects[i].m_pEffect->StopLooping();
                m_aParticleEffects[i].m_pEffect->StopInstant();
                m_aParticleEffects[i].m_pEffect = TNULL;
            }
        }
        for (TINT i = 0; i < m_pFXData->m_pModels->m_iNumModels; i++)
            m_apModels[i]->m_uiFlags &= ~AModelInstance::FLAG_Visible;
        for (TINT i = 0; i < MAX_RUNNING_COMMANDS; i++)
            m_apRunningCommands[i] = TNULL;
    }
    m_uiFlags |= FLAGS_FINISHED;
}

void AFXCompositionInstance::Destroy()
{
    if ((m_uiFlags & FLAGS_PARTICLE_ONLY) && m_aParticleEffects[0].m_pEffect) {
        m_aParticleEffects[0].m_pEffect->Stop();
        m_aParticleEffects[0].m_pEffect->SetFinishedCallback(TNULL, TNULL);
        m_aParticleEffects[0].m_pEffect = TNULL;
        m_aParticleEffects[0].m_iEffect = -1;
    }
    if (m_pFXData) {
        for (TINT i = 0; i < m_pFXData->m_pModels->m_iNumModels; i++) {
            AModelFactory::ms_pSingleton->DestroyInstance(m_apModels[i]);
            m_apModels[i] = TNULL;
        }
        for (TINT i = 0; i < m_pFXData->m_pParticleSystems->m_iNumParticles; i++) {
            if (m_aParticleEffects[i].m_pEffect) {
                m_aParticleEffects[i].m_pEffect->Stop();
                m_aParticleEffects[i].m_pEffect->SetFinishedCallback(TNULL, TNULL);
                m_aParticleEffects[i].m_pEffect = TNULL;
                m_aParticleEffects[i].m_iEffect = -1;
            }
        }
        m_pFXData = TNULL;
    }
    for (TINT i = 0; i < MAX_RUNNING_COMMANDS; i++)
        m_apRunningCommands[i] = TNULL;
}

TBOOL AFXCompositionInstance::Update(TFLOAT a_fDeltaTime)
{
    if (m_uiFlags & FLAGS_FINISHED)
        return TFALSE;
    if (m_uiFlags & FLAGS_PARTICLE_ONLY) {
        if (m_aParticleEffects[0].m_pEffect == TNULL)
            m_uiFlags |= FLAGS_FINISHED;
        return TTRUE;
    }
    TINT iSlot = 0; // for a command that keeps running
    TBOOL bRunning = TFALSE;
    m_fTime += a_fDeltaTime;
    for (TINT i = 0; i < MAX_RUNNING_COMMANDS; i++) {
        if (m_apRunningCommands[i]) {
            if (m_apRunningCommands[i]->Execute(m_fTime, a_fDeltaTime, *this) == TTRUE)
                m_apRunningCommands[i] = TNULL;
            else if (m_apRunningCommands[i] && !m_apRunningCommands[i]->IsPersistentCommand())
                bRunning = TTRUE;
        }
    }
    if (!bRunning && m_iNextCommand >= m_pFXData->m_iNumCommands) {
        SetFinished();
        return TTRUE;
    }
    while (m_iNextCommand < m_pFXData->m_iNumCommands) {
        if (m_pFXData->m_apCommands[m_iNextCommand]->m_fTime >= m_fTime)
            break;
        if (!m_pFXData->m_apCommands[m_iNextCommand]->Execute(m_fTime, a_fDeltaTime, *this)) {
            for (TINT i = 0; i < MAX_RUNNING_COMMANDS; i++) {
                iSlot = i;
                if (m_apRunningCommands[iSlot] == TNULL) {
                    m_apRunningCommands[iSlot] = m_pFXData->m_apCommands[m_iNextCommand];
                    break;
                }
            }
        }
        m_iNextCommand++;
    }
    return TTRUE;
}

void AFXCompositionInstance::TParticleEffectCommandEndCallback(TParticleEffectInstance *a_pEffect, void *a_pUserData)
{
    AFXCompositionInstance *pInstance = (AFXCompositionInstance *)a_pUserData;
    if (pInstance->m_uiFlags & FLAGS_PARTICLE_ONLY) {
        if (a_pEffect == pInstance->m_aParticleEffects[0].m_pEffect)
            pInstance->m_aParticleEffects[0].m_pEffect = TNULL;
        return;
    }
    if (pInstance->m_uiFlags & FLAGS_FINISHED)
        return;
    TINT iNumParticles = pInstance->m_pFXData->m_pParticleSystems->m_iNumParticles;
    for (TINT i = 0; i < iNumParticles; i++) {
        if (a_pEffect == pInstance->m_aParticleEffects[i].m_pEffect) {
            pInstance->m_aParticleEffects[i].m_pEffect = TNULL;
            for (TINT j = 0; j < MAX_RUNNING_COMMANDS; j++) {
                if (pInstance->m_apRunningCommands[j] && i == pInstance->m_apRunningCommands[j]->GetParticleId())
                    pInstance->m_apRunningCommands[j] = TNULL;
            }
            return;
        }
    }
}

void AFXCompositionInstance::SetFinished()
{
    if (m_uiFlags & FLAGS_PARTICLE_ONLY) {
        if (m_aParticleEffects[0].m_pEffect) {
            m_aParticleEffects[0].m_pEffect->StopLooping();
            m_aParticleEffects[0].m_pEffect->Stop();
            m_aParticleEffects[0].m_pEffect = TNULL;
        }
    } else {
        if (m_uiFlags & FLAGS_FINISHED)
            return;
        for (TINT i = 0; i < m_pFXData->m_pParticleSystems->m_iNumParticles; i++) {
            if (m_aParticleEffects[i].m_pEffect) {
                m_aParticleEffects[i].m_pEffect->StopLooping();
                m_aParticleEffects[i].m_pEffect->Stop();
                m_aParticleEffects[i].m_pEffect = TNULL;
            }
        }
        for (TINT i = 0; i < m_pFXData->m_pModels->m_iNumModels; i++)
            m_apModels[i]->m_uiFlags &= ~AModelInstance::FLAG_Visible;
        for (TINT i = 0; i < MAX_RUNNING_COMMANDS; i++)
            m_apRunningCommands[i] = TNULL;
    }
    m_uiFlags |= FLAGS_FINISHED;
}
