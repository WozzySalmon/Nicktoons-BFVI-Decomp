#ifndef GAME_ACOLLISIONFUNCTOR_H
#define GAME_ACOLLISIONFUNCTOR_H

#include "toshi/Defines.h"

class TString8;
class ACollisionObject;
class TVector4;

// The callbacks of a collision query (OpenToshi's ACollisionFunctor):
// filters the polygons and objects that are hit and is told about the
// accepted ones. All but HitIgnorableObject are in game/AUsePromptManager.cpp.
class ACollisionFunctor {
public:
#ifdef ACOLLISIONFUNCTOR_DEFINE_INLINES
    // As in the original: all inline, so the first file whose table needs them
    // has their code, after its own.
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle) { return TFALSE; }
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal) { return TFALSE; }
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal) { return TFALSE; }
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject) { return TFALSE; }
    virtual void HitGroup(const TString8 &a_rcGroupName, TINT a_iGroupMask) {}
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject) TSTRIPPED;
    virtual void AABBSweptHitPoly(const TVector4 *a_pTriangle, TFLOAT a_fDistance) {}
#else
    // TTRUE rejects the polygon (a_pTriangle: its corners, TNULL when it
    // isn't from a mesh).
    virtual TBOOL PreFilterSweptAABBPoly(const TVector4 &a_rcNormal, const TVector4 *a_pTriangle);
    virtual TBOOL PreFilterSweptSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterSpherePoly(const TVector4 &a_rcNormal);
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pObject);
    virtual void HitGroup(const TString8 &a_rcGroupName, TINT a_iGroupMask);
    // TTRUE skips the object (in game/AFloorFunctor.cpp).
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
    virtual void AABBSweptHitPoly(const TVector4 *a_pTriangle, TFLOAT a_fDistance);
#endif
};

#ifdef ACOLLISIONFUNCTOR_DEFINE_INLINES
inline TBOOL ACollisionFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    return TFALSE;
}
#endif

#endif
