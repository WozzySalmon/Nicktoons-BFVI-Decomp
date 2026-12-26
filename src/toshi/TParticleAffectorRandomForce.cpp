// Unit 0x7F09F680-0x7F09F98C: TParticleAffectorRandomForce, as in OpenToshi.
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

TRandom g_oRandomForceRandom;

void TParticleAffectorRandomForce::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fMinX = a_pData->m_afValues[0];
    TFLOAT fMinY = a_pData->m_afValues[1];
    TFLOAT fMinZ = a_pData->m_afValues[2];
    TFLOAT fMaxX = a_pData->m_afValues[3];
    TFLOAT fMaxY = a_pData->m_afValues[4];
    TFLOAT fMaxZ = a_pData->m_afValues[5];
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 vForce;
        vForce.x = g_oRandomForceRandom.GetFloatMinMax(fMinX, fMaxX);
        vForce.y = g_oRandomForceRandom.GetFloatMinMax(fMinY, fMaxY);
        vForce.z = g_oRandomForceRandom.GetFloatMinMax(fMinZ, fMaxZ);
        vForce.Multiply(a_fDeltaTime / a_pParticles->m_afMass[i]);
        rVelocity.Add(vForce);
    }
}
