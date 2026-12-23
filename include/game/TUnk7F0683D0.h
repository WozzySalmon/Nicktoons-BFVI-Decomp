#ifndef GAME_TUNK7F0683D0_H
#define GAME_TUNK7F0683D0_H

#include "game/TUnk7F18BD34.h"

// An entry of a menu's list of texts (0x364 bytes; only its virtual
// functions are known).
class TUnk7F0683D0 : public TUnk7F18BD34 {
public:
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void UnkSlot21();
    virtual void SetEnabled(TBOOL a_bEnabled); // made-up name: FALSE for an empty save slot
};

#endif
