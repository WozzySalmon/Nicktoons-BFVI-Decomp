#ifndef GAME_TUNK7F07A048_H
#define GAME_TUNK7F07A048_H

#include "toshi/T2DList.h"
#include "game/TUnk7F18BD34.h"

// A GUI element (0x208 bytes; code in game/Unk7F065C84.cpp).
class TUnk7F068F84 : public TUnk7F18BD34 {
public:
    TUnk7F068F84(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F068F84");
    virtual ~TUnk7F068F84();

    TUINT8 m_aUnk54[0x208 - 0x54];
};

// An element in a list, with a virtual destructor (0x218 bytes). Code in
// game/Unk7F07A048.cpp.
class TUnk7F07A048 : public T2DList<TUnk7F07A048>::Node {
public:
    TUnk7F07A048() __asm__("fn_7F07A048");
    virtual ~TUnk7F07A048();

    void Unk7F07A128() __asm__("fn_7F07A128");

    TINT m_iUnk08;           // 0x8
    TUnk7F068F84 m_oElement; // 0xC
};

#endif
