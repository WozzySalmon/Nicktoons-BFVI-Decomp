// Unit 0x7F09F514-0x7F09F680: TParticleAffectorPushPull, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"

void TParticleAffectorPushPull::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TVector4 vTarget(a_pData->m_afValues[0], a_pData->m_afValues[1], a_pData->m_afValues[2], 0.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rPosition = a_pParticles->m_avPosition[i];
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 vDir;
        vDir.Substract(vTarget, rPosition);
        vDir.Normalise();
        vDir.Multiply(a_pData->m_afValues[3] * a_fDeltaTime);
        TVector4 vAccel;
        vAccel.Divide(vDir, a_pParticles->m_afMass[i]);
        rVelocity.x += vAccel.x;
        rVelocity.y += vAccel.y;
        rVelocity.z += vAccel.z;
    }
}
