#ifndef GAME_ASHADOWGROUNDFUNCTOR_H
#define GAME_ASHADOWGROUNDFUNCTOR_H

#pragma interface

#include "game/ACollisionFunctor.h"

// Finds the ground for a shadow: skips everything that isn't a prop. Its
// functions are in game/Unk7F090298.cpp; other files that use it have a copy
// of its table (`#pragma implementation`).
class AShadowGroundFunctor : public ACollisionFunctor {
public:
    AShadowGroundFunctor() TSTRIPPED;
    virtual TBOOL HitIgnorableObject(ACollisionObject *a_pObject);
#ifdef ASHADOWGROUNDFUNCTOR_DEFINE_INLINES
    virtual ~AShadowGroundFunctor();
#else
    virtual ~AShadowGroundFunctor() TSTRIPPED;
#endif
};

inline AShadowGroundFunctor::AShadowGroundFunctor() {}
inline AShadowGroundFunctor::~AShadowGroundFunctor() {}

#endif
