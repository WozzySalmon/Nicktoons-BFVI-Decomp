#ifndef GAME_TUNK7F07A97C_H
#define GAME_TUNK7F07A97C_H

#include "toshi/Defines.h"

class TUnk7F07A97C {
public:
    virtual TINT Unk0() __asm__("Unk0__12TUnk7F07A97C");
    virtual TINT Unk1() __asm__("Unk1__12TUnk7F07A97C");
    virtual TINT Unk2() __asm__("Unk2__12TUnk7F07A97C");
    virtual TINT Unk3() __asm__("Unk3__12TUnk7F07A97C");
    virtual TINT Unk4() __asm__("fn_7F07A99C");
    virtual void Unk5() __asm__("Unk5__12TUnk7F07A97C");
    virtual TBOOL Unk6(void *a_pUnk) = 0;
    virtual void Unk7() __asm__("Unk7__12TUnk7F07A97C");
};

#endif
