// Unit 0x7F140DF0-0x7F1413B4: random speeds for things that are dropped.
#include <new>
#include "game/ARandom.h"
#include "toshi/TRandom.h"
#include "toshi/TVector4.h"

TVector4 &Fn7F140DF0(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F140DF0");
TVector4 &Fn7F140DF0(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TVector4 oVec;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    oVec = TVector4::VEC_ZERO;

    TFLOAT fMin = a_fUnk1 / a_iUnk2;
    TFLOAT fMax = a_fUnk1 / a_iUnk1;
    oVec.x = ((fMax - fMin) * pRandom->GetFloat() + fMin) * a_pcBox->x;

    fMin = -a_fUnk2;
    fMax = -a_fUnk2 / a_iUnk1;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    pRandom->GetFloat();
    oVec.z = a_pcBox->z;

    a_rOut = oVec;
    return a_rOut;
}

TVector4 Fn7F141030(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2) __asm__("fn_7F141030");
TVector4 Fn7F141030(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2)
{
    TVector4 oVec = TVector4::VEC_ZERO;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TFLOAT fMin, fMax;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fUnk1 / a_iUnk1;
        fMax = -a_fUnk1 / a_iUnk2;
    } else {
        fMin = a_fUnk1 / a_iUnk2;
        fMax = a_fUnk1 / a_iUnk1;
    }
    oVec.x = (fMax - fMin) * pRandom->GetFloat() + fMin;

    fMin = -a_fUnk2;
    fMax = -a_fUnk2 / a_iUnk1;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fUnk1 / a_iUnk1;
        fMax = -a_fUnk1 / a_iUnk2;
    } else {
        fMin = a_fUnk1 / a_iUnk2;
        fMax = a_fUnk1 / a_iUnk1;
    }
    oVec.z = (fMax - fMin) * pRandom->GetFloat() + fMin;

    return oVec;
}
