// Seeded unit game/Unk7F0DC700.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F0DC700L3 { TUINT8 m_aPad[0x68]; TUINT32 m_uiUnk68; TUINT32 m_uiUnk6C; };
struct TUnk7F0DC700L2 { TUINT8 m_aPad[0x14]; TUnk7F0DC700L3 *m_pUnk14; };
struct TUnk7F0DC700L1 { TUINT8 m_aPad[0x78]; TUnk7F0DC700L2 *m_pUnk78; };

class TUnk7F0DC700 {
public:
    TUINT32 Unk7F0DC818() const __asm__("fn_7F0DC818");
    TUnk7F0DC700L1 *m_pUnk00;
};

TUINT32 TUnk7F0DC700::Unk7F0DC818() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk68; }
