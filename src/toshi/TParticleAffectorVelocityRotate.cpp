// Unit 0x7F09FBCC-0x7F09FC5C: TParticleAffectorVelocityRotate, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

void TParticleAffectorVelocityRotate::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avVelocity[i];
        v.RotateX(a_pData->m_afValues[0]);
        v.RotateY(a_pData->m_afValues[1]);
        v.RotateZ(a_pData->m_afValues[2]);
    }
}
