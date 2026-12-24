// Unit 0x7F09F98C-0x7F09FA54: TParticleAffectorRotateAroundEmitter (the x axis), as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

void TParticleAffectorRotateAroundEmitter::UpdateX(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pData->m_afValues[0] * a_fDeltaTime, fSin, fCos);
    TFLOAT fPivotY = a_pParticles->m_oTransform.m_f41;
    TFLOAT fPivotZ = a_pParticles->m_oTransform.m_f42;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avPosition[i];
        v.y -= fPivotY;
        v.z -= fPivotZ;
        TFLOAT fY = v.y;
        TFLOAT fZ = v.z;
        TFLOAT fNewY = fY * fCos - fZ * fSin;
        TFLOAT fNewZ = fZ * fCos + fY * fSin;
        v.y = fPivotY + fNewY;
        v.z = fPivotZ + fNewZ;
    }
}
