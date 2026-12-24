#ifndef GAME_APROPEXPLOSIONFILTER_H
#define GAME_APROPEXPLOSIONFILTER_H

#pragma interface

#include "game/AEntityHash.h"

// What a prop hits when it blows up: players, enemies and interactable props,
// but not itself. Code in game/APropInteractable.cpp.
class APropExplosionFilter : public AEntityHashFilter {
public:
    APropExplosionFilter(ABaseEntity *a_pOwner) TSTRIPPED;
    virtual TBOOL Accept(ABaseEntity *a_pEntity) __asm__("Accept__20APropExplosionFilterP11ABaseEntity");

    ABaseEntity *m_pOwner; // 0x4
};

inline APropExplosionFilter::APropExplosionFilter(ABaseEntity *a_pOwner) : m_pOwner(a_pOwner) {}

#endif
