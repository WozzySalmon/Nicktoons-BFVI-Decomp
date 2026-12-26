// Unit 0x7F09FC5C-0x7F09FD08: TParticleEffect, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

void TParticleEffect::Create()
{
    for (TINT16 i = 0; i < m_iNumSystems; i++) {
        GetSystem(i).m_pKeys->Link();
        TParticleKeyframeTimeline *pKeys = GetSystem(i).m_pKeys;
        for (TINT j = 1; j < pKeys->m_iNumLoopKeyframes; j++)
            ((TParticleKeyframe::ParticleSystemData *)pKeys->m_aLoopKeyframes[j]->m_pData)->m_pPrevKey = pKeys->m_aLoopKeyframes[j - 1];
    }
}
