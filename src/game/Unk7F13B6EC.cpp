// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupSolid: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APickup {
public:
    static TClass ms_oClass;
};

class TUnk7F13B6EC {
public:
    void Unk7F13BA4C(TINT a_iIndex);
    TUINT16 Unk7F13BA64(TINT a_iIndex);
    void Unk7F13BC4C(TFLOAT a_fDelta);
    void Unk7F13BC6C(TFLOAT a_fDelta) __asm__("fn_7F13BC6C");

    TUINT8 m_aUnk[0x370];
    TUINT16 m_au16Unk370[4];
};

class TUnk7F13BCD0 {
public:
    void Unk7F13BD6C();
};

class APickupSolid {
    TDECLARE_CLASS();

public:
    void Unk7F13CA20();
    void Unk7F13CA24();
    TINT Unk7F13CAF8();
    TFLOAT Unk7F13CB00();
    TINT Unk7F13CB0C();
    void Unk7F13CB14(TFLOAT a_fValue);

    TUINT8 m_aUnk[0xc8];
    TFLOAT m_fUnkC8;
    TUINT8 m_aUnkCC[0x70];
};

TDEFINE_CLASS_NORUNTIME(APickupSolid, APickup, 0x10000, 1);

void TUnk7F13B6EC::Unk7F13BA4C(TINT a_iIndex)
{
    m_au16Unk370[a_iIndex]++;
}

TUINT16 TUnk7F13B6EC::Unk7F13BA64(TINT a_iIndex)
{
    return m_au16Unk370[a_iIndex];
}

void TUnk7F13B6EC::Unk7F13BC4C(TFLOAT a_fDelta)
{
    Unk7F13BC6C(a_fDelta);
}

void TUnk7F13BCD0::Unk7F13BD6C()
{
}

void APickupSolid::Unk7F13CA20()
{
}

void APickupSolid::Unk7F13CA24()
{
}

TINT APickupSolid::Unk7F13CAF8()
{
    return 0;
}

TFLOAT APickupSolid::Unk7F13CB00()
{
    return 0.0f;
}

TINT APickupSolid::Unk7F13CB0C()
{
    return 0;
}

void APickupSolid::Unk7F13CB14(TFLOAT a_fValue)
{
    m_fUnkC8 = a_fValue;
}
