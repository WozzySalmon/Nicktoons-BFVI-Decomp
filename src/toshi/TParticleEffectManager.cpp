// Unit 0x7F0A012C-0x7F0A06DC: TParticleEffectManager, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TRandom.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"

TParticleEffectManager::TParticleEffectManager(TINT a_iMaxInstances)
{
    m_iMaxInstances = a_iMaxInstances;
    m_pEffects = TNULL;
    m_pInstances = new TParticleEffectInstance[a_iMaxInstances];
    m_pFreeInstances = TNULL;
    m_pUsedInstances = TNULL;
    m_bStealInstances = 0;
}

TParticleEffectManager::~TParticleEffectManager()
{
    if (m_pInstances != TNULL)
        TFree(m_pInstances);
}

void TParticleEffectManager::Create(TTRB *a_pTRB)
{
    m_pEffects = (TParticleEffectList *)a_pTRB->GetSymbolAddress("EffectManager");
    for (TINT i = 0; i < m_pEffects->m_iNumSettings; i++)
        m_pEffects->m_ppSettings[i]->Create();
    for (TINT i = 0; i < m_pEffects->m_iNumEffects; i++)
        m_pEffects->m_ppEffects[i]->Create();
    for (TINT i = 0; i < m_iMaxInstances - 1; i++)
        m_pInstances[i].m_pNext = &m_pInstances[i] + 1;
    for (TINT i = 1; i < m_iMaxInstances; i++)
        m_pInstances[i].m_pPrev = &m_pInstances[i] - 1;
    m_pInstances[0].m_pPrev = TNULL;
    m_pInstances[m_iMaxInstances - 1].m_pNext = TNULL;
    m_pUsedInstances = TNULL;
    m_pLastUsed = TNULL;
    m_pFreeInstances = m_pInstances;
}

void TParticleEffectManager::ClearInstanceLists()
{
    m_pEffects = TNULL;
    m_pFreeInstances = TNULL;
    m_pUsedInstances = TNULL;
}

void TParticleEffectManager::StopAllEffects()
{
    TParticleEffectInstance *pInstance = m_pUsedInstances;
    while (pInstance != TNULL) {
        TParticleEffectInstance *pNext = pInstance->m_pNext;
        pInstance->StopInstant();
        pInstance = pNext;
    }
    Update(0.0f);
}

void TParticleEffectManager::StopAllEffects(TParticleEffect *a_pEffect)
{
    TParticleEffectInstance *pInstance = m_pUsedInstances;
    while (pInstance != TNULL) {
        TParticleEffectInstance *pNext = pInstance->m_pNext;
        if (pInstance->m_pEffect == a_pEffect)
            pInstance->StopInstant();
        pInstance = pNext;
    }
    Update(0.0f);
}

void TParticleEffectManager::StopStealableEffectInstance()
{
    if (m_bStealInstances != 0) {
        TParticleEffectInstance *pInstance = m_pUsedInstances;
        while (pInstance != TNULL) {
            if (pInstance->m_pEffect->IsStealable() && pInstance->m_pEffect->IsStealable()) { // tested twice in the original
                pInstance->StopInstant();
                RemoveInstanceFromUsed(pInstance);
                return;
            }
            pInstance = pInstance->m_pNext;
        }
        m_bStealInstances = 0;
    }
}

void TParticleEffectManager::AddToEndOfUsedList(TParticleEffectInstance *a_pInstance)
{
    if (m_pLastUsed == TNULL) {
        a_pInstance->m_pPrev = TNULL;
        a_pInstance->m_pNext = TNULL;
        m_pUsedInstances = a_pInstance;
        m_pLastUsed = a_pInstance;
    } else {
        a_pInstance->m_pPrev = m_pLastUsed;
        m_pLastUsed->m_pNext = a_pInstance;
        a_pInstance->m_pNext = TNULL;
        m_pLastUsed = a_pInstance;
    }
}

TParticleEffectInstance *TParticleEffectManager::StartEffect(TParticleEffect *a_pEffect)
{
    TParticleEffectInstance *pInstance = m_pFreeInstances;
    if (pInstance == TNULL)
        return TNULL;
    m_pFreeInstances = pInstance->m_pNext;
    pInstance->Init(a_pEffect);
    AddToEndOfUsedList(pInstance);
    m_bStealInstances = m_bStealInstances || a_pEffect->IsStealable();
    return pInstance;
}

void TParticleEffectManager::RemoveInstanceFromUsed(TParticleEffectInstance *a_pInstance)
{
    if (a_pInstance->m_pPrev != TNULL)
        a_pInstance->m_pPrev->m_pNext = a_pInstance->m_pNext;
    if (a_pInstance->m_pNext != TNULL)
        a_pInstance->m_pNext->m_pPrev = a_pInstance->m_pPrev;
    if (m_pUsedInstances == a_pInstance)
        m_pUsedInstances = a_pInstance->m_pNext;
    if (m_pLastUsed == a_pInstance)
        m_pLastUsed = a_pInstance->m_pPrev;
    TParticleEffectInstance *pNext = m_pFreeInstances;
    a_pInstance->m_pNext = pNext;
    if (pNext != TNULL)
        pNext->m_pPrev = a_pInstance;
    m_pFreeInstances = a_pInstance;
    a_pInstance->m_pPrev = TNULL;
}

void TParticleEffectManager::Update(TFLOAT a_fDeltaTime)
{
    TParticleEffectInstance *pInstance = m_pUsedInstances;
    while (pInstance != TNULL) {
        TParticleEffectInstance *pNext = pInstance->m_pNext;
        if (!pInstance->Update(a_fDeltaTime)) {
            RemoveInstanceFromUsed(pInstance);
        }
        pInstance = pNext;
    }
}

TINT TParticleEffectManager::FindEffect(const TCHAR *a_szName)
{
    for (TINT i = 0; i < m_pEffects->m_iNumEffects; i++) {
        if (TStringManager::String8CompareNoCase(m_pEffects->m_ppEffects[i]->m_szName, a_szName, -1) == 0)
            return i;
    }
    return -1;
}

TParticleEffect *TParticleEffectManager::GetEffect(TINT a_iEffect)
{
    if (a_iEffect < 0 || a_iEffect >= m_pEffects->m_iNumEffects)
        return TNULL;
    return m_pEffects->m_ppEffects[a_iEffect];
}
