#ifndef GAME_AFLOORFUNCTOR_H
#define GAME_AFLOORFUNCTOR_H

// A collision filter that skips polygons that face down (Unite's
// AGroundSearchFunctorBase). Its vtable and functions are in
// game/AFloorFunctor.cpp; no code left in the game uses it.
#pragma interface

#include "game/ACollisionFunctor.h"
#include "toshi/TVector4.h"

class AFloorFunctor : public ACollisionFunctor {
public:
    virtual ~AFloorFunctor();
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
};

inline AFloorFunctor::~AFloorFunctor() {}
inline TBOOL AFloorFunctor::PreFilterAABBPoly(const TVector4 &a_rcNormal)
{
    return a_rcNormal.DotProduct3(TVector4::VEC_NEGY) >= 0.7f;
}

#endif
