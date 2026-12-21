// Stub written by tools/gen_class_stubs.py: only the registration of
// class APickupSolid: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TUtil.h"

class APickup {
public:
    static TClass ms_oClass;
};

class TUnk800AD588 {
public:
    TUINT8 m_aUnk[0xcc];
    TUINT16 m_au16UnkCC[4];
};

extern TUnk800AD588 *lbl_800AD588[] __asm__("lbl_800AD588");
extern TINT lbl_8006C400[23][22] __asm__("lbl_8006C400");

class TUnk7F13B6EC {
public:
    void Unk7F13BA4C(TINT a_iIndex);
    TUINT16 Unk7F13BA64(TINT a_iIndex);
    void Unk7F13BC4C(TFLOAT a_fDelta);
    void Unk7F13BC6C(TFLOAT a_fDelta) __asm__("fn_7F13BC6C");
    void Unk7F13B96C() __asm__("fn_7F13B96C");
    void Unk7F13B994() __asm__("fn_7F13B994");
    void Unk7F13B9BC() __asm__("fn_7F13B9BC");
    void Unk7F13B9EC(TUnk800AD588 *a_pOther) __asm__("fn_7F13B9EC");
    void Unk7F13BA24() __asm__("fn_7F13BA24");

    TUINT8 m_aUnk[4];
    TUINT8 m_aUnk4[0xb0];
    TUINT8 m_aUnkB4[0xb0];
    TUINT8 m_aUnk164[0x20c];
    TUINT16 m_au16Unk370[4];
    TUINT8 m_aUnk378[0xc];
};

class TUnk7F13BCD0 {
public:
    void Unk7F13BD6C();
};

class APickupSolid {
    TDECLARE_CLASS();

public:
    void Unk7F13AD08() __asm__("fn_7F13AD08");
    void Unk7F13AA98() __asm__("fn_7F13AA98");
    void Unk7F13C7E8() __asm__("fn_7F13C7E8");
    void Unk7F13C81C() __asm__("fn_7F13C81C");
    void Unk7F13C850() __asm__("fn_7F13C850");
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

TBOOL fn_7F13C604(TINT a_iColumn, TINT a_iRow) __asm__("fn_7F13C604");
TBOOL fn_7F13C604(TINT a_iColumn, TINT a_iRow)
{
    return lbl_8006C400[a_iRow][a_iColumn] > 0;
}

void TUnk7F13B6EC::Unk7F13B96C()
{
    TUtil::MemClear(m_aUnk4, sizeof(m_aUnk4));
}

void TUnk7F13B6EC::Unk7F13B994()
{
    TUtil::MemClear(m_aUnkB4, sizeof(m_aUnkB4));
}

void TUnk7F13B6EC::Unk7F13B9BC()
{
    TUnk800AD588 *pOther = lbl_800AD588[0];
    for (TINT i = 0; i < 4; i++) {
        m_au16Unk370[i] = pOther->m_au16UnkCC[i];
    }
}

void TUnk7F13B6EC::Unk7F13B9EC(TUnk800AD588 *a_pOther)
{
    if (a_pOther == TNULL) {
        a_pOther = lbl_800AD588[0];
    }
    for (TINT i = 0; i < 4; i++) {
        a_pOther->m_au16UnkCC[i] = m_au16Unk370[i];
    }
}

void TUnk7F13B6EC::Unk7F13BA24()
{
    TUtil::MemClear(m_au16Unk370, sizeof(m_au16Unk370));
}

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

void APickupSolid::Unk7F13C7E8()
{
    Unk7F13AD08();
    Unk7F13CA20();
}

void APickupSolid::Unk7F13C81C()
{
    Unk7F13AA98();
    Unk7F13CA24();
}

void APickupSolid::Unk7F13C850()
{
    Unk7F13CA24();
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
