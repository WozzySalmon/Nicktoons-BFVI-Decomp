// Seeded unit game/Unk7F0FE0AC.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F0FE0ACSub {
    TUINT8 m_aPad[0x78];
    TINT m_iUnk78;
};

class TUnk7F0FE0AC {
public:
    void Unk7F0FE978() __asm__("fn_7F0FE978");
    TUINT8 m_aPad[0xB0];
    TUnk7F0FE0ACSub *m_pUnkB0;
};

void TUnk7F0FE0AC::Unk7F0FE978()
{
    if (m_pUnkB0)
        m_pUnkB0->m_iUnk78 = 1;
}
