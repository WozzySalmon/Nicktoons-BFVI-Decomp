// Seeded unit game/Unk7F077878.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

class TUnk7F077878 {
public:
    void Unk7F07A8F4(TUINT32 a_uiVal) __asm__("fn_7F07A8F4");
    void Unk7F0782AC();
    void Unk7F0797AC();
    TUINT32 m_uiUnk00;
};

void TUnk7F077878::Unk7F07A8F4(TUINT32 a_uiVal) { m_uiUnk00 = a_uiVal; }
void TUnk7F077878::Unk7F0782AC() {}
void TUnk7F077878::Unk7F0797AC() {}

void Unk7F07B40C() {}
void Unk7F07B410() {}

class TUnk7F07A97C {
public:
    virtual TINT Unk0();
    virtual TINT Unk1();
    virtual TINT Unk2();
    virtual TINT Unk3();
    virtual TINT Unk4() __asm__("fn_7F07A99C");
    virtual void Unk5();
    virtual TBOOL Unk6() = 0;
    virtual void Unk7();
};

TINT TUnk7F07A97C::Unk0() { return 0; }
TINT TUnk7F07A97C::Unk1() { return 0; }
TINT TUnk7F07A97C::Unk2() { return 0; }
TINT TUnk7F07A97C::Unk3() { return 0; }
void TUnk7F07A97C::Unk5() {}
void TUnk7F07A97C::Unk7() {}
