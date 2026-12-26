// Unit 0x7F0A116C-0x7F0A29F4: TParticleInitV4 (include/toshi/TParticleInit.h).

#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TParticleInit.h"
#include "toshi/TRandom.h"
#include "toshi/TVector4.h"
#include "toshi/TMathConstants.h"


TRandom g_oInitV4Random;

void TParticleInitV4::InitFixed(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FixedData *a_pData)
{
    TVector4 v(a_pData->m_vValue.x, a_pData->m_vValue.y, a_pData->m_vValue.z, 1.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        (*a_pBuffer)[i] = v;
    }
}

void TParticleInitV4::InitMinMax(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, MinMaxData *a_pData)
{
    TVector4 vMin(a_pData->m_vMin.x, a_pData->m_vMin.y, a_pData->m_vMin.z, 1.0f);
    TVector4 vMax(a_pData->m_vMax.x, a_pData->m_vMax.y, a_pData->m_vMax.z, 1.0f);
    TVector4 vRange;
    vRange.Substract4(vMax, vMin);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*a_pBuffer)[i];
        v.x = g_oInitV4Random.GetFloat() * vRange.x + vMin.x;
        v.y = g_oInitV4Random.GetFloat() * vRange.y + vMin.y;
        v.z = g_oInitV4Random.GetFloat() * vRange.z + vMin.z;
        v.w = 1.0f;
    }
}

void TParticleInitV4::InitRandDir(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*a_pBuffer)[i];
        v.x = g_oInitV4Random.GetFloatSigned();
        v.y = g_oInitV4Random.GetFloatSigned();
        v.z = g_oInitV4Random.GetFloatSigned();
        v.Normalise();
        v.Multiply(a_pData->m_afValues[0]);
        v.w = 1.0f;
    }
}

void TParticleInitV4::InitSphereArea(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*a_pBuffer)[i];
        v.x = g_oInitV4Random.GetFloatSigned();
        v.y = g_oInitV4Random.GetFloatSigned();
        v.z = g_oInitV4Random.GetFloatSigned();
        v.Normalise();
        v.Multiply(a_pData->m_afValues[0] * g_oInitV4Random.GetFloat());
        v.w = 1.0f;
    }
}

void TParticleInitV4::InitCircleArea(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    TVector4 v(a_pData->m_afValues[0], 0.0f, 0.0f, 1.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &d = (*a_pBuffer)[i];
        d = v;
        d.x = a_pData->m_afValues[0] * g_oInitV4Random.GetFloat();
        d.RotateY(g_oInitV4Random.GetFloatSigned() * g_fPi);
        d.w = 1.0f;
    }
}

void TParticleInitV4::InitCircleSurface(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    TVector4 v(a_pData->m_afValues[0], 0.0f, 0.0f, 1.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &d = (*a_pBuffer)[i];
        d = v;
        d.RotateY(g_oInitV4Random.GetFloatSigned() * g_fPi);
        d.w = 1.0f;
    }
}

void TParticleInitV4::InitConeArea(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    TFLOAT fRadius = a_pData->m_afValues[0];
    TFLOAT fHeight = a_pData->m_afValues[1];
    TVector4 v(fRadius, 0.0f, 0.0f, 1.0f);
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &d = (*a_pBuffer)[i];
        TFLOAT fRand = g_oInitV4Random.GetFloat();
        d.x = fRadius * fRand;
        d.y = 0.0f;
        d.z = 0.0f;
        d.w = 1.0f;
        d.RotateY(g_oInitV4Random.GetFloatSigned() * g_fPi);
        d.w = 1.0f;
        fRand = 1.0f - fRand;
        fRand *= fRand;
        fRand = 1.0f - fRand;
        d.y += fHeight * fRand;
    }
}

void TParticleInitV4::InitCubeSurface(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*a_pBuffer)[i];
        TINT iFace = g_oInitV4Random.GetInt(6);
        if (iFace == 0) {
            v.x = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[0];
            v.y = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[1];
            v.z = a_pData->m_afValues[2];
        } else if (iFace == 1) {
            v.x = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[0];
            v.y = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[1];
            v.z = -a_pData->m_afValues[2];
        } else if (iFace == 2) {
            v.x = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[0];
            v.y = a_pData->m_afValues[1];
            v.z = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[2];
        } else if (iFace == 3) {
            v.x = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[0];
            v.y = -a_pData->m_afValues[1];
            v.z = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[2];
        } else if (iFace == 4) {
            v.x = a_pData->m_afValues[0];
            v.y = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[1];
            v.z = g_oInitV4Random.GetFloatSigned() * a_pData->m_afValues[2];
        } else if (iFace == 5) {
            v.x = -a_pData->m_afValues[0];
            v.y = g_oInitV4Random.GetFloat() * a_pData->m_afValues[1];
            v.z = g_oInitV4Random.GetFloat() * a_pData->m_afValues[2];
        }
        v.w = 1.0f;
    }
}

void TParticleInitV4::InitDirTowardsCenter(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    TGenericParticles *pParticles = TParticleInit::sm_pCurParticles;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*a_pBuffer)[i];
        const TVector4 &s = pParticles->m_avPosition[i];
        v.x = -s.x;
        v.y = -s.y;
        v.z = -s.z;
        v.w = s.w;
        v.Normalise();
        v.Multiply(a_pData->m_afValues[0]);
        v.w = 1.0f;
    }
}

void TParticleInitV4::InitDirAwayFromCenter(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    TGenericParticles *pParticles = TParticleInit::sm_pCurParticles;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TVector4 &v = (*a_pBuffer)[i];
        v = pParticles->m_avPosition[i];
        v.Normalise();
        v.Multiply(a_pData->m_afValues[0]);
        v.w = 1.0f;
    }
}

void TParticleInitV4::InitDirInCone2(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    TFLOAT fParam0C = a_pData->m_afValues[0];
    TFLOAT fParam10 = a_pData->m_afValues[1];
    TFLOAT fLower = a_pData->m_afValues[2];
    TFLOAT fUpper = a_pData->m_afValues[3];
    TFLOAT fRange = fUpper - fLower;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fRand = g_oInitV4Random.GetFloat();
        TVector4 &v = (*a_pBuffer)[i];
        v.x = fParam0C * fRand;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        v.RotateY(g_oInitV4Random.GetFloatSigned() * g_fPi);
        v.y = fParam10;
        v.Normalise();
        v.Multiply(g_oInitV4Random.GetFloat() * fRange + fLower);
        v.w = 1.0f;
    }
}

void TParticleInitV4::InitDirInCone(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData)
{
    TFLOAT fMinAngle = a_pData->m_afValues[0];
    TFLOAT fMaxAngle = a_pData->m_afValues[1];
    TFLOAT fMinSpeed = a_pData->m_afValues[2];
    TFLOAT fSpeedRange = a_pData->m_afValues[3] - fMinSpeed;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fAngle = g_oInitV4Random.GetFloat() * (fMaxAngle - fMinAngle) + fMinAngle;
        TVector4 &v = (*a_pBuffer)[i];
        v.Set(0.0f, -1.0f, 0.0f, 1.0f);
        v.RotateZ(fAngle);
        v.RotateY(g_oInitV4Random.GetFloatSigned() * g_fPi);
        v.Normalise();
        v.Multiply(g_oInitV4Random.GetFloat() * fSpeedRange + fMinSpeed);
        v.w = 1.0f;
    }
}
