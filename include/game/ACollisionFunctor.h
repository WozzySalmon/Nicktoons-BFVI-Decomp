#ifndef GAME_ACOLLISIONFUNCTOR_H
#define GAME_ACOLLISIONFUNCTOR_H

#include "toshi/Defines.h"

class TString8;
class TUnk7F082750;
class TVector4;

// The callbacks of a collision query (OpenToshi's ACollisionFunctor):
// filters the polygons and objects that are hit and is told about the
// accepted ones. All but HitIgnorableObject are in game/Unk7F07A4C8.cpp.
class ACollisionFunctor {
public:
    // TTRUE rejects the polygon (a_pTriangle: its corners, TNULL when it
    // isn't from a mesh).
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
    virtual TBOOL HitNonSolidObject(TUnk7F082750 *a_pObject);
    virtual void HitGroup(const TString8 &a_rcGroupName, TINT a_iUnk);
    // TTRUE skips the object (in game/Unk7F086CEC.cpp).
    virtual TBOOL HitIgnorableObject(TUnk7F082750 *a_pObject);
    virtual void AABBSweptHitPoly(const TVector4 *a_pTriangle, TFLOAT a_fDistance);
};

#endif
