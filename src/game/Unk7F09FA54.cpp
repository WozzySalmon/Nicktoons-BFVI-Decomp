// Unit 0x7F09FA54-0x7F09FAFC: TParticleAffectorRotateAroundEmitter (the y axis), as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

void TParticleAffectorRotateAroundEmitter::UpdateY(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pData->m_afValues[0] * a_fDeltaTime, fSin, fCos);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avPosition[i];
        TFLOAT fX = v.x;
        TFLOAT fZ = v.z;
        TFLOAT fNewX = fX * fCos + fZ * fSin;
        TFLOAT fNewZ = fZ * fCos - fX * fSin;
        v.x = fNewX;
        v.z = fNewZ;
    }
}
