// Unit 0x7F140DF0-0x7F1413B4: random speeds for things that are dropped.
#include <new>
#include "game/ARandom.h"
#include "toshi/TRandom.h"
#include "toshi/TVector4.h"

TVector4 &RandomVelocityAlong(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iMinDivisor, TINT a_iMaxDivisor, TFLOAT a_fSpeed, TFLOAT a_fLift);
TVector4 &RandomVelocityAlong(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iMinDivisor, TINT a_iMaxDivisor, TFLOAT a_fSpeed, TFLOAT a_fLift)
{
    TVector4 oVec;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    oVec = TVector4::VEC_ZERO;

    TFLOAT fMin = a_fSpeed / a_iMaxDivisor;
    TFLOAT fMax = a_fSpeed / a_iMinDivisor;
    oVec.x = ((fMax - fMin) * pRandom->GetFloat() + fMin) * a_pcBox->x;

    fMin = -a_fLift;
    fMax = -a_fLift / a_iMinDivisor;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    pRandom->GetFloat();
    oVec.z = a_pcBox->z;

    a_rOut = oVec;
    return a_rOut;
}

TVector4 RandomVelocity(TINT a_iMinDivisor, TFLOAT a_fSpeed, TFLOAT a_fLift, TINT a_iMaxDivisor);
TVector4 RandomVelocity(TINT a_iMinDivisor, TFLOAT a_fSpeed, TFLOAT a_fLift, TINT a_iMaxDivisor)
{
    TVector4 oVec = TVector4::VEC_ZERO;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TFLOAT fMin, fMax;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fSpeed / a_iMinDivisor;
        fMax = -a_fSpeed / a_iMaxDivisor;
    } else {
        fMin = a_fSpeed / a_iMaxDivisor;
        fMax = a_fSpeed / a_iMinDivisor;
    }
    oVec.x = (fMax - fMin) * pRandom->GetFloat() + fMin;

    fMin = -a_fLift;
    fMax = -a_fLift / a_iMinDivisor;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fSpeed / a_iMinDivisor;
        fMax = -a_fSpeed / a_iMaxDivisor;
    } else {
        fMin = a_fSpeed / a_iMaxDivisor;
        fMax = a_fSpeed / a_iMinDivisor;
    }
    oVec.z = (fMax - fMin) * pRandom->GetFloat() + fMin;

    return oVec;
}
