// Seeded unit game/Unk7F0D93E4.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F0D93E4L3 { TUINT8 m_aPad[0x68]; TUINT32 m_uiUnk68; TUINT32 m_uiUnk6C; };
struct TUnk7F0D93E4L2 { TUINT8 m_aPad[0x14]; TUnk7F0D93E4L3 *m_pUnk14; };
struct TUnk7F0D93E4L1 { TUINT8 m_aPad[0x78]; TUnk7F0D93E4L2 *m_pUnk78; };

class TUnk7F0D93E4 {
public:
    TUINT32 Unk7F0D9490() const __asm__("fn_7F0D9490");
    TUnk7F0D93E4L1 *m_pUnk00;
};

TUINT32 TUnk7F0D93E4::Unk7F0D9490() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk68; }
