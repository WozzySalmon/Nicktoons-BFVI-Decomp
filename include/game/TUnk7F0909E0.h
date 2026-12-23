#ifndef GAME_TUNK7F0909E0_H
#define GAME_TUNK7F0909E0_H

#pragma interface

#include "game/ACollisionFunctor.h"

// Finds the ground for a shadow: skips everything that isn't a prop. Its
// functions are in game/Unk7F090298.cpp; other files that use it have a copy
// of its table (`#pragma implementation`).
class TUnk7F0909E0 : public ACollisionFunctor {
public:
    TUnk7F0909E0() TSTRIPPED;
    virtual TBOOL HitIgnorableObject(TUnk7F082750 *a_pObject) __asm__("fn_7F090A14");
#ifdef TUNK7F0909E0_DEFINE_INLINES
    virtual ~TUnk7F0909E0();
#else
    virtual ~TUnk7F0909E0() TSTRIPPED;
#endif
};

inline TUnk7F0909E0::TUnk7F0909E0() {}
inline TUnk7F0909E0::~TUnk7F0909E0() {}

#endif
