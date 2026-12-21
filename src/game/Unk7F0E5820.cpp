// Seeded unit game/Unk7F0E5820.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F0E5820L3 {
    TUINT8 m_aPad00[0x28];
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
    TUINT8 m_aPad3C[0x4];
    TUINT32 m_uiUnk40;
    TUINT32 m_uiUnk44;
    TUINT8 m_aPad48[0x4];
    TUINT32 m_uiUnk4C;
    TUINT8 m_aPad50[0x18];
    TUINT32 m_uiUnk68;
    TUINT32 m_uiUnk6C;
    TUINT32 m_uiUnk70;
};
struct TUnk7F0E5820L2 { TUINT8 m_aPad[0x14]; TUnk7F0E5820L3 *m_pUnk14; };
struct TUnk7F0E5820L1 { TUINT8 m_aPad[0x78]; TUnk7F0E5820L2 *m_pUnk78; };

class TUnk7F0E5820 {
public:
    TUINT32 Unk7F0E595C() const __asm__("fn_7F0E595C");
    TUINT32 Unk7F0E5970() const;
    TUINT32 Unk7F0E5984() const;
    TUINT32 Unk7F0E5998() const;
    TUINT32 Unk7F0E59AC() const;
    TFLOAT Unk7F0E5BE8() const;
    TFLOAT Unk7F0E5BFC() const;
    TFLOAT Unk7F0E5C10() const;
    TUINT32 Unk7F0E5C24() const;
    TFLOAT Unk7F0E6584() const;
    TFLOAT Unk7F0E6598() const;
    TUnk7F0E5820L1 *m_pUnk00;
};

TUINT32 TUnk7F0E5820::Unk7F0E595C() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk68; }
TUINT32 TUnk7F0E5820::Unk7F0E5970() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk6C; }
TUINT32 TUnk7F0E5820::Unk7F0E5984() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk70; }
TUINT32 TUnk7F0E5820::Unk7F0E5998() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk40; }
TUINT32 TUnk7F0E5820::Unk7F0E59AC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk44; }
TFLOAT TUnk7F0E5820::Unk7F0E5BE8() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E5820::Unk7F0E5BFC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk2C; }
TFLOAT TUnk7F0E5820::Unk7F0E5C10() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk30; }
TUINT32 TUnk7F0E5820::Unk7F0E5C24() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk4C; }
TFLOAT TUnk7F0E5820::Unk7F0E6584() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk34; }
TFLOAT TUnk7F0E5820::Unk7F0E6598() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk38; }
