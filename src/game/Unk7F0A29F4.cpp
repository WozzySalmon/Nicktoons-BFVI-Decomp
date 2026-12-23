// Unit 0x7F0A29F4-0x7F0A2C98: sets up how a particle value changes over time.

#include <new>
#include "toshi/Defines.h"
#include "toshi/TRandom.h"
#include "toshi/TRandom.h"

struct TUnk7F0A29F4Data {
    TUINT8 m_aUnk00[4];
    TUINT16 m_uiUnk04;
    TUINT16 m_uiUnk06;
    TUINT32 m_uiUnk08;
};

class TUnk7F0A29F4 {
public:
    TBOOL Unk7F0A29F4(TUINT32 a_uiType) __asm__("fn_7F0A29F4");
    void Unk7F0A2A0C() __asm__("fn_7F0A2A0C");
    TFLOAT Unk7F0A2AD8(TFLOAT a_fValue) __asm__("fn_7F0A2AD8");
    static void Unk7F0A2BF4() __asm__("fn_7F0A2BF4");
    static void Unk7F0A2BF8() __asm__("fn_7F0A2BF8");
    static void Unk7F0A2BFC() __asm__("fn_7F0A2BFC");

    void Unk7F0A2C98() __asm__("fn_7F0A2C98");
    void Unk7F0A3258() __asm__("fn_7F0A3258");
    void Unk7F0A3350() __asm__("fn_7F0A3350");
    void Unk7F0A31DC() __asm__("fn_7F0A31DC");
    void Unk7F09EC88() __asm__("fn_7F09EC88");
    void Unk7F0A2F8C() __asm__("fn_7F0A2F8C");
    void Unk7F0A3A90() __asm__("fn_7F0A3A90");

    TUnk7F0A29F4Data *m_pData;
    TINT m_iUnk04;
    void (*m_pfn08)();
    void (*m_pfn0C)();
    void (*m_pfn10)();
};

TBOOL TUnk7F0A29F4::Unk7F0A29F4(TUINT32 a_uiType)
{
    return m_pData->m_uiUnk08 == a_uiType;
}

void TUnk7F0A29F4::Unk7F0A2A0C()
{
    m_pfn08 = &TUnk7F0A29F4::Unk7F0A2BF4;
    m_pfn0C = &TUnk7F0A29F4::Unk7F0A2BFC;
    m_pfn10 = &TUnk7F0A29F4::Unk7F0A2BF8;
    m_iUnk04 = 0;

    switch (m_pData->m_uiUnk08) {
    case 1:
        Unk7F0A2C98();
        break;
    case 6:
        Unk7F0A3A90();
        break;
    case 2:
        Unk7F0A3258();
        break;
    case 4:
    case 5:
        Unk7F0A3350();
        break;
    case 7:
        Unk7F09EC88();
        break;
    case 8:
        Unk7F0A31DC();
        break;
    case 9:
        Unk7F0A2F8C();
        break;
    }
}

TFLOAT fn_7F169D50(TFLOAT a_fValue) __asm__("Gain075__5TMathf");
TFLOAT fn_7F169E44(TFLOAT a_fA, TFLOAT a_fB) __asm__("Gain__5TMathff");

TFLOAT TUnk7F0A29F4::Unk7F0A2AD8(TFLOAT a_fValue)
{
    switch (m_pData->m_uiUnk04) {
    case 0:
        return (TFLOAT)(TINT)a_fValue;
    case 1:
        return a_fValue;
    case 2:
        return a_fValue * a_fValue;
    case 3:
        a_fValue = 1.0f - a_fValue;
        return 1.0f - a_fValue * a_fValue;
    case 4:
        return a_fValue * a_fValue * a_fValue;
    case 5:
        a_fValue = 1.0f - a_fValue;
        return 1.0f - a_fValue * a_fValue * a_fValue;
    case 6:
        return fn_7F169D50(a_fValue);
    case 7:
        return fn_7F169E44(0.25f, a_fValue);
    }
    return 0.0f;
}

void TUnk7F0A29F4::Unk7F0A2BF4() {}

void TUnk7F0A29F4::Unk7F0A2BF8() {}

void TUnk7F0A29F4::Unk7F0A2BFC() {}

TRandom lbl_800CD108;
