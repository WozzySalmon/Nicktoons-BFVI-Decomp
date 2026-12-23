// Unit 0x7F09F24C-0x7F09F450: TParticleAffectorForce, as in OpenToshi.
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

void TParticleAffectorForce::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TVector4 vForce(a_pData->m_afValues[0], a_pData->m_afValues[1], a_pData->m_afValues[2], 0.0f);
    vForce.Multiply(a_pData->m_afValues[3] * a_fDeltaTime);
    TFLOAT fGravity = a_pData->m_afValues[4] * a_fDeltaTime;
    if (!(vForce.x > 0.01f) && !(vForce.y > 0.01f) && !(vForce.z > 0.01f) && !(vForce.x < -0.01f) && !(vForce.y < -0.01f) && !(vForce.z < -0.01f)) {
        TVector4 vAccel(0.0f, fGravity, 0.0f, 0.0f);
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
            rVelocity.x += vAccel.x;
            rVelocity.y += vAccel.y;
            rVelocity.z += vAccel.z;
        }
    } else {
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
            TVector4 vAccel;
            vAccel.Divide(vForce, a_pParticles->m_afMass[i]);
            vAccel.y += fGravity;
            rVelocity.x += vAccel.x;
            rVelocity.y += vAccel.y;
            rVelocity.z += vAccel.z;
        }
    }
}
