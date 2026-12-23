// Seeded unit game/Unk7F158A78.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F158A78.h"

TMatrix44 lbl_800CF530(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF570(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF5B0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);
TMatrix44 lbl_800CF5F0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 1.0f);

void TUnk7F158A78::Unk7F158C90(TBOOL a_bEnable)
{
    if (m_pUnk2E0) {
        if (a_bEnable)
            m_pUnk2E0->m_usFlags |= 1;
        else
            m_pUnk2E0->m_usFlags &= ~1;
    }
}
