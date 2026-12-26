// Unit 0x7F0A0CA0-0x7F0A0EE0: TParticleInitFloat (include/toshi/TParticleInit.h).

#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TParticleInit.h"
#include "toshi/TRandom.h"

TRandom g_oInitFloatRandom;

void TParticleInitFloat::InitFixed(TParticleFloatBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData)
{
    TFLOAT fValue = a_pData->m_fValue;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = fValue;
}

void TParticleInitFloat::InitMinMax(TParticleFloatBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData)
{
    TFLOAT fMin = a_pData->m_fValue;
    TFLOAT fMax = a_pData->m_fMax;
    TFLOAT fRange = fMax - fMin;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = g_oInitFloatRandom.GetFloat() * fRange + fMin;
}

void TParticleInitFloat::InitFromSize(TParticleFloatBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData)
{
    TFLOAT fScale = a_pData->m_fValue;
    TGenericParticles *pParticles = TParticleInit::sm_pCurParticles;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = pParticles->GetSizes().At(i) * fScale;
}
