// Unit 0x7F0E15B0-0x7F0E16A8: TUnk7F0E15B0, how an AInsectGuard attacks.
#include <new>
#include "game/AInsectGuard.h"

TFLOAT TUnk7F0E15B0::UnkStripped() { return -1.0f; }

TUnk7F0E15B0::TUnk7F0E15B0()
{
}

TUnk7F0E15B0::~TUnk7F0E15B0() {}

TFLOAT TUnk7F0E15B0::Unk7F0E161C()
{
    if (m_pUnk40->m_iUnk24 == 1)
        return GuardData(m_pOwner)->m_fUnk94;
    return Unk7F0D41C4();
}

TFLOAT TUnk7F0E15B0::Unk7F0E1660() const { return GuardData(m_pOwner)->m_fUnk30; }

TFLOAT TUnk7F0E15B0::Unk7F0E1674() const { return GuardData(m_pOwner)->m_fUnk34; }

void *TUnk7F0E15B0::Unk7F0E1688(TINT a_i) { return Unk7F0DCE10(a_i); }
