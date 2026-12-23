#include <new>
#include "game/TUnk7F077878.h"

TINT fn_7F00AA0C(void *a_pUnk) __asm__("Unk7F00AA0C__12TUnk80135098P12TInputDevice");

class TUnk7F10E2B8Result {
public:
    TUINT8 m_aUnk00[0x08];
    void *m_pUnk08;
};

TFLOAT TUnk7F077878::Unk7F077C0C() { return m_pUnk5C->m_fUnk13C; }

TINT TUnk7F077878::Unk7F077E4C(TUnk7F10E2B8Result *a_pResult)
{
    return fn_7F00AA0C(a_pResult->m_pUnk08);
}

TINT TUnk7F077878::Unk7F0781AC(TINT a_iArg) { return a_iArg == 0 ? 0 : 2; }

TINT TUnk7F077878::Unk7F0781C0(TINT a_iArg) { return a_iArg == 0 ? 0 : 2; }

void TUnk7F077878::Unk7F0782AC() {}

const char *TUnk7F077878::Unk7F0782B0() { return lbl_8013524C->m_pUnk5C->m_pUnk124; }

const char *TUnk7F077878::Unk7F0782C0() { return lbl_8013524C->m_pUnk5C->m_pUnk128; }
