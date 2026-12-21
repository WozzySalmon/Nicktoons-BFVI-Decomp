// Seeded unit game/Unk7F158A78.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F158A78Sub {
    TUINT8 m_aPad[0x5C];
    TUINT16 m_usFlags;
};

class TUnk7F158A78 {
public:
    void Unk7F158C90(TBOOL a_bEnable) __asm__("fn_7F158C90");
    TUINT8 m_aPad[0x2E0];
    TUnk7F158A78Sub *m_pUnk2E0;
};

void TUnk7F158A78::Unk7F158C90(TBOOL a_bEnable)
{
    if (m_pUnk2E0) {
        if (a_bEnable)
            m_pUnk2E0->m_usFlags |= 1;
        else
            m_pUnk2E0->m_usFlags &= ~1;
    }
}
