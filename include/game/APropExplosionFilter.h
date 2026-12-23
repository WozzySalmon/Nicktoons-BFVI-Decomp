#ifndef GAME_APROPEXPLOSIONFILTER_H
#define GAME_APROPEXPLOSIONFILTER_H

#pragma interface

#include "game/TUnk80135530.h"

// What a prop hits when it blows up: players, enemies and interactable props,
// but not itself. Code in game/Unk7F1208D4.cpp.
class APropExplosionFilter : public TUnk7F0C6D70Filter {
public:
    APropExplosionFilter(ABaseEntity *a_pOwner) TSTRIPPED;
    virtual TBOOL Accept(ABaseEntity *a_pEntity) __asm__("Accept__20APropExplosionFilterP11ABaseEntity");

    ABaseEntity *m_pOwner; // 0x4
};

inline APropExplosionFilter::APropExplosionFilter(ABaseEntity *a_pOwner) : m_pOwner(a_pOwner) {}

#endif
