#ifndef TOSHI_TMATHCONSTANTS_H
#define TOSHI_TMATHCONSTANTS_H

#include "toshi/Defines.h"

// The maths constants (toshi/TMath.cpp). Other files read them from memory: the
// compiler only builds a constant's value into the code of the file that defines it.
extern const TFLOAT g_fPi;
extern const TFLOAT g_fHalfPi;
extern const TFLOAT g_fTwoPi;
extern const TFLOAT g_fInvPi;
extern const TFLOAT g_fInvTwoPi;
extern const TFLOAT g_fE;
extern const TFLOAT g_fSqrt2;
extern const TFLOAT g_fSqrtHalf;
extern const TFLOAT g_fMinFloat; // the smallest above 0
extern const TFLOAT g_fMaxFloat;
extern const TFLOAT g_fEpsilon;
extern const TINT g_iMinInt;
extern const TINT g_iMaxInt;
extern const TUINT g_uiMaxUInt;

#endif
