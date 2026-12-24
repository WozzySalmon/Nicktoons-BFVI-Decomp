// Unit 0x7F09F15C-0x7F09F24C: TParticleAffectorDrag, as in OpenToshi.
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

void TParticleAffectorDrag::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fDrag = a_pData->m_afValues[0] * a_fDeltaTime;
    TMath::Clip(fDrag, -1.0f, 1.0f);
    TVector4 vScale(fDrag, fDrag, fDrag, 0.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
        TVector4 vDrag;
        vDrag.Multiply(rVelocity, vScale);
        rVelocity.x -= vDrag.x;
        rVelocity.y -= vDrag.y;
        rVelocity.z -= vDrag.z;
    }
}
