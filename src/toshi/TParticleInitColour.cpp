// Unit 0x7F0A090C-0x7F0A0CA0: TParticleInitColour, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TRandom.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"

void TParticleInitColour::FixedData::ConvertColourToSKUColour()
{
    m_uiColour = TGenericParticlesSettings::ConvertColourToSKUColour(m_uiColour);
}

void TParticleInitColour::MinMaxData::ConvertColourToSKUColour()
{
    m_uiMin = TGenericParticlesSettings::ConvertColourToSKUColour(m_uiMin);
    m_uiMax = TGenericParticlesSettings::ConvertColourToSKUColour(m_uiMax);
}

TRandom g_oInitColourRandom;

void TParticleInitColour::InitFixed(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FixedData *a_pData)
{
    TUINT32 uiColour = a_pData->m_uiColour;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = uiColour;
}

void TParticleInitColour::InitMinMax(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, MinMaxData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fRandom = g_oInitColourRandom.GetFloat();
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
