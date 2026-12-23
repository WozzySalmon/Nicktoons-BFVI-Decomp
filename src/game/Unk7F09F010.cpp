// Unit 0x7F09F010-0x7F09F15C: TParticleAffectorCappedSpeedDrag, as in OpenToshi.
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

extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf

void TParticleAffectorCappedSpeedDrag::Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fScale = 1.0f - a_pData->m_afValues[0] * a_fDeltaTime;
    if (!(a_pData->m_afValues[1] <= 0.0f)) {
        TFLOAT fMinSpeedSq = a_pData->m_afValues[1] * a_pData->m_afValues[1];
        for (TINT i = a_iStart; i < a_iEnd; i++) {
            TVector4 &rVelocity = a_pParticles->m_avVelocity[i];
            TFLOAT fSpeed = rVelocity.MagnitudeSq();
            if (!(fSpeed <= fMinSpeedSq)) {
                fSpeed = fn_7F1E897C(fSpeed);
                TFLOAT fNewSpeed = TMath::Max(fSpeed * fScale, a_pData->m_afValues[1]);
                rVelocity.Multiply(fNewSpeed / fSpeed);
            }
        }
    } else {
        for (TINT i = a_iStart; i < a_iEnd; i++)
            a_pParticles->m_avVelocity[i].Multiply(fScale);
    }
}
