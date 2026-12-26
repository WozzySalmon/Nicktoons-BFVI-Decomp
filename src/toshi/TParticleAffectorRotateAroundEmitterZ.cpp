// Unit 0x7F09FAFC-0x7F09FBCC: TParticleAffectorRotateAroundEmitter (the z axis), as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

void TParticleAffectorRotateAroundEmitter::UpdateZ(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_pData->m_afValues[0] * a_fDeltaTime, fSin, fCos);
    TFLOAT fPivotX = a_pParticles->m_oTransform.m_f41;
    TFLOAT fPivotY = a_pParticles->m_oTransform.m_f42;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = a_pParticles->m_avPosition[i];
        v.x -= fPivotX;
        v.y -= fPivotY;
        TFLOAT fX = v.x;
        TFLOAT fY = v.y;
        TFLOAT fNewX = fX * fCos - fY * fSin;
        TFLOAT fNewY = fX * fSin + fY * fCos;
        v.x = fPivotX + fNewX;
        v.y = fPivotY + fNewY;
    }
}

void TParticleAffectorRotateAroundEmitter::UpdateCustom(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData) {}
