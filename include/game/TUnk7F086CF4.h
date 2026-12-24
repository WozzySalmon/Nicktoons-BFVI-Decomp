#ifndef GAME_TUNK7F086CF4_H
#define GAME_TUNK7F086CF4_H

// A collision filter that skips polygons that face down (Unite's
// TUnk8004FF50Deleter). Its vtable and functions are in
// game/Unk7F086CEC.cpp; no code left in the game uses it.
#pragma interface

#include "game/ACollisionFunctor.h"
#include "toshi/TVector4.h"

class TUnk7F086CF4 : public ACollisionFunctor {
public:
    virtual ~TUnk7F086CF4();
    virtual TBOOL PreFilterAABBPoly(const TVector4 &a_rcNormal);
};

inline TUnk7F086CF4::~TUnk7F086CF4() {}
inline TBOOL TUnk7F086CF4::PreFilterAABBPoly(const TVector4 &a_rcNormal)
{
    return a_rcNormal.DotProduct3(TVector4::VEC_NEGY) >= 0.7f;
}

#endif
