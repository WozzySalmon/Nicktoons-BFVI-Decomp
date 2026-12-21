// Seeded unit game/Unk7F021144.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F021144Slot {
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
    TUINT32 m_uiUnk0C;
    TUINT32 m_uiUnk10;
};

class TUnk7F021144 {
public:
    TUINT32 Unk7F021D80(TINT a_iIndex) const __asm__("fn_7F021D80");

    TUINT8 m_aUnk00[0xD8];
    TUnk7F021144Slot m_aSlots[1];
};

TUINT32 TUnk7F021144::Unk7F021D80(TINT a_iIndex) const { return m_aSlots[a_iIndex].m_uiUnk00; }
