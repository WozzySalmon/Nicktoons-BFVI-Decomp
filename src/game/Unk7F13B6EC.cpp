// Registers class APickupSolid.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TUtil.h"
#include "game/APickupSolid.h"
#include "game/TUnk7F13B6EC.h"
#include "game/TUnk7F13BCD0.h"
#include "game/APickup.h"

class TUnk800AD588 {
public:
    TUINT8 m_aUnk[0xcc];
    TUINT16 m_au16UnkCC[4];
};

extern TUnk800AD588 *lbl_800AD588[] __asm__("lbl_800AD588");
extern TINT lbl_8006C400[23][22] __asm__("lbl_8006C400");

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

void APickupSolid::Unk7F13C7E8(ABaseEntity *a_pEntity, const TVector4 &a_rcVelocity)
{
    Unk7F13AD08(a_pEntity, a_rcVelocity);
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
