// Unit 0x7F0A012C-0x7F0A0CA0: TParticleEffectManager, TParticleInit and
// TParticleInitColour, as in OpenToshi.

#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TRandom.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"

void TParticleEffectManager::ClearInstanceLists()
{
    m_pEffects = TNULL;
    m_pFreeInstances = TNULL;
    m_pUsedInstances = TNULL;
}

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

void TParticleInit::Create()
{
    switch (m_pData->m_eType) {
    case TYPEV4_FIXED:
        m_fnInit = (t_InitFn)TParticleInitV4::InitFixed;
        break;
    case TYPEV4_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitV4::InitMinMax;
        break;
    case TYPEV4_RANDDIR:
        m_fnInit = (t_InitFn)TParticleInitV4::InitRandDir;
        break;
    case TYPEV4_DIRTOWARDSCENTER:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirTowardsCenter;
        break;
    case TYPEV4_DIRAWAYFROMCENTER:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirAwayFromCenter;
        break;
    case TYPEV4_DIRINCONE2:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirInCone2;
        break;
    case TYPEV4_DIRINCONE:
        m_fnInit = (t_InitFn)TParticleInitV4::InitDirInCone;
        break;
    case TYPEV4_SPHEREAREA:
        m_fnInit = (t_InitFn)TParticleInitV4::InitSphereArea;
        break;
    case TYPEV4_RANDDIR2:
        m_fnInit = (t_InitFn)TParticleInitV4::InitRandDir;
        break;
    case TYPEV4_CUBESURFACE:
        m_fnInit = (t_InitFn)TParticleInitV4::InitCubeSurface;
        break;
    case TYPEV4_CIRCLEAREA:
        m_fnInit = (t_InitFn)TParticleInitV4::InitCircleArea;
        break;
    case TYPEV4_CIRCLESURFACE:
        m_fnInit = (t_InitFn)TParticleInitV4::InitCircleSurface;
        break;
    case TYPEV4_CONEAREA:
        m_fnInit = (t_InitFn)TParticleInitV4::InitConeArea;
        break;
    case TYPEFLOAT_FIXED:
        m_fnInit = (t_InitFn)TParticleInitFloat::InitFixed;
        break;
    case TYPEFLOAT_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitFloat::InitMinMax;
        break;
    case TYPEFLOAT_FROMSIZE:
        m_fnInit = (t_InitFn)TParticleInitFloat::InitFromSize;
        break;
    case TYPEINT_FIXED:
        m_fnInit = (t_InitFn)TParticleInitInt32::InitFixed;
        break;
    case TYPEINT_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitInt32::InitMinMax;
        break;
    case TYPECOLOUR_FIXED:
        m_fnInit = (t_InitFn)TParticleInitColour::InitFixed;
        ((TParticleInitColour::FixedData *)m_pData)->ConvertColourToSKUColour();
        break;
    case TYPECOLOUR_MINMAX:
        m_fnInit = (t_InitFn)TParticleInitColour::InitMinMax;
        ((TParticleInitColour::MinMaxData *)m_pData)->ConvertColourToSKUColour();
        break;
    }
}

void TParticleInitColour::FixedData::ConvertColourToSKUColour()
{
    m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_uiColour);
}

void TParticleInitColour::MinMaxData::ConvertColourToSKUColour()
{
    m_uiMin = TGenericParticlesSettings::ConvertColourToSKUColour(m_uiMin);
    m_uiMax = TGenericParticlesSettings::ConvertColourToSKUColour(m_uiMax);
}

TRandom lbl_800CCD90;

void TParticleInitColour::InitFixed(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FixedData *a_pData)
{
    TUINT32 uiColour = a_pData->m_uiColour;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = uiColour;
}

void TParticleInitColour::InitMinMax(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, MinMaxData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fRandom = lbl_800CCD90.GetFloat();
        union {
            TUINT32 m_uiColour;
            TUINT8 m_aBytes[4];
        } oColour;
        oColour.m_aBytes[0] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_aMin[0], (TFLOAT)a_pData->m_aMax[0], fRandom);
        oColour.m_aBytes[1] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_aMin[1], (TFLOAT)a_pData->m_aMax[1], fRandom);
        oColour.m_aBytes[2] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_aMin[2], (TFLOAT)a_pData->m_aMax[2], fRandom);
        oColour.m_aBytes[3] = (TUINT8)TMath::Lerp((TFLOAT)a_pData->m_aMin[3], (TFLOAT)a_pData->m_aMax[3], fRandom);
        a_pBuffer->At(i) = oColour.m_uiColour;
    }
}
