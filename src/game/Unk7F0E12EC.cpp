// Unit 0x7F0E12EC-0x7F0E15B0: TUnk7F0E12EC, how an AInsectGuard moves.
#include <new>
#include "game/AInsectGuard.h"

TFLOAT TUnk7F0E12EC::UnkStripped() { return -1.0f; }

TUnk7F0E12EC::TUnk7F0E12EC()
{
}

TUnk7F0E12EC::~TUnk7F0E12EC() {}

TINT TUnk7F0E12EC::Unk7F0E1358() const { return GuardData(m_pOwner)->m_iUnk68; }

TINT TUnk7F0E12EC::Unk7F0E136C() const { return GuardData(m_pOwner)->m_iUnk6C; }

TINT TUnk7F0E12EC::Unk7F0E1380() const { return GuardData(m_pOwner)->m_iUnk70; }

TINT TUnk7F0E12EC::Unk7F0E1394() const { return GuardData(m_pOwner)->m_iUnk40; }

TINT TUnk7F0E12EC::Unk7F0E13A8() const { return GuardData(m_pOwner)->m_iUnk44; }

TBOOL TUnk7F0E12EC::Unk7F0E13BC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 1) {
        *a_pUnk1 = GuardData(m_pOwner)->m_fUnk80;
        *a_pUnk2 = GuardData(m_pOwner)->m_fUnk84;
        return TTRUE;
    }
    return Unk7F0DC87C(a_pUnk1, a_pUnk2, a_iUnk);
}

TBOOL TUnk7F0E12EC::Unk7F0E1428(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 1) {
        *a_pUnk1 = GuardData(m_pOwner)->m_fUnk88;
        *a_pUnk2 = GuardData(m_pOwner)->m_fUnk8C;
        return TTRUE;
    }
    return Unk7F0DC8E8(a_pUnk1, a_pUnk2, a_iUnk);
}

TFLOAT TUnk7F0E12EC::Unk7F0E1494()
{
    if (m_iUnk24 == 1)
        return GuardData(m_pOwner)->m_fUnk90;
    return Unk7F0DC954();
}

TFLOAT TUnk7F0E12EC::Unk7F0E14D4() const { return GuardData(m_pOwner)->m_fUnk24; }

TFLOAT TUnk7F0E12EC::Unk7F0E14E8() const { return GuardData(m_pOwner)->m_fUnk28; }

TFLOAT TUnk7F0E12EC::Unk7F0E14FC() const { return GuardData(m_pOwner)->m_fUnk2C; }

TINT TUnk7F0E12EC::Unk7F0E1510() const { return GuardData(m_pOwner)->m_iUnk4C; }

void TUnk7F0E12EC::Unk7F0E1524(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3,
                             TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
{
    *a_pUnk1 = GuardData(m_pOwner)->m_fUnk50;
    *a_pUnk2 = GuardData(m_pOwner)->m_fUnk60;
    *a_pUnk3 = GuardData(m_pOwner)->m_fUnk54;
    *a_pUnk4 = GuardData(m_pOwner)->m_fUnk64;
    *a_pUnk5 = GuardData(m_pOwner)->m_fUnk58;
    *a_pUnk6 = GuardData(m_pOwner)->m_fUnk5C;
}
