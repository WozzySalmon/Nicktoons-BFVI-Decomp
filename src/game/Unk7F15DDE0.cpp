// Seeded unit game/Unk7F15DDE0.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/T2DList.h"

class TUnk7F15DDE0 {
public:
    TUINT32 Unk7F15F584() const __asm__("fn_7F15F584");
    void Unk7F15FE00();
    void Unk7F15FE04();
    void Unk7F15FE08();
    void Unk7F15FE0C();
    void Unk7F15FE10(void *a_pUnk);
    TINT Unk7F15FE18();
    void Unk7F15FE20();
    TBOOL Unk7F15FE24();
    void Unk7F15FE50();

    TUINT32 m_uiUnk00;
    TUINT8 m_aUnk04[0x1C];
    void *m_pUnk20;
};

TUINT32 TUnk7F15DDE0::Unk7F15F584() const { return m_uiUnk00; }

void TUnk7F15DDE0::Unk7F15FE00() {}
void TUnk7F15DDE0::Unk7F15FE04() {}
void TUnk7F15DDE0::Unk7F15FE08() {}
void TUnk7F15DDE0::Unk7F15FE0C() {}
void TUnk7F15DDE0::Unk7F15FE10(void *a_pUnk) { m_pUnk20 = a_pUnk; }
TINT TUnk7F15DDE0::Unk7F15FE18() { return 0; }
void TUnk7F15DDE0::Unk7F15FE20() {}
TBOOL TUnk7F15DDE0::Unk7F15FE24() { return TFALSE; }
void TUnk7F15DDE0::Unk7F15FE50() {}

T2GenericDList::Node *T2GenericDList::Unk7F15FD98() const { return m_oRoot.m_pPrev; }
