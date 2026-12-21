// Seeded unit game/Unk7F0E1DAC.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F0E1DACL3 {
    TUINT8 m_aPad00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TUINT8 m_aPad38[0x40 - 0x38];
    TUINT32 m_uiUnk40;
    TUINT32 m_uiUnk44;
    TUINT8 m_aPad48[0x4C - 0x48];
    TUINT32 m_uiUnk4C;
    TUINT8 m_aPad50[0x68 - 0x50];
    TUINT32 m_uiUnk68;
    TUINT32 m_uiUnk6C;
    TUINT32 m_uiUnk70;
};
struct TUnk7F0E1DACL2 { TUINT8 m_aPad[0x14]; TUnk7F0E1DACL3 *m_pUnk14; };
struct TUnk7F0E1DACL1 { TUINT8 m_aPad[0x78]; TUnk7F0E1DACL2 *m_pUnk78; };

class TUnk7F0E1DAC {
public:
    TUINT32 Unk7F0E1EA0() const __asm__("fn_7F0E1EA0");
    TUINT32 Unk7F0E1EB4() const;
    TUINT32 Unk7F0E1EC8() const;
    TUINT32 Unk7F0E1EDC() const;
    TUINT32 Unk7F0E1EF0() const;
    TFLOAT Unk7F0E201C() const;
    TFLOAT Unk7F0E2030() const;
    TFLOAT Unk7F0E2044() const;
    TUINT32 Unk7F0E2058() const;
    TFLOAT Unk7F0E22F4() const;
    TFLOAT Unk7F0E2308() const;
    TUnk7F0E1DACL1 *m_pUnk00;
};

TUINT32 TUnk7F0E1DAC::Unk7F0E1EA0() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk68; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EB4() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk6C; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EC8() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk70; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EDC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk40; }
TUINT32 TUnk7F0E1DAC::Unk7F0E1EF0() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk44; }
TFLOAT TUnk7F0E1DAC::Unk7F0E201C() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0E1DAC::Unk7F0E2030() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E1DAC::Unk7F0E2044() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk2C; }
TUINT32 TUnk7F0E1DAC::Unk7F0E2058() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk4C; }
TFLOAT TUnk7F0E1DAC::Unk7F0E22F4() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk30; }
TFLOAT TUnk7F0E1DAC::Unk7F0E2308() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk34; }
