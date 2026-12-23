// Unit 0x7F171DD4: TVector2, as in Nicktoons Unite!.
#include <new>
#include "toshi/TVector2.h"
#include "toshi/TMath.h"

extern "C" TFLOAT fn_7F1E897C(TFLOAT a_fValue); // sqrtf

const TVector2 TVector2::VEC_ZERO(0, 0);

const TVector2 TVector2::VEC_POSX(1, 0);

const TVector2 TVector2::VEC_POSY(0, 1);

const TVector2 TVector2::VEC_NEGX(-1, 0);

const TVector2 TVector2::VEC_NEGY(0, -1);

TFLOAT TVector2::Magnitude() const
{
    return fn_7F1E897C(x * x + y * y);
}

// Functions the linker left out (their constants are in .rodata); what they did
// is a guess from OpenBarnyard's TVector2.
static TSTRIPPED void TVector2_Divide(TVector2 &a_rVec, TFLOAT a_fScalar)
{
    TFLOAT fRatio = 1.0f / a_fScalar;
    a_rVec.x *= fRatio;
    a_rVec.y *= fRatio;
}

static TSTRIPPED void TVector2_SetUnitY(TVector2 &a_rVec)
{
    a_rVec.Set(0.0f, 1.0f);
}

TFLOAT TVector2::NormalizeMag()
{
    TFLOAT fMagSq = x * x + y * y;
    TFLOAT fMag = 0.0f;
    if (fMagSq == 0.0f) {
        Set(1.0f, 0.0f);
    } else {
        TFLOAT fOneOverMag = 1.0f / fn_7F1E897C(fMagSq);
        fMag = 1.0f / fOneOverMag;
        Set(x * fOneOverMag, y * fOneOverMag);
    }
    return fMag;
}

static TSTRIPPED void TVector2_SetUnitX(TVector2 &a_rVec)
{
    a_rVec.Set(1.0f, 0.0f);
}

static TSTRIPPED void TVector2_SetZero(TVector2 &a_rVec)
{
    a_rVec.Set(0.0f, 0.0f);
}

void TVector2::Rotate(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT fNewX = x * fCos + y * fSin;
    y = y * fCos - x * fSin;
    x = fNewX;
}
