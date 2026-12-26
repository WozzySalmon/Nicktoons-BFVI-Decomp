// Unit 0x7F0A0EE0-0x7F0A103C: TParticleInitInt32 (include/toshi/TParticleInit.h).

#include <new>
#include "toshi/TParticleInit.h"
#include "toshi/TRandom.h"

TRandom g_oInitInt32Random;

void TParticleInitInt32::InitFixed(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData)
{
    TUINT32 uiValue = a_pData->m_uiValue;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = uiValue;
}

void TParticleInitInt32::InitMinMax(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData)
{
    TINT iMin = a_pData->m_uiValue;
    TINT iMax = a_pData->m_uiMax;
    for (TINT i = a_iStart; i < a_iEnd; i++)
        a_pBuffer->At(i) = g_oInitInt32Random.GetInt(iMax - iMin) + iMin;
}
