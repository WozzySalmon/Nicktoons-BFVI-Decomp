// Unit 0x7F09E480-0x7F09EC88: TGenericParticlesSettings, as in OpenToshi.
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

// From RGBA to the ARGB of the GameCube's vertex colours.
TUINT32 TGenericParticlesSettings::ConvertColourToSKUColour(TUINT32 a_uiColour)
{
    return (a_uiColour << 8) | (a_uiColour >> 24);
}

void TGenericParticlesSettings::Create()
{
    if (m_pPositionInit)
        m_pPositionInit->Create();
    if (m_pVelocityInit)
        m_pVelocityInit->Create();
    if (m_pLifeLostInit)
        m_pLifeLostInit->Create();
    if (m_pMassInit)
        m_pMassInit->Create();
    if (m_pSizeInit)
        m_pSizeInit->Create();
    if (m_pUVInit)
        m_pUVInit->Create();
    if (m_pColourInit)
        m_pColourInit->Create();
    for (TParticleAffector *pAffector = m_pAffectors; pAffector != TNULL; pAffector = pAffector->m_pNext)
        pAffector->Create();
    if (m_pKeys78)
        m_pKeys78->Link();
    if (m_pColourKeys)
        m_pColourKeys->Link();
    if (m_pMassKeys)
        m_pMassKeys->Link();
    if (m_pKeys84)
        m_pKeys84->Link();
    if (m_pSizeKeys)
        m_pSizeKeys->Link();
    if (m_pUVKeys)
        m_pUVKeys->Link();
    if (m_pEventKeys)
        m_pEventKeys->Link();
    m_uiBuffers = 0x3F3;
    if (m_pRibbonSettings && m_pRibbonSettings->m_uiForwardDir != 0)
        m_uiBuffers = 0x7F3;
    if (HasFlag(FLAGS_ROTATIONS)) {
        if (m_pQuadSettings)
            m_pQuadSettings->Init();
        if (m_pBillboardSettings)
            m_pBillboardSettings->Init();
    }
    TParticleSystem *pSystem = TParticleSystem::GetSingleton();
    m_iMaterial = pSystem->m_pMaterialManager->FindMaterial(m_szMaterial);
    if (m_szModel) {
        m_iModel = pSystem->m_pModelManager->FindModel(m_szModel);
        m_iMaterial = -1;
    }
}

void TGenericParticlesSettings::InitParticles(TGenericParticles *a_pParticles, TINT a_iStartParticle, TINT a_iEndParticle, TBOOL a_bInitLife)
{
    if (a_iStartParticle == a_iEndParticle)
        return;
    TParticleInit::sm_pCurParticles = a_pParticles;
    if (m_pPositionInit && HasBuffer(TGenericParticles::FLAGS_POSITION) == TTRUE)
        m_pPositionInit->Init(&a_pParticles->m_avPosition, a_iStartParticle, a_iEndParticle);
    if (m_pVelocityInit && HasBuffer(TGenericParticles::FLAGS_VELOCITY) == TTRUE)
        m_pVelocityInit->Init(&a_pParticles->m_avVelocity, a_iStartParticle, a_iEndParticle);
    if (m_pLifeLostInit && a_bInitLife == TTRUE && HasBuffer(TGenericParticles::FLAGS_LIFE) == TTRUE) {
        m_pLifeLostInit->Init(&a_pParticles->m_afLifeLostPerSec, a_iStartParticle, a_iEndParticle);
        for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
            a_pParticles->m_afLife[i] = 0.0f;
    }
    if (m_pSizeInit && HasBuffer(TGenericParticles::FLAGS_SIZE) == TTRUE) {
        m_pSizeInit->Init(&a_pParticles->m_afSize, a_iStartParticle, a_iEndParticle);
        if (m_pSizeKeys) {
            for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
                a_pParticles->m_apCurSizeKey[i] = 0;
        }
    }
    if (m_pMassInit && HasBuffer(TGenericParticles::FLAGS_MASS) == TTRUE)
        m_pMassInit->Init(&a_pParticles->m_afMass, a_iStartParticle, a_iEndParticle);
    if (m_pUVInit && HasBuffer(TGenericParticles::FLAGS_UVINDEX) == TTRUE)
        m_pUVInit->Init(&a_pParticles->m_aiUVIndex, a_iStartParticle, a_iEndParticle);
    if (m_pColourInit && HasBuffer(TGenericParticles::FLAGS_COLOUR) == TTRUE) {
        m_pColourInit->Init(&a_pParticles->m_auiColour, a_iStartParticle, a_iEndParticle);
        if (m_pColourKeys) {
            for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
                a_pParticles->m_apCurColourKey[i] = 0;
        }
    }
    if (m_pEventKeys) {
        for (TINT i = a_iStartParticle; i < a_iEndParticle; i++)
            a_pParticles->m_auiEventIndex[i] = 0;
    }
    TParticleInit::sm_pCurParticles = TNULL;
}

void TQuadRenderSettings::Init()
{
    TRandom oRandom;
    for (TINT i = 0; i < m_iNumRotations; i++)
        m_afRotations[i] = TMath::Lerp(m_fMinRotation, m_fMaxRotation, oRandom.GetFloat());
}

void TBillboardQuadRenderSettings::Init()
{
    TRandom oRandom;
    for (TINT i = 0; i < m_iNumRotations; i++) {
        m_afRotationsX[i] = TMath::Lerp(m_fMinX, m_fMaxX, oRandom.GetFloat());
        m_afRotationsY[i] = TMath::Lerp(m_fMinY, m_fMaxY, oRandom.GetFloat());
        m_afRotationsZ[i] = TMath::Lerp(m_fMinZ, m_fMaxZ, oRandom.GetFloat());
    }
}
