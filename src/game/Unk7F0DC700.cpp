// Seeded unit game/Unk7F0DC700.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"

struct TUnk7F0DC700L3 {
    TUINT8 m_aPad00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TUINT8 m_aPad38[0x08];
    TUINT32 m_uiUnk40;
    TUINT32 m_uiUnk44;
    TUINT8 m_aPad48[0x04];
    TUINT32 m_uiUnk4C;
    TUINT8 m_aPad50[0x18];
    TUINT32 m_uiUnk68;
    TUINT32 m_uiUnk6C;
    TUINT32 m_uiUnk70;
};
struct TUnk7F0DC700L2 { TUINT8 m_aPad[0x14]; TUnk7F0DC700L3 *m_pUnk14; };
struct TUnk7F0DC700L1 { TUINT8 m_aPad[0x78]; TUnk7F0DC700L2 *m_pUnk78; };

class TUnk7F0DC700 {
public:
    TUINT32 Unk7F0DC818() const __asm__("fn_7F0DC818");
    TUINT32 Unk7F0DC82C() const;
    TUINT32 Unk7F0DC840() const;
    TUINT32 Unk7F0DC854() const;
    TUINT32 Unk7F0DC868() const;
    TFLOAT Unk7F0DC994() const;
    TFLOAT Unk7F0DC9A8() const;
    TFLOAT Unk7F0DC9BC() const;
    TUINT32 Unk7F0DC9D0() const;
    TFLOAT Unk7F0DCDE8() const;
    TFLOAT Unk7F0DCDFC() const;
    TUnk7F0DC700L1 *m_pUnk00;
};

TUINT32 TUnk7F0DC700::Unk7F0DC818() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk68; }
TUINT32 TUnk7F0DC700::Unk7F0DC82C() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk6C; }
TUINT32 TUnk7F0DC700::Unk7F0DC840() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk70; }
TUINT32 TUnk7F0DC700::Unk7F0DC854() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk40; }
TUINT32 TUnk7F0DC700::Unk7F0DC868() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk44; }
TFLOAT TUnk7F0DC700::Unk7F0DC994() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0DC700::Unk7F0DC9A8() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0DC700::Unk7F0DC9BC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk2C; }
TUINT32 TUnk7F0DC700::Unk7F0DC9D0() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk4C; }
TFLOAT TUnk7F0DC700::Unk7F0DCDE8() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk30; }
TFLOAT TUnk7F0DC700::Unk7F0DCDFC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk34; }
