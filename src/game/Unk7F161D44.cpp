// Seeded unit game/Unk7F161D44.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"

class TUnk7F161D44 {
public:
    void Unk7F161DA4(TFLOAT a_fDelta) __asm__("fn_7F161DA4");
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
    TFLOAT m_fUnk0C;
};

void TUnk7F161D44::Unk7F161DA4(TFLOAT a_fDelta) { m_fUnk0C += a_fDelta; }

TMatrix44 lbl_800CFAB0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CFAF0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CFB30(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CFB70(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
