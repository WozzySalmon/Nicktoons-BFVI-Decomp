#ifndef GAME_TUNK7F07A048_H
#define GAME_TUNK7F07A048_H

#include "toshi/T2DList.h"
#include "game/TUnk7F068F84.h"

class ABaseEntity;

// A button's picture below an entity that a player can use (0x218 bytes).
// Code in game/Unk7F07A048.cpp.
class TUnk7F07A048 : public T2DList<TUnk7F07A048>::Node {
public:
    TUnk7F07A048() __asm__("fn_7F07A048");
    virtual ~TUnk7F07A048();

    void Unk7F07A128() __asm__("fn_7F07A128");
    // Shows it, with the button of a kind of use.
    void Show(TINT a_iKind) TSTRIPPED;
    // Puts it on the screen where the entity is, if that can be seen.
    void Update(TFLOAT a_fDeltaTime);

    ABaseEntity *m_pOwner;   // 0x8
    TUnk7F068F84 m_oElement; // 0xC
};

#endif
