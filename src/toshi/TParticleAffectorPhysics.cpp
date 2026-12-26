// Unit 0x7F09F450-0x7F09F514: TParticleAffectorPhysics, as in OpenToshi.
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

void TParticleAffectorPhysics::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 &rPosition = a_pParticles->m_avPosition[i];
        TVector4 vMove;
        vMove.Multiply(rVelocity, a_fDeltaTime);
        rPosition.Add(vMove);
    }
}
