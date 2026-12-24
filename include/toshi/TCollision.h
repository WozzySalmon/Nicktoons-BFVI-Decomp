#ifndef TOSHI_TCOLLISION_H
#define TOSHI_TCOLLISION_H

#include "toshi/TMatrix44.h"
#include "toshi/TPlane.h"
#include "toshi/TVector4.h"

// The collision tests of boxes that BFVI's collision objects use: later forms
// of TMath's (toshi/TMath.h). A box is its centre and half its size.
// OpenToshi's class of this name has the same six functions in the same order.
// Code in game/Unk7F18EDFC.cpp.
class TCollision {
public:
    // Whether two boxes touch.
    static TBOOL AABBvsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfSize1, const TVector4 &a_rcCenter2,
                      const TVector4 &a_rcHalfSize2);
    // The first box moving along a_rcDirection against the second one: TTRUE if
    // they meet before a_rfDistance (then the distance and the side's normal).
    static TBOOL AABBSweptvsAABB(const TVector4 &a_rcCenter1, const TVector4 &a_rcHalfSize1, const TVector4 &a_rcDirection,
                      const TVector4 &a_rcCenter2, const TVector4 &a_rcHalfSize2, TVector4 &a_rNormal,
                      TFLOAT &a_rfDistance);
    // A box moving along a_rcDirection against a plane: 0 if it doesn't reach it
    // before a_rfDistance, 1 if it does (then the distance), 2 if it already
    // touches it.
    static TINT AABBSweptvsPlane(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                     const TPlane &a_rcPlane, TFLOAT &a_rfDistance);
    // A box moving along a_rcDirection against a triangle: TTRUE if it hits it
    // before a_rfDistance (then the distance).
    static TBOOL AABBSweptvsTriangle(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                      const TVector4 *const *a_ppVertices, TFLOAT &a_rfDistance);
    // The box around a box and where it is after moving a_fDistance along
    // a_rcDirection.
    static void AABBSweptArea(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                     TFLOAT a_fDistance, TVector4 &a_rOutCenter, TVector4 &a_rOutHalfSize);
    // Whether a box and a turned box touch.
    static TBOOL AABBvsOBB(const TVector4 &a_rcCenter1, TVector4 a_vHalfSize1, TVector4 a_vCenter2,
                      const TMatrix44 &a_rcMatrix2, const TVector4 &a_rcHalfSize2) __asm__("fn_7F18F8C0");
};

#endif
