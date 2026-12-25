// Unit 0x7F171DD4: TVector2, as in Nicktoons Unite!.
#include <new>
#include "toshi/TVector2.h"
#include "toshi/TMath.h"

extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue); // sqrtf

const TVector2 TVector2::VEC_ZERO(0, 0);

const TVector2 TVector2::VEC_POSX(1, 0);

const TVector2 TVector2::VEC_POSY(0, 1);

const TVector2 TVector2::VEC_NEGX(-1, 0);

const TVector2 TVector2::VEC_NEGY(0, -1);

TFLOAT TVector2::Magnitude() const
{
    return __ieee754_sqrtf(x * x + y * y);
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

// TMath's OneOverSqrt (OpenToshi) and the same for a plain number; inlines, or
// their 1.0f is loaded elsewhere.
static inline TFLOAT OneOverSqrt(TFLOAT a_fX) { return 1.0f / __ieee754_sqrtf(a_fX); }
static inline TFLOAT OneOver(TFLOAT a_fX) { return 1.0f / a_fX; }

TFLOAT TVector2::NormalizeMag()
{
    TFLOAT fMag = MagnitudeSq();
    if (fMag != 0.0f) {
        fMag = OneOverSqrt(fMag);
        Multiply(fMag);
        return OneOver(fMag);
    }
    Set(1.0f, 0.0f);
    return 0.0f;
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
